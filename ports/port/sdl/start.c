/*
 * start.c  Which program to run, from the data found (the MAME set mvsc2, the USA disc's files), and mvc2.cfg
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#if defined(__3DS__)
#include "ctr_front.h"
#elif defined(__PSP__)
#include "psp_front.h"
#elif defined(MVC2_MISTER)
#include "mister_front.h"
#else
#include "sdl_front.h"
#include "menu_sdl.h"
#endif

#include "naomi_host.h"
#if !defined(__3DS__) || defined(CTR_SOFT)
#include "rd.h"
#endif
#ifdef MVC2_DC_HOLD
#include "disc_hold.h"
#endif
#ifdef MVC2_NETPLAY
#include "net_play.h"
#endif

#define CONFIG "mvc2.cfg"

enum { ARCADE, DC, MODES };

static const struct {
    const char* name;
    const char* env;
    const char* folder;
    const char* needs;
} modes[MODES] = {
    { "arcade", "MVC2_ROM", "roms/mvsc2",
      "the arcade's ROM set (MAME's mvsc2.zip, or its files: epr-23085a.ic11 and mpr-23048.ic17s to mpr-23084.ic32s)" },
    { "dc", "MVC2_DC_DISC", "disc", "the USA Dreamcast disc: an image of it (.chd, .gdi, .cue or .iso), or its files (1ST_READ.BIN and the rest)" },
};

static const int built[MODES] = {
#ifdef MVC2_ARCADE
    1,
#else
    0,
#endif
#ifdef MVC2_DC
    1,
#else
    0,
#endif
};

#define CONFIG_KEYS 256    /* mediums mod: its switches and both players' controls pass 64 */
static struct {
    char key[32];
    char value[1024];
} config[CONFIG_KEYS];
static int config_n;
static char config_path[1100];
static char folder[MODES][1100];

/* path, or when it is relative, path in the executable's folder */
static const char* beside_exe(const char* path, char* buf, size_t size) {
    static char base[1024];
    if (path[0] == '/' || path[0] == '\\' || (path[0] != 0 && path[1] == ':')) {
        return path;
    }
#if defined(__3DS__) || defined(__PSP__) || defined(MVC2_MISTER)
    (void)base;
    /* each starts in its data folder, sdmc:/3ds/mvc2, ms0:/PSP/GAME/MVC2 or /media/fat/games/mvc2 */
    snprintf(buf, size, "%s", path);
    return buf;
#else
    if (base[0] == 0) {
        const char* appimage = getenv("APPIMAGE");
        const char* slash = appimage != NULL ? strrchr(appimage, '/') : NULL;
        if (slash != NULL) {
            /* an AppImage runs from a mount of its own: the folder that holds it */
            snprintf(base, sizeof base, "%.*s", (int)(slash + 1 - appimage), appimage);
        } else {
#ifdef MVC2_SDL3
            const char* b = SDL_GetBasePath();
#else
            char* b = SDL_GetBasePath();
#endif
            snprintf(base, sizeof base, "%s", b != NULL ? b : "");
#ifndef MVC2_SDL3
            SDL_free(b);
#endif
        }
    }
    snprintf(buf, size, "%s%s", base, path);
    return buf;
#endif
}

const char* host_save_path(const char* name) {
    static char buf[1100];
    return beside_exe(name, buf, sizeof buf);
}

static char* parse_line(char* line, char** value) {
    char* eq = strchr(line, '=');
    char *k, *v, *end;
    if (line[0] == '#' || eq == NULL) {
        return NULL;
    }
    *eq = 0;
    for (k = line; *k == ' ' || *k == '\t'; k++) {
    }
    for (end = eq; end > k && (end[-1] == ' ' || end[-1] == '\t'); end--) {
    }
    *end = 0;
    for (v = eq + 1; *v == ' ' || *v == '\t'; v++) {
    }
    for (end = v + strcspn(v, "\r\n"); end > v && (end[-1] == ' ' || end[-1] == '\t'); end--) {
    }
    *end = 0;
    *value = v;
    return k;
}

static void keep(const char* key, const char* value) {
    int i;
    for (i = 0; i < config_n && strcmp(config[i].key, key) != 0; i++) {
    }
    if (i == CONFIG_KEYS) {
        return;
    }
    if (i == config_n) {
        config_n++;
        snprintf(config[i].key, sizeof config[i].key, "%s", key);
    }
    snprintf(config[i].value, sizeof config[i].value, "%s", value);
}

static void read_config(void) {
    char line[1100];
    FILE* f;
    beside_exe(CONFIG, config_path, sizeof config_path);
    f = fopen(config_path, "r");
    while (f != NULL && fgets(line, sizeof line, f) != NULL) {
        char* v;
        char* k = parse_line(line, &v);
        if (k != NULL) {
            keep(k, v);
        }
    }
    if (f != NULL) {
        fclose(f);
    }
}

/* for main_sdl.c's log = off and console = yes, before the data is looked for */
void config_read(void) {
    read_config();
}

/* off, no, false or 0, in any case */
static int word_off(const char* v) {
    static const char* const offs[] = { "off", "no", "false", "0" };
    unsigned i;
    for (i = 0; i < sizeof offs / sizeof offs[0]; i++) {
        const char *a = v, *b = offs[i];
        while (*a != 0 && *b != 0 && (*a | 0x20) == *b) {
            a++, b++;
        }
        if (*a == 0 && *b == 0) {
            return 1;
        }
    }
    return 0;
}

/* the arcade board's countries, as its BIOS numbers them, by their names in mvc2.cfg's region */
static const char* const regions[REGIONS] = { "japan", "usa", "export", "korea", "australia" };

const char* region_name(int country) {
    return regions[country >= 0 && country < REGIONS ? country : 1];
}

/* region= as mvc2.cfg has it now (usa when unset or unknown); the game takes it at its start */
int config_region(void) {
    const char* v = config_get("region");
    int i;
    for (i = 0; v != NULL && i < REGIONS; i++) {
        if (strcmp(v, regions[i]) == 0) {
            return i;
        }
    }
    return 1;
}

/* log = off in mvc2.cfg, or MVC2_LOG=off for a run (env.txt on the 3DS and PSP): no log written */
int config_log_off(void) {
    const char* e = getenv("MVC2_LOG");
    if (e == NULL) {
        e = config_get("log");
    }
    return e != NULL && word_off(e);
}

const char* config_get(const char* key) {
    int i;
    for (i = 0; i < config_n; i++) {
        if (strcmp(config[i].key, key) == 0) {
            return config[i].value[0] != 0 ? config[i].value : NULL;
        }
    }
    return NULL;
}

/* rate: arcade (the board at 31 kHz: 852 by 530 at 27 MHz), arcade15 (at 15 kHz: 852 by 537 interlaced at 13.5 MHz,
   a frame each field), dc (858 by 525 at 27 MHz, the default) or 57 to 61; MVC2_FPS, for a test, any (0 as fast as
   it goes) */
double config_rate(void) {
    const char* fps = getenv("MVC2_FPS");
    const char* r = config_get("rate");
    double hz;
    if (fps != NULL) {
        return atof(fps);
    }
    if (r != NULL && strcmp(r, "arcade") == 0) {
        return 27000000.0 / (852.0 * 530.0);
    }
    if (r != NULL && strcmp(r, "arcade15") == 0) {
        return 2 * 13500000.0 / (852.0 * 537.0);
    }
    hz = r != NULL ? atof(r) : 0;
    return hz >= 57 && hz <= 61 ? hz : 27000000.0 / (858.0 * 525.0);
}

int config_on(const char* key) {
    const char* v = config_get(key);
    return v != NULL && strcmp(v, "on") == 0 ? 1 : v != NULL && strcmp(v, "off") == 0 ? 0 : -1;
}

/* the key's line is changed in place, or added */
void config_set(const char* key, const char* value) {
    char* text = NULL;
    size_t len = 0;
    char line[1100], copy[1100], tmp[1110];
    int done = 0;
    FILE* f;
    keep(key, value);
    f = fopen(config_path, "r");
    while (f != NULL && fgets(line, sizeof line, f) != NULL) {
        char* v;
        char* k;
        char* grown;
        size_t n;
        snprintf(copy, sizeof copy, "%s", line);
        k = parse_line(copy, &v);
        if (k != NULL && strcmp(k, key) == 0) {
            if (done) {
                continue;
            }
            snprintf(line, sizeof line, "%s = %s\n", key, value);
            done = 1;
        }
        n = strlen(line);
        grown = realloc(text, len + n + 2);
        if (grown == NULL) {
            break;
        }
        text = grown;
        memcpy(text + len, line, n + 1);
        len += n;
        if (text[len - 1] != '\n') {
            text[len++] = '\n';
            text[len] = 0;
        }
    }
    if (f != NULL) {
        fclose(f);
    }
    snprintf(tmp, sizeof tmp, "%s.new", config_path);
    f = fopen(tmp, "w");
    if (f != NULL) {
        int whole;
        if (len == 0) {
            whole = fputs("# where each mode's data is (arcade=, dc=), the mode to start in when both are found, and the settings\n", f) >= 0;
        } else {
            whole = fputs(text, f) >= 0;
        }
        if (!done) {
            whole = fprintf(f, "%s = %s\n", key, value) >= 0 && whole;
        }
        if (fclose(f) == 0 && whole) {
            remove(config_path);
            rename(tmp, config_path);
        } else {
            remove(tmp);    /* a full disk: the old settings kept */
        }
    }
    free(text);
}

/* the first file missing or of the wrong size, or NULL */
static const char* check(int mode, const char* dir) {
    if (!built[mode]) {
        return "(not built in)";
    }
#ifdef MVC2_ARCADE
    if (mode == ARCADE) {
        return naomi_rom_check(dir);
    }
#endif
#ifdef MVC2_DC
    if (mode == DC) {
        return dc_disc_check(dir);
    }
#endif
    return "(not built in)";
}

static char told[4000];
static int why;

int pick_why(void) {
    return why;
}

static void front_tell(const char* title, const char* text) {
    host_log("%s: %s", title, text);
    snprintf(told, sizeof told, "%s", text);
#ifdef __3DS__
    if (getenv("MVC2_FRAMES") == NULL) {   /* a test run shows no boxes */
        ctr_tell(title, text);
    }
#elif defined(__PSP__)
    psp_tell(title, text);
#endif
}

const char* pick_message(void) {
    return told;
}

/* -1 to quit */
static int ask(const char* const path[MODES]) {
#if !defined(__3DS__) && !defined(__PSP__) && !defined(MVC2_MISTER)
    static const SDL_MessageBoxButtonData buttons[] = {
        { SDL_MESSAGEBOX_BUTTON_RETURNKEY_DEFAULT, ARCADE, "Arcade" },
        { 0, DC, "Dreamcast" },
        { SDL_MESSAGEBOX_BUTTON_ESCAPEKEY_DEFAULT, -1, "Quit" },
    };
    char text[3000];
    SDL_MessageBoxData box = { SDL_MESSAGEBOX_INFORMATION, NULL, "Marvel vs. Capcom 2", text, 3, buttons, NULL };
    int chosen = -1;
#else
    char text[3000];
#endif
    snprintf(text, sizeof text,
             "Both are here: the arcade's ROM set in %s and the Dreamcast's disc files in %s.\n\n"
             "Which do you want to play? " CONFIG " keeps the choice (mode=); --arcade or --dc picks one for a run.",
             path[ARCADE], path[DC]);
    if (getenv("MVC2_FRAMES") != NULL) {
        host_log("%s", text);
        return -1;
    }
#if defined(__3DS__)
    return ctr_ask(text);
#elif defined(__PSP__)
    return psp_ask(text);
#elif defined(MVC2_MISTER)
    return DC;      /* no menu yet: mode = arcade in mvc2.cfg for the other */
#else
    if (!SDL_SUCCEEDED(SDL_ShowMessageBox(&box, &chosen))) {
        return -1;
    }
    return chosen;
#endif
}

static int mode = -1;
static int own_mode = -1;   /* netplay: this side's own, while the other side's version is played */
static const char* path[MODES];
static int found[MODES];

/* before a restart clears the host's layers: the threads that use them stopped, and rd_soft's memory let go of */
static void stop_threads(void) {
#ifdef MVC2_DC_HOLD
    disc_hold_pause();
#endif
#if !defined(__3DS__) || defined(CTR_SOFT)
    rd_soft_stop();
#endif
}

int pick_game(int argc, char** argv) {
    const char* missing[MODES];
    const char* arg = NULL;
    int flag = -1, i;
    mode = -1;
    told[0] = 0;
    why = PICK_QUIT;
    host_stop_hook = stop_threads;
    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--arcade") == 0) {
            flag = ARCADE;
        } else if (strcmp(argv[i], "--dc") == 0) {
            flag = DC;
        } else {
            arg = argv[i];
        }
    }
    read_config();
    for (i = 0; i < MODES; i++) {
        path[i] = getenv(modes[i].env) != NULL ? getenv(modes[i].env)
                  : beside_exe(config_get(modes[i].name) != NULL ? config_get(modes[i].name) : modes[i].folder, folder[i],
                                               sizeof folder[i]);
        if (arg != NULL && (flag == i || flag < 0)) {
            path[i] = arg;
        }
        missing[i] = check(i, path[i]);
        found[i] = missing[i] == NULL;
    }
    if (flag >= 0 && !built[flag]) {
        front_tell("Marvel vs. Capcom 2", "This build has no such mode.");
        return 0;
    }
    /* main RAM too small for the arcade's program (an Old 3DS's 3dsx): the Dreamcast's */
    if (host_ram_size < SH4_RAM_SIZE && built[ARCADE] && flag != DC) {
        if (flag == ARCADE || missing[DC] != NULL) {
            front_tell("Marvel vs. Capcom 2", "Arcade mode needs more memory than a 3dsx has on an Old 3DS. Install the "
                                              "CIA (with FBI) and start it from the HOME Menu, or play the Dreamcast version.");
            return 0;
        }
        flag = DC;
    }
    if (flag >= 0) {
        mode = flag;
    } else if (missing[ARCADE] == NULL && missing[DC] == NULL && getenv("MVC2_FRAMES") != NULL) {
        mode = ARCADE;
    } else if (missing[ARCADE] == NULL && missing[DC] == NULL) {
        for (i = 0; i < MODES; i++) {
            if (config_get("mode") != NULL && strcmp(config_get("mode"), modes[i].name) == 0) {
                mode = i;
            }
        }
        if (mode < 0) {
            mode = ask(path);
            if (mode < 0) {
                return 0;
            }
            config_set("mode", modes[mode].name);
        }
    } else {
        mode = missing[ARCADE] == NULL ? ARCADE : missing[DC] == NULL ? DC : -1;
    }
    if (mode < 0 || missing[mode] != NULL) {
        char text[4000];
        why = mode < 0 ? PICK_NO_DATA : mode == ARCADE ? PICK_NO_ARCADE : PICK_NO_DC;
        int n = snprintf(text, sizeof text, "%s", mode < 0 ? "No game data was found.\n" : "");
        for (i = 0; i < MODES; i++) {
            if (built[i] && (mode < 0 || mode == i) && n < (int)sizeof text) {
                n += snprintf(text + n, sizeof text - n,
                              "\n%s mode needs %s, in %s (or set %s= in " CONFIG ", or %s). %s is missing there, "
                              "or the wrong size.\n",
                              i == ARCADE ? "Arcade" : "Dreamcast", modes[i].needs, path[i], modes[i].name,
                              modes[i].env, missing[i]);
            }
        }
        front_tell("Marvel vs. Capcom 2", text);
        return 0;
    }
    host_log("%s mode, from %s", modes[mode].name, path[mode]);
    return 1;
}

#ifdef MVC2_DC
#ifdef MVC2_MISTER
static const char* unpacking;

static void unpack_progress(uint32_t done, uint32_t total) {
    static uint32_t shown = ~0u;
    uint32_t pct = total > 0 ? (uint32_t)((uint64_t)done * 100 / total) : 0;
    if (pct / 10 != shown) {
        shown = pct / 10;
        host_log("unpacking the disc's files: %u%%", (unsigned)pct);
    }
    mister_unpacking(unpacking, done, total);
}
#elif !defined(__3DS__) && !defined(__PSP__)
static char progress_text[600];     /* the screen's text, for the job under way */

/* a screen with a bar, and the window's title, say how far it is; the window keeps answering */
static void unpack_progress(uint32_t done, uint32_t total) {
    static uint32_t shown = ~0u;
    uint32_t pct = total > 0 ? (uint32_t)((uint64_t)done * 100 / total) : 0;
    SDL_Window* w = SDL_GetKeyboardFocus();
    char title[100];
    sdl_progress("ONE-TIME DISC UNPACK", progress_text, done, total);
    if (pct != shown && w != NULL) {
        shown = pct;
        snprintf(title, sizeof title, "Marvel vs. Capcom 2: unpacking the disc's files, %u%%", (unsigned)pct);
        SDL_SetWindowTitle(w, title);
    }
}
#endif

/* the disc's files from the image in dir, once; 0 when they could not be had */
static int unpack_disc(const char* dir) {
    const char* image = dc_image_find(dir);
    const char* err;
    const char* missing;
    static char text[1500];
#ifdef __3DS__
    snprintf(text, sizeof text,
             "Marvel vs. Capcom 2\n\nONE-TIME DISC UNPACK\n\nThe disc's files are unpacked from\n%.36s\ninto %.30s\n"
             "(210 MB), so the game can read them\nquickly.\n\nThis happens only once. Please don't\nturn off the 3DS "
             "or take out the\nSD card.\n",
             image != NULL ? image : "", dir);
    ctr_unpack_screen(text);
    err = dc_image_unpack(dir, ctr_unpack_progress);
    ctr_unpack_screen(NULL);
#elif defined(__PSP__)
    snprintf(text, sizeof text,
             "ONE-TIME DISC UNPACK\n\nThe disc's files are unpacked from %.40s\ninto %.50s (210 MB),\n"
             "so the game can read them quickly.\n\nThis happens only once. Please don't turn off the PSP\n"
             "or take out the Memory Stick.\n",
             image != NULL ? image : "", dir);
    psp_unpack_screen(text);
    err = dc_image_unpack(dir, psp_unpack_progress);
    psp_unpack_screen(NULL);
#elif defined(MVC2_MISTER)
    unpacking = image != NULL ? image : "";
    err = dc_image_unpack(dir, unpack_progress);
#else
    snprintf(progress_text, sizeof progress_text,
             "THE DISC'S FILES ARE UNPACKED FROM %.60s (210 MB), SO THE GAME CAN READ THEM QUICKLY. THIS HAPPENS ONLY "
             "ONCE.", image != NULL ? image : "ITS IMAGE");
    err = dc_image_unpack(dir, unpack_progress);
    if (SDL_GetKeyboardFocus() != NULL) {
        SDL_SetWindowTitle(SDL_GetKeyboardFocus(), "Marvel vs. Capcom 2");
    }
    if (err != NULL && image != NULL) {
        /* a CHD that can't be unpacked (its folder read-only or full) read in place, as before */
        dc_gd_chd_in_place();
        if (dc_gd_mount(dir)) {
            host_log("disc: %s not unpacked (%s): read in place", image, err);
            return 1;
        }
    }
#endif
    missing = err == NULL ? dc_disc_missing(dir) : NULL;
    if (err == NULL && missing == NULL) {
        return 1;
    }
    if (err != NULL) {
        snprintf(text, sizeof text, "The disc image in %s could not be unpacked: %s.", dir, err);
    } else {
        snprintf(text, sizeof text,
                 "The disc image in %s is not the USA Dreamcast disc: %s is missing from it, or the wrong size.", dir,
                 missing);
    }
    host_log("%s", text);
    why = PICK_BAD_DISC;
#if defined(__3DS__)
    ctr_rom_error = text;
#elif defined(__PSP__)
    psp_tell("Marvel vs. Capcom 2", text);
#elif !defined(MVC2_MISTER)
    if (getenv("MVC2_FRAMES") == NULL) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "Marvel vs. Capcom 2", text, NULL);
    }
#endif
    return 0;
}
#endif

const char* game_title(void) {
    return mode == DC ? "Marvel vs. Capcom 2 (Dreamcast)" : "Marvel vs. Capcom 2 (Arcade)";
}

/* mediums mod: the characters with a switch on F1's ULTIMATE. Each is a bit of host_ultimate, by the game's number */
const struct ULT_CHAR ultimate_chars[ULT_CHARS] = {
    { 63, "team_size", "TEAM SIZE" },   /* no character, but the host's in netplay like them: select.c's MOD_TEAM_SIZE */
    { 62, "recovery", "RECOVERY" },     /* the same, three ways (ULT_RECOVERY): EASY sets 62, FIGHTERZ 60 (pl_com.c's MOD_*) */
    { 61, "easy_crossover", "EASY CROSSOVER" },   /* pl_com.c's MOD_EASY_CROSS */
    { 59, "unfly_fix", "UNFLY FIX" },   /* pl_act.c's MOD_UNFLY_FIX */
    { 0x18, "air_cancel", "AIR CANCEL" },   /* pl_com.c's MOD_AIR_CANCEL: the first Abyss's bit, as no one picks him */
    { 0x19, "half_step_chains", "HALF-STEP CHAINS" },   /* pl_act.c's MOD_HALF_STEP: the second Abyss's */
    { 0x1a, "command_cancel", "COMMAND CANCEL" },       /* pl_act.c's MOD_CMD_CANCEL: the third's */
    { 64, "throw_reverse", "THROW REVERSE" },    /* pl_main.c's MOD_THROW_REVERSE: in host_ultimate_more, as are all from 64 up */
    { 66, "pre_round_movement", "PRE-ROUND MOVES" },     /* vs_sys.h's MOD_PRE_MOVE */
    { 65, "super_jump_options", "SUPER JUMP OPTS" },    /* pl_main.c's MOD_SUPER_JUMP */
    { 67, "power_up_fix", "POWER UP FIX" },    /* s_pl29.c's MOD_JUG_PW_FIX */
    { 68, "no_duplicates", "NO DUPLICATES" },  /* select.c's MOD_NO_DUP: on, no character picked twice; off, as the game was */
    { 0x1b, "ultimate_chun_li", "CHUN-LI" },
    { 0x07, "ultimate_wolverine", "WOLVERINE" },
    { 0x39, "ultimate_bone_claw", "BONE CLAW" },
    { 0x28, "ultimate_gambit", "GAMBIT" },
    { 0x00, "ultimate_ryu", "RYU" },
    { 0x01, "ultimate_zangief", "ZANGIEF" },
    { 0x03, "ultimate_morrigan", "MORRIGAN" },
    { 0x38, "ultimate_commando", "CAPTAIN COMMANDO" },
    { 0x1c, "ultimate_mega_man", "MEGA MAN" },
    { 0x1d, "ultimate_roll", "ROLL" },
    { 0x05, "ultimate_strider", "STRIDER" },
    { 0x37, "ultimate_jin", "JIN" },
    { 0x0c, "ultimate_spider_man", "SPIDER-MAN" },
    { 0x0e, "ultimate_venom", "VENOM" },
    { 0x2e, "ultimate_war_machine", "WAR MACHINE" },
    { 0x33, "ultimate_iron_man", "IRON MAN" },
    { 0x0d, "ultimate_hulk", "HULK" },
    { 0x0b, "ultimate_captain_america", "CAPTAIN AMERICA" },
    { 0x27, "ultimate_ken", "KEN" },
    { 0x06, "ultimate_cyclops", "CYCLOPS" },
    { 0x1e, "ultimate_akuma", "AKUMA" },
    { 0x25, "ultimate_dhalsim", "DHALSIM" },
    { 0x26, "ultimate_bison", "M. BISON" },
    { 0x23, "ultimate_dan", "DAN" },
    { 0x30, "ultimate_omega_red", "OMEGA RED" },
    { 0x22, "ultimate_sakura", "SAKURA" },
    { 0x2d, "ultimate_shuma", "SHUMA-GORATH" },
    { 0x35, "ultimate_blackheart", "BLACKHEART" },
    { 0x2a, "ultimate_storm", "STORM" },
    { 0x21, "ultimate_charlie", "CHARLIE" },
    { 0x29, "ultimate_juggernaut", "JUGGERNAUT" },
    { 0x08, "ultimate_psylocke", "PSYLOCKE" },
    { 0x0f, "ultimate_doom", "DOCTOR DOOM" },
    { 0x2b, "ultimate_sabretooth", "SABRETOOTH" },
    { 0x2c, "ultimate_magneto", "MAGNETO" },
    { 0x24, "ultimate_cammy", "CAMMY" },
    { 0x36, "ultimate_thanos", "THANOS" },
    { 0x32, "ultimate_colossus", "COLOSSUS" },
    { 0x34, "ultimate_sentinel", "SENTINEL" },
    { 0x09, "ultimate_iceman", "ICEMAN" },
    { 0x02, "ultimate_guile", "GUILE" },
    { 0x2f, "ultimate_silver_samurai", "SILVER SAMURAI" },
    { 0x31, "ultimate_spiral", "SPIRAL" },
    { 0x04, "ultimate_anakaris", "ANAKARIS" },
    { 0x14, "ultimate_sonson", "SONSON" },
    { 0x15, "ultimate_amingo", "AMINGO" },
    { 0x17, "ultimate_cable", "CABLE" },
    { 0x11, "ultimate_jill", "JILL" },
    { 0x10, "ultimate_tron", "TRON BONNE" },
    { 0x13, "ultimate_ruby", "RUBY HEART" },
    { 0x16, "ultimate_marrow", "MARROW" },
    { 0x1f, "ultimate_bb_hood", "B.B. HOOD" },
    { 0x3a, "ultimate_servbot", "SERVBOT" },
    { 0x12, "ultimate_hayato", "HAYATO" },
    { 0x20, "ultimate_felicia", "FELICIA" },
};

/* mediums mod: the other games' sets. Each is looked for beside mvsc2.zip, or in the folder above it, then in the
   roms folder beside the game, where the first run's question puts them (main_sdl.c). A zip without the files that
   are read is passed over. */
NAOMI_ZIP* extra_rom_open(int which) {
    static const struct {
        const char* stem;
        const char* files[12];
        uint32_t sizes[12];
    } sets[EXTRA_ROMS] = {
        { "mvsc", { "mvc.01", "mvc.02", "mvc.11m", "mvc.12m" }, { 0x20000, 0x20000, 0x400000, 0x400000 } },
        { "sfa3",
          { "sz3.06c", "sz3.13m", "sz3.14m", "sz3.15m", "sz3.16m", "sz3.17m", "sz3.18m", "sz3.19m", "sz3.20m" },
          { 0x80000, 0x400000, 0x400000, 0x400000, 0x400000, 0x400000, 0x400000, 0x400000, 0x400000 } },
        { "mshvsf",
          { "mvs.08a", "mvs.09b", "mvs.10b", "mvs.13m", "mvs.14m", "mvs.15m", "mvs.16m", "mvs.17m", "mvs.18m", "mvs.19m", "mvs.20m" },
          { 0x80000, 0x80000, 0x80000, 0x400000, 0x400000, 0x400000, 0x400000, 0x400000, 0x400000, 0x400000, 0x400000 } },
        { "xmvsf",
          { "xvs.07", "xvs.08", "xvs.13m", "xvs.15m", "xvs.17m", "xvs.19m" },
          { 0x80000, 0x80000, 0x400000, 0x400000, 0x400000, 0x400000 } },
        { "msh",
          { "msh.01", "msh.02", "msh.09a", "msh.10b", "msh.11m", "msh.12m", "msh.14m", "msh.16m", "msh.18m", "msh.20m" },
          { 0x20000, 0x20000, 0x80000, 0x80000, 0x200000, 0x200000, 0x400000, 0x400000, 0x400000, 0x400000 } },
        { "xmcota",
          { "xmn.01a", "xmn.02a", "xmn.11m", "xmn.12m" },
          { 0x20000, 0x20000, 0x200000, 0x200000 } },
        { "vsav",
          { "vm3.01", "vm3.02", "vm3.06a", "vm3.07b", "vm3.08a", "vm3.11m", "vm3.12m", "vm3.14m", "vm3.16m", "vm3.18m", "vm3.20m" },
          { 0x20000, 0x20000, 0x80000, 0x80000, 0x80000, 0x400000, 0x400000, 0x400000, 0x400000, 0x400000, 0x400000 } },
    };
    static const char* const places[] = { "%s/%s.zip", "%s/../%s.zip", "%s/%s/%s.zip", "%s/../%s/%s.zip" };
    const char* stem = sets[which].stem;
    const char* dir = naomi_rom_dir()[0] ? naomi_rom_dir() : "roms";
    char path[1100], name[32];
    unsigned i, k;
    for (i = 0; i <= sizeof places / sizeof places[0]; i++) {
        NAOMI_ZIP* z;
        if (i == sizeof places / sizeof places[0]) {
            snprintf(name, sizeof name, "roms/%s.zip", stem);
            snprintf(path, sizeof path, "%s", host_save_path(name));
        } else if (i < 2) {
            snprintf(path, sizeof path, places[i], dir, stem);
        } else {
            snprintf(path, sizeof path, places[i], dir, stem, stem);
        }
        if ((z = naomi_zip_open(path)) == NULL) {
            continue;
        }
        for (k = 0; k < 12 && sets[which].files[k] != NULL; k++) {
            if (!naomi_zip_has(z, sets[which].files[k], sets[which].sizes[k])) {
                break;
            }
        }
        if (k == 12 || sets[which].files[k] == NULL) {
            return z;
        }
        naomi_zip_close(z);
    }
    return NULL;
}

int ultimate_on(int which) {
    const char* v = config_get(ultimate_chars[which].key);
    return v == NULL || strcmp(v, "off") != 0;
}

/* RECOVERY's three: OFF, EASY and FIGHTERZ (the default), as mvc2.cfg has them */
static const char* const recovery_words[3] = { "OFF", "EASY", "FIGHTERZ" };

static int recovery_saved(void) {
    const char* v = config_get("recovery");
    if (v == NULL) {
        v = config_get("heavy_teching");    /* the test version's switch */
        return v != NULL && strcmp(v, "off") == 0 ? 0 : 2;
    }
    return strcmp(v, "off") == 0 ? 0 : strcmp(v, "easy") == 0 ? 1 : 2;
}

/* mediums mod: the rebuilds that take something from another game's set (the required zips). Without all of a
   character's, its switch is greyed out on F1's ULTIMATE (NEEDS ...) and it plays MvC2's own; in netplay a rebuild is
   played only if both sides have its zips (net_play.c sends this side's ultimate_ok_local in the ready). ok: a check
   more than the zip's files being there, or NULL */
int sfa3_cota_ok(void);     /* sfa3_spr.c */
static const struct {
    uint8_t type, zips;
    int (*ok)(void);
} ultimate_needs[] = {
    { 0x03, 1 << EXTRA_MVC1, NULL },      /* Morrigan: Eternal Slumber's piano and voice */
    { 0x00, 1 << EXTRA_SFA3, NULL },      /* Ryu: the elbow */
    { 0x01, 1 << EXTRA_SFA3, NULL },      /* Zangief */
    { 0x1b, 1 << EXTRA_SFA3, NULL },      /* Chun-Li: the flip kick, Spinning Bird Kick and its shout */
    { 0x21, 1 << EXTRA_SFA3, NULL },      /* Charlie: the knee */
    { 0x22, 1 << EXTRA_SFA3, NULL },      /* Sakura: Sakura Otoshi */
    { 0x25, 1 << EXTRA_SFA3, NULL },      /* Dhalsim: Yoga Stream's fire and shouts */
    { 0x26, 1 << EXTRA_SFA3, NULL },      /* M. Bison: the psycho waves and auras */
    { 0x27, 1 << EXTRA_SFA3, NULL },      /* Ken: the step kick */
    { 0x1e, 1 << EXTRA_MSHVSF, NULL },    /* Akuma: the older dive kick */
    { 0x35, 1 << EXTRA_MSHVSF, NULL },    /* Blackheart: Mephisto's grab, Inferno's fire and lightning */
    { 0x29, 1 << EXTRA_XMVSF, NULL },     /* Juggernaut: the grab's hand and cracks */
    { 0x36, 1 << EXTRA_MSH, NULL },       /* Thanos: the rocks, fire and Time Gem */
    { 0x09, 1 << EXTRA_COTA, NULL },      /* Iceman: the Ice Beam's sound */
    { 0x31, 1 << EXTRA_COTA, NULL },      /* Spiral: Switch's sounds */
    { 0x34, 1 << EXTRA_COTA, sfa3_cota_ok },  /* Sentinel: his drawings */
    { 0x20, 1 << EXTRA_VSAV, NULL },      /* Felicia: Toy Touch, the head ride, Hissing Charge */
};
static const char* const extra_zip_name[EXTRA_ROMS] = {
    "MVSC.ZIP", "SFA3.ZIP", "MSHVSF.ZIP", "XMVSF.ZIP", "MSH.ZIP", "XMCOTA.ZIP", "VSAV.ZIP",
};
static int zips_known;
static unsigned zips_have;      /* a bit each EXTRA_ set found */
static uint64_t ok_local;       /* the rebuilds this side can play: every bit but those whose zips are missing */

/* looked again at each game's start, so a zip added since counts */
static void ultimate_needs_look(void) {
    unsigned i;
    zips_have = 0;
    for (i = 0; i < EXTRA_ROMS; i++) {
        NAOMI_ZIP* z = extra_rom_open((int)i);
        if (z != NULL) {
            naomi_zip_close(z);
            zips_have |= 1u << i;
        }
    }
    ok_local = ~(uint64_t)0;
    for (i = 0; i < sizeof ultimate_needs / sizeof ultimate_needs[0]; i++) {
        if ((zips_have & ultimate_needs[i].zips) != ultimate_needs[i].zips ||
            (ultimate_needs[i].ok != NULL && !ultimate_needs[i].ok())) {
            ok_local &= ~((uint64_t)1 << ultimate_needs[i].type);
        }
    }
    zips_known = 1;
}

uint64_t ultimate_ok_local(void) {
    if (!zips_known) {
        ultimate_needs_look();
    }
    return ok_local;
}

/* "NEEDS XMCOTA.ZIP" for a row this side can't play, else NULL */
const char* ultimate_needs_word(int which) {
    static char buf[40];
    int type = ultimate_chars[which].type;
    unsigned i, k;
    if (type >= 64 || ultimate_ok_local() >> type & 1) {
        return NULL;
    }
    for (i = 0; i < sizeof ultimate_needs / sizeof ultimate_needs[0]; i++) {
        if (ultimate_needs[i].type == type) {
            for (k = 0; k < EXTRA_ROMS; k++) {
                if (ultimate_needs[i].zips >> k & 1) {
                    snprintf(buf, sizeof buf, "NEEDS %s", extra_zip_name[k]);
                    return buf;
                }
            }
        }
    }
    return "NEEDS A ZIP";
}

/* a row's value as F1 shows it */
const char* ultimate_word(int which) {
    if (which == ULT_RECOVERY) {
        return recovery_words[recovery_saved()];
    }
    return ultimate_on(which) ? "ON" : "OFF";
}

int ultimate_playing(int which) {
    int type = ultimate_chars[which].type;
    return (type < 64 ? host_ultimate : host_ultimate_more) >> (type & 63) & 1;
}

/* the same, as the game plays it */
const char* ultimate_playing_word(int which) {
    if (which == ULT_RECOVERY) {
        return recovery_words[host_ultimate >> 60 & 1 ? 2 : host_ultimate >> 62 & 1 ? 1 : 0];
    }
    return ultimate_playing(which) ? "ON" : "OFF";
}

/* every character's switch, for the game. MVC2_ULTIMATE=hex: a test run's */
uint64_t config_ultimate(void) {
    const char* e = getenv("MVC2_ULTIMATE");
    uint64_t bits = 0;
    int i;
    for (i = 0; i < ULT_CHARS; i++) {
        if (i == ULT_RECOVERY && getenv("MVC2_FRAMES") == NULL) {
            bits |= (uint64_t)(recovery_saved() == 1) << 62 | (uint64_t)(recovery_saved() == 2) << 60;
        } else if (ultimate_chars[i].type < 64) {
            bits |= (uint64_t)(getenv("MVC2_FRAMES") != NULL || ultimate_on(i)) << ultimate_chars[i].type;
        }
    }
    return e != NULL ? strtoull(e, NULL, 16) : bits;
}

/* the switches numbered 64 and up. MVC2_ULTIMATE_MORE=hex, or MVC2_THROW_REVERSE=0 or 1: a test run's */
uint64_t config_ultimate_more(void) {
    const char* e = getenv("MVC2_ULTIMATE_MORE");
    const char* t = getenv("MVC2_THROW_REVERSE");
    uint64_t bits = 0;
    int i;
    for (i = 0; i < ULT_CHARS; i++) {
        if (ultimate_chars[i].type >= 64) {
            bits |= (uint64_t)(getenv("MVC2_FRAMES") != NULL || ultimate_on(i)) << (ultimate_chars[i].type - 64);
        }
    }
    if (t != NULL) {
        bits = (bits & ~(uint64_t)1) | (atoi(t) != 0);
    }
    return e != NULL ? strtoull(e, NULL, 16) : bits;
}

/* step: 1 or -1, RECOVERY's way through its three */
void ultimate_turn(int which, int step) {
    if (which == ULT_RECOVERY) {
        static const char* const keys[3] = { "off", "easy", "fighterz" };
        config_set("recovery", keys[(recovery_saved() + 3 + step) % 3]);
    } else {
        config_set(ultimate_chars[which].key, ultimate_on(which) ? "off" : "on");
    }
    host_ultimate = config_ultimate() & ultimate_ok_local();
    host_ultimate_more = config_ultimate_more();
}

int start_game(void) {
    const char* unlock = getenv("MVC2_UNLOCK");
#ifdef MVC2_NETPLAY
    if (own_mode >= 0 && !net_play()) {
        mode = own_mode;    /* alone again after a session */
        own_mode = -1;
    }
#endif
    /* again at each start: a switch clears it */
    if (unlock != NULL) {
        host_unlock = atoi(unlock) != 0;
    } else {
        unlock = getenv("MVC2_FRAMES") == NULL ? config_get("unlock") : NULL;
        host_unlock = unlock != NULL && strcmp(unlock, "all") == 0;
    }
    {
        /* the arcade board's country, as its BIOS sets it */
        const char* region = getenv("MVC2_REGION");
        int i;
        host_country = region == NULL && getenv("MVC2_FRAMES") == NULL ? config_region() : 1;
        for (i = 0; region != NULL && i < REGIONS; i++) {
            if (strcmp(region, region_name(i)) == 0) {
                host_country = i;
            }
        }
    }
    if (getenv("MVC2_FREEPLAY") != NULL) {
        host_freeplay = atoi(getenv("MVC2_FREEPLAY")) != 0;
    } else {
        host_freeplay = getenv("MVC2_FRAMES") == NULL && config_get("freeplay") != NULL &&
                        strcmp(config_get("freeplay"), "on") == 0;
    }
    ultimate_needs_look();      /* mediums mod: the required zips, again */
    host_ultimate = config_ultimate() & ultimate_ok_local();
    host_ultimate_more = config_ultimate_more();
#ifdef MVC2_NETPLAY
    net_settings(&host_unlock, &host_freeplay, &host_country, &host_ultimate, &host_ultimate_more);
    if (net_play()) {
        host_ultimate &= net_ultimate_ok();     /* mediums mod: only what both sides have the zips for */
    }
#endif
#ifdef MVC2_ARCADE
    if (mode == ARCADE) {
        int started;
#ifdef MVC2_DC_HOLD
        disc_hold_drop();
#endif
        host_keep_program(&arc_program);
        started = naomi_init(&arc_program, path[mode]);
#ifdef MVC2_MISTER
        if (!started && naomi_rom_unpack_failed()) {
            why = PICK_NO_ROOM;
        }
#endif
        return started;
    }
#endif
#ifdef MVC2_DC
    if (mode == DC) {
        HOST_CRUMB("checking the disc's files");
        /* MVC2_UNPACK_AGAIN=1 (tests): the image unpacked even over its files */
        int again = getenv("MVC2_UNPACK_AGAIN") != NULL && atoi(getenv("MVC2_UNPACK_AGAIN")) != 0 &&
                    dc_image_find(path[mode]) != NULL;
        if (!dc_gd_mount(path[mode]) && (again || dc_disc_missing(path[mode]) != NULL) && !unpack_disc(path[mode])) {
            return 0;
        }
        HOST_CRUMB("host_keep_program");
        host_keep_program(&dc_program);
        HOST_CRUMB("dc_init");
        if (!dc_init(&dc_program, path[mode])) {
            return 0;
        }
#ifdef MVC2_DC_HOLD
        disc_hold_start(path[mode]);
#endif
        return 1;
    }
#endif
    return 0;
}

int game_is_dc(void) {
    return mode == DC;
}

/* the other side's version, when this one has its data */
int game_take(int dc) {
    int m = dc ? DC : ARCADE;
    if (!built[m] || !found[m] || (m == ARCADE && host_ram_size < SH4_RAM_SIZE)) {
        return 0;
    }
    if (m != mode) {
        own_mode = own_mode < 0 ? mode : own_mode;
        mode = m;
        host_log("%s mode, from %s, as the other side plays", modes[mode].name, path[mode]);
    }
    return 1;
}

/* the running game's data, for netplay: 64 pieces of the arcade's ROM, or the Dreamcast's 1ST_READ.BIN */
uint64_t game_data_id(void) {
    static unsigned char buf[4096];
    uint64_t h = 1469598103934665603ull;
    uint32_t i, k;
    if (mode == ARCADE) {
        uint32_t size = naomi_rom_size();
        for (i = 0; i < 64; i++) {
            if (!naomi_rom_read(size / 64 * i, buf, sizeof buf)) {
                return 0;
            }
            for (k = 0; k < sizeof buf; k++) {
                h = (h ^ buf[k]) * 1099511628211ull;
            }
        }
        return h ^ size;
    }
#ifdef MVC2_DC
    if (mode == DC) {
        long size = 0, at;
        DC_FILE* f = dc_file_open(dc_gd_path("1ST_READ.BIN"), &size);
        if (f == NULL) {
            return 0;
        }
        for (at = 0; at < size; at += (long)sizeof buf) {
            size_t n = dc_file_read(f, at, buf, sizeof buf);
            for (k = 0; k < n; k++) {
                h = (h ^ buf[k]) * 1099511628211ull;
            }
        }
        dc_file_close(f);
        return h ^ (uint64_t)size;
    }
#endif
    return 0;
}

int switch_game(void) {
    int other = mode == ARCADE ? DC : ARCADE;
    if (!found[other]) {
        host_log("no %s data in %s to switch to", modes[other].name, path[other]);
        return 1;
    }
    host_restart();
    mode = other;
    host_log("%s mode, from %s", modes[mode].name, path[mode]);
    return start_game();
}
