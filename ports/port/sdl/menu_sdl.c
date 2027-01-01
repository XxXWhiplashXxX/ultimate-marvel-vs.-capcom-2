/*
 * menu_sdl.c  The F1 menu over the paused game, on tabs: CONTROLS (each player's keys and buttons), SETTINGS (the
 * sound's output, mode and volume, unlock all, the region, the test menu, a restart, the update reminder and exit),
 * ULTIMATE (the mod's: its tweaks, and a switch for each character it changes), DISPLAY (the picture and the pacing) and NETPLAY (netmenu_sdl.c). A newer release shows at the top on every tab,
 * where UPDATE NOW installs it; its box is also the note at the start. Drawn in menu_look.c's look; the keys, a
 * controller or the mouse work it
 */

#include <stdio.h>
#include <string.h>

#include "sdl_front.h"

#include "naomi_host.h"
#include "rd.h"
#include "input_sdl.h"
#include "menu_sdl.h"
#include "menu_font.h"
#include "menu_look.h"
#include "snd.h"
#include "update_check.h"
#ifdef MVC2_NETPLAY
#include "net_play.h"
#include "netmenu_sdl.h"
#endif

enum { SCALE = 2, CW = 6 * SCALE, CH = 18, LEFT = 32, TOP = 16 };     /* lines of up to 18, closer when more */

static uint32_t* dst;
static int dst_w, dst_h, line_h = CH;

static void draw_text(int col, int line, const char* s, uint32_t color) {
    int x = LEFT + col * CW;
    for (; *s != 0 && x + CW <= dst_w - LEFT / 2; s++, x += CW) {
        char c[2] = { *s, 0 };
        menu_text(dst, dst_w, dst_h, x, TOP + line * line_h, c, color, SCALE);
    }
}

static const char* const labels[ACTIONS] = {
    "UP", "DOWN", "LEFT", "RIGHT", "LIGHT PUNCH", "MEDIUM PUNCH", "HEAVY PUNCH", "ASSIST 1",
    "LIGHT KICK", "MEDIUM KICK", "HEAVY KICK", "ASSIST 2", "START", "COIN / TAUNT",
};

/* CONTROLS has the keys, ROW_SET_ALL, ROW_CLEAR and ROW_DEFAULTS, DISPLAY the picture's rows and the pacing's, ULTIMATE the mod's, SETTINGS the rest; NETPLAY is
   netmenu_sdl.c's */
enum {
    PAGE_CONTROLS, PAGE_SETTINGS, PAGE_ULTIMATE, PAGE_DISPLAY,
#ifdef MVC2_NETPLAY
    PAGE_NETPLAY,
#endif
    PAGES
};
enum {
    ROW_SET_ALL = ACTIONS, ROW_CLEAR, ROW_DEFAULTS, ROW_RENDERER, ROW_PICTURE, ROW_SPRITES, ROW_HUD, ROW_FULL, ROW_RATE, ROW_VSYNC, ROW_VRR,
    ROW_OUTPUT, ROW_MODE, ROW_VOLUME, ROW_UNLOCK, ROW_REGION, ROW_TEST, ROW_RESTART, ROW_UPDATE, ROW_DONE,
    ROW_EXIT, ROW_MEDIUMS, ROW_LIGHTS, ROW_JUMP, ROW_EASY, ROW_LPLK, ROW_NAMES, ROW_CHARS, ROWS = ROW_CHARS + ULT_CHARS
};

/* a row left out: the sound's mode but on Windows */
static int row_hidden(int a) {
    return a == ROW_MODE && sdl_audio_mode() < 0;
}

/* the arcade's region and test menu: greyed out in the Dreamcast version */
static int arcade(void) {
    return strstr(game_title(), "Dreamcast") == NULL;
}

/* each tab's rows: from its first to the next tab's first */
static int page_first(int p) {
    return p == PAGE_CONTROLS ? 0 : p == PAGE_DISPLAY ? ROW_RENDERER : p == PAGE_ULTIMATE ? ROW_MEDIUMS : ROW_OUTPUT;
}

static int page_end(int p) {
    return p == PAGE_CONTROLS ? ROW_DEFAULTS + 1 : p == PAGE_DISPLAY ? ROW_OUTPUT : p == PAGE_ULTIMATE ? ROWS : ROW_MEDIUMS;
}

/* the tabs of rows with values: all but CONTROLS and NETPLAY */
static int page_rows(int p) {
    return p == PAGE_SETTINGS || p == PAGE_ULTIMATE || p == PAGE_DISPLAY;
}

/* a row whose value turns */
static int row_value(int a) {
    return a < ROW_TEST || a == ROW_UPDATE || a >= ROW_MEDIUMS;
}

/* the rate: netplay's own while it plays */
static int netting(void) {
#ifdef MVC2_NETPLAY
    return net_on();
#else
    return 0;
#endif
}

/* rows that can't be chosen now: the region and the test menu are the arcade's, the rate netplay's, and the characters
   the host's while netplay lasts */
static int row_off(int a) {
    if (a >= ROW_CHARS && ultimate_needs_word(a - ROW_CHARS) != NULL) {
        return 1;   /* mediums mod: its zip is missing */
    }
    return a == ROW_RATE || a >= ROW_CHARS ? netting() : (a == ROW_REGION || a == ROW_TEST) && !arcade();
}

/* DISPLAY's and SETTINGS' groups: the name over each group's first row ("" for a gap alone), or NULL */
static const char* group(int a) {
    return a == ROW_RENDERER     ? "SCREEN"
           : a == ROW_RATE       ? "TIMING"
           : a == ROW_OUTPUT     ? "SOUND"
           : a == ROW_UNLOCK     ? "GAME"
           : a == ROW_UPDATE     ? "UPDATES"
           : a == ROW_DONE       ? ""
           : a == ROW_MEDIUMS    ? "TWEAKS"
           : a == ROW_CHARS + ULT_RULES ? "CHARACTERS"
                                 : NULL;
}

/* ULTIMATE's rules and characters stand two to a line (mediums mod). Of the characters' lines only CHAR_LINES show at
   once; they scroll to keep the chosen row in sight, so more characters don't squeeze every tab's lines */
enum { RULE_LINES = (ULT_RULES + 1) / 2, CHAR_LINES = 6, GRID_COL = 27, GRID_VALUE = 17 };
static int char_top; /* the first characters' line shown */
static int seen_row = -1;  /* the chosen row as last drawn */

/* Capcom's characters in the left column and Marvel's in the right, as on the select screen. Marvel's, by the game's
   numbers (include/fighter.h): 0x06-0x0f, 0x16, 0x17, 0x28-0x36 and 0x39 */
static int marvel(int a) {
    const uint64_t those = (uint64_t)0x3FF << 6 | (uint64_t)3 << 22 | (uint64_t)0x7FFF << 40 | (uint64_t)1 << 57;
    return (int)(those >> ultimate_chars[a - ROW_CHARS].type & 1);
}

/* a character's line in its column */
static int char_at(int a) {
    int b, n = 0;
    for (b = ROW_CHARS + ULT_RULES; b < a; b++) {
        n += marvel(b) == marvel(a);
    }
    return n;
}

static int all_char_lines(void) {
    int a, n[2] = { 0, 0 };
    for (a = ROW_CHARS + ULT_RULES; a < ROWS; a++) {
        n[marvel(a)]++;
    }
    return n[0] > n[1] ? n[0] : n[1];
}

static int grid_row(int a) {
    return a >= ROW_CHARS;
}

static int grid_col(int a) {
    int k = a - ROW_CHARS;
    return grid_row(a) && (k < ULT_RULES ? k % 2 : marvel(a)) ? GRID_COL : 0;
}

/* the column of a grid row's value v: further left when it would run off the screen (RECOVERY's longest) */
static int grid_value(int a, const char* v) {
    int col = grid_col(a) + GRID_VALUE, last = 47 - (int)strlen(v);
    return col < last ? col : last;
}

/* the line each row is on: CONTROLS' keys, then DEFAULT CONTROLS; DISPLAY's and SETTINGS' rows in groups, each after a
   gap and its name. A hidden row takes no line */
static int row_line(int a) {
    int i, line = 1;
    if (grid_row(a)) {
        int k = a - ROW_CHARS;
        if (k < ULT_RULES) {
            return row_line(ROW_NAMES) + 1 + k / 2;
        }
        k = char_at(a) - char_top;
        /* a line more than the rules' gap and box top: CAPCOM and MARVEL */
        return k < 0 || k >= CHAR_LINES ? -1 : row_line(ROW_NAMES) + RULE_LINES + 4 + k;
    }
    if (a < ACTIONS) {
        return 4 + a;
    }
    if (a >= ROW_SET_ALL && a <= ROW_DEFAULTS) {
        return 5 + a;
    }
    for (i = a >= ROW_MEDIUMS ? ROW_MEDIUMS : a >= ROW_OUTPUT ? ROW_OUTPUT : ROW_RENDERER; i <= a; i++) {
        line += group(i) == NULL ? 0 : group(i)[0] != 0 ? 2 : 1;
        line += i < a && !row_hidden(i);
    }
    return line;
}

static const char* const pictures[] = { "exact", "fast", "lite+fast", "fast+half" };
enum { PICTURES = sizeof pictures / sizeof pictures[0] };

static const char* picture(void) {
    return config_get("render") != NULL ? config_get("render") : "exact";
}

/* the GPU's: its resolution and aa */
static const struct {
    const char *name, *resolution, *aa;
} gpu_pictures[] = {
    { "auto", "auto", "1" }, { "auto, aa 2x", "auto", "2" }, { "auto, aa 3x", "auto", "3" }, { "auto, aa 4x", "auto", "4" },
    { "4.2x", "4.2", "1" }, { "1x, the arcade's", "1", "1" },
};
enum { GPU_PICTURES = sizeof gpu_pictures / sizeof gpu_pictures[0] };

static int gpu_picture(void) {
    const char* r = config_get("resolution") != NULL ? config_get("resolution") : "auto";
    const char* a = config_get("aa") != NULL ? config_get("aa") : "1";
    int i;
    for (i = 0; i < GPU_PICTURES; i++) {
        if (strcmp(r, gpu_pictures[i].resolution) == 0 && strcmp(a, gpu_pictures[i].aa) == 0) {
            return i;
        }
    }
    return -1;
}

/* texel's choices take its grid too */
static const char* const sprite_modes[] = { "sharp", "texel", "texel, own grids", "smooth", "pixel", "arcade" };
enum { SPRITE_MODES = sizeof sprite_modes / sizeof sprite_modes[0], OBJECT_GRID = 2 };

static int sprites(void) {
    const char* s = config_get("sprites") != NULL ? config_get("sprites") : "sharp";
    const char* g = config_get("texel_grid");
    int i;
    for (i = 0; i < SPRITE_MODES; i++) {
        if (strcmp(s, sprite_modes[i]) == 0) {
            return i == 1 && g != NULL && strcmp(g, "object") == 0 ? OBJECT_GRID : i;
        }
    }
    return 0;
}

static void change_sprites(int way) {
    int now = (sprites() + way + SPRITE_MODES) % SPRITE_MODES;
    config_set("sprites", now == OBJECT_GRID ? "texel" : sprite_modes[now]);
    config_set("texel_grid", now == OBJECT_GRID ? "object" : "shared");
#ifdef MVC2_SDL3
    view_settings();
#endif
}

static const char* const hud_modes[] = { "arcade", "smooth", "sharp" };
enum { HUD_MODES = sizeof hud_modes / sizeof hud_modes[0] };

static const char* hud(void) {
    return config_get("hud") != NULL ? config_get("hud") : "arcade";
}

static void change_hud(int way) {
    int i, now = 0;
    for (i = 0; i < HUD_MODES; i++) {
        if (strcmp(hud(), hud_modes[i]) == 0) {
            now = i;
        }
    }
    config_set("hud", hud_modes[(now + way + HUD_MODES) % HUD_MODES]);
#ifdef MVC2_SDL3
    view_settings();
#endif
}

static void change_picture(int way) {
    int i, now = -1;
#ifdef MVC2_SDL3
    if (renderer_kind() != RENDERER_SOFT) {
        now = gpu_picture();
        now = now < 0 ? 0 : (now + way + GPU_PICTURES) % GPU_PICTURES;
        config_set("resolution", gpu_pictures[now].resolution);
        config_set("aa", gpu_pictures[now].aa);
        view_settings();
        return;
    }
#endif
    for (i = 0; i < PICTURES; i++) {
        if (strcmp(picture(), pictures[i]) == 0) {
            now = i;
        }
    }
    now = now < 0 ? 0 : (now + way + PICTURES) % PICTURES;
    config_set("render", pictures[now]);
    rd_quality(pictures[now]);
}

/* the sound's output (sdl_audio.c), at once, kept in mvc2.cfg as audio_device: the default, then each output SDL
   lists, by its name */
static const char* output(void) {
    const char* name = config_get("audio_device");
    return name != NULL && name[0] != 0 ? name : "default";
}

static void change_output(int way) {
    int n = sdl_audio_outputs(), i, now = -1;
    for (i = 0; i < n; i++) {
        if (strcmp(output(), sdl_audio_output(i)) == 0) {
            now = i;
        }
    }
    now = (now + 1 + way + n + 1) % (n + 1) - 1;    /* -1, the default */
    config_set("audio_device", sdl_audio_output(now));
    sdl_audio_use(output());
}

/* the sound's mode (sdl_audio.c), at once, kept in mvc2.cfg as audio_exclusive: exclusive (on) or shared (off,
   the default) */
static void change_mode(void) {
    if (sdl_audio_mode() < 0) {
        return;     /* Windows only */
    }
    config_set("audio_exclusive", sdl_audio_mode() == AUDIO_SHARED ? "on" : "off");
    sdl_audio_mode_changed();
}

/* the sound's volume, at once, kept in mvc2.cfg as volume: 0 to 100 in steps of 5 */
static void change_volume(int way) {
    snd_save_volume((snd_volume() + 2) / 5 * 5 + way * 5);
}

/* unlock all and the region, in mvc2.cfg, from the next start (the game takes them as it starts) */
static int unlock_saved(void) {
    const char* v = config_get("unlock");
    return v != NULL && strcmp(v, "all") == 0;
}

static int unlock_waiting(void) {
    return unlock_saved() != (host_unlock != 0);
}

static void change_region(int way) {
    config_set("region", region_name((config_region() + (way < 0 ? REGIONS - 1 : 1)) % REGIONS));
}

/* the arcade playing, and the setting another country for its next start (the Dreamcast's disc is the USA's) */
static int region_waiting(void) {
    return arcade() && config_region() != host_country;
}

/* a row whose change waits for a restart: its "*", and "(NEW)" while the change waits */
static int row_star(int a) {
    return a == ROW_UNLOCK || a == ROW_REGION;
}

static int row_new(int a) {
    return a == ROW_UNLOCK ? unlock_waiting() : a == ROW_REGION ? region_waiting() : 0;
}

static int changes_waiting(void) {
    int a;
    for (a = ROW_RENDERER; a < ROWS; a++) {
        if (!row_hidden(a) && row_new(a)) {
            return 1;
        }
    }
    return 0;
}

static const char* renderer_note;

/* GPU, GL and SOFT in turn (dir 1 or -1); the GPU falls to OpenGL and OpenGL to SOFT where they can't start */
static void change_renderer(int dir) {
#ifdef MVC2_SDL3
    int want = (renderer_kind() + (dir < 0 ? 1 : 2)) % 3;
    int now = renderer_set(want);
    config_set("renderer", now == RENDERER_SOFT ? "soft" : want == RENDERER_GL ? "gl" : "gpu");
    renderer_note = now == want           ? NULL
                    : now == RENDERER_GL  ? "NO VULKAN OR D3D12"
                    : want == RENDERER_GL ? "NO OPENGL"
                                          : "NO GPU OR OPENGL";
#else
    (void)dir;
    renderer_note = "THE SDL3 BUILD'S";
#endif
}

/* a setting of a few words in mvc2.cfg: the one set, the first (the default) when it's none of them */
static const char* const three[] = { "auto", "on", "off" };
static const char* const rates[] = { "dc", "arcade", "arcade15" };

static const char* word(const char* key, const char* const* words, int n) {
    const char* v = config_get(key);
    int i;
    for (i = 0; i < n; i++) {
        if (v != NULL && strcmp(v, words[i]) == 0) {
            return words[i];
        }
    }
    return words[0];
}

/* the next word (way 1) or the one before, kept in mvc2.cfg; from one not in the list, the first */
static void turn_word(const char* key, const char* const* words, int n, int way) {
    const char* v = config_get(key);
    int i;
    for (i = 0; i < n && (v == NULL || strcmp(v, words[i]) != 0); i++) {
    }
    config_set(key, words[v == NULL ? (n + way) % n : i == n ? 0 : (i + n + way) % n]);
}

/* the rate's name and its frames a second; a number of mvc2.cfg's own as it is */
static const char* rate_name(void) {
    static char text[32];
    const char* v = config_get("rate");
    const char* w = word("rate", rates, 3);
    if (v != NULL && strcmp(v, w) != 0 && config_rate() != 27000000.0 / (858.0 * 525.0)) {
        snprintf(text, sizeof text, "%.2f", config_rate());
    } else {
        snprintf(text, sizeof text, "%s %.2f", w, config_rate());
    }
    return text;
}

/* mediums mod: an ULTIMATE row's value in netplay, the host's */
static const char* host_word(int which) {
    static char buf[32];
    if (ultimate_needs_word(which) != NULL) {
        return ultimate_needs_word(which);  /* mediums mod: plays MvC2's own without it */
    }
    snprintf(buf, sizeof buf, "%-4s (THE HOST'S)", ultimate_playing_word(which));
    return buf;
}

static const char* setting(int a, char* buf, size_t size) {
    size_t i;
    if (a == ROW_RENDERER) {
        static const char* const kinds[] = { "SOFT", "GL", "GPU" };
        snprintf(buf, size, "%s%s%s", kinds[renderer_kind()], renderer_note != NULL ? "  " : "",
                 renderer_note != NULL ? renderer_note : "");
    } else if (a == ROW_SPRITES) {
        snprintf(buf, size, "%s%s", sprite_modes[sprites()], renderer_gpu() ? "" : "  (GPU ONLY)");
    } else if (a == ROW_HUD) {
        snprintf(buf, size, "%s%s", hud(), renderer_gpu() ? "" : "  (GPU ONLY)");
    } else if (a == ROW_FULL) {
        static const char* const kinds[] = { "OFF", "DESKTOP", "EXCLUSIVE" };
        snprintf(buf, size, "%s", kinds[fullscreen_kind()]);
    } else if (a == ROW_RATE) {
        snprintf(buf, size, "%s", rate_name());
    } else if (a == ROW_VSYNC) {
        /* auto: as it went */
        snprintf(buf, size, "%s%s", word("vsync", three, 3), word("vsync", three, 3) != three[0] ? ""
                                  : vsync_now() == 1 ? " (ON)" : vsync_now() == 0 ? " (OFF)" : "");
    } else if (a == ROW_VRR) {
        /* auto: as the pacing found it; only exclusive full screen's */
        snprintf(buf, size, "%s%s%s", word("vrr", three, 3), word("vrr", three, 3) != three[0] ? ""
                 : vrr_now() == 1 ? " (ON)" : vrr_now() == 0 ? " (OFF)" : "",
                 fullscreen_kind() == FULL_EXCLUSIVE ? "" : "  (EXCLUSIVE ONLY)");
    } else if (a == ROW_UNLOCK) {
        snprintf(buf, size, "%s", unlock_saved() ? "ON" : "OFF");
    } else if (a >= ROW_MEDIUMS && a <= ROW_NAMES) {      /* mediums mod */
        snprintf(buf, size, "%s", input_mod_word(a - ROW_MEDIUMS));
    } else if (a >= ROW_CHARS) {
        snprintf(buf, size, "%s", ultimate_word(a - ROW_CHARS));
    } else if (a == ROW_UPDATE) {
        snprintf(buf, size, "%s", update_remind() ? "ON" : "OFF");
    } else if (a == ROW_OUTPUT) {
        /* N/A: not there or didn't open, the default playing; cut to the screen's width */
        size_t fit = (size_t)((dst_w - LEFT - LEFT / 2) / CW - 14 - 4);
        snprintf(buf, size, "%s%s", sdl_audio_on_default() ? "N/A: " : "", output());
        if (fit >= 3 && fit < size && strlen(buf) > fit) {
            strcpy(buf + fit - 2, "..");
        }
    } else if (a == ROW_MODE) {
        static const char* const modes[] = { "SHARED", "EXCLUSIVE", "SHARED (exclusive refused)" };
        snprintf(buf, size, "%s", modes[sdl_audio_mode()]);
    } else if (a == ROW_VOLUME) {
        snprintf(buf, size, "%3d", snd_volume());     /* three wide, so the meter after it stays put */
    } else if (a == ROW_REGION) {
        snprintf(buf, size, "%s", region_name(config_region()));
    } else if (renderer_kind() != RENDERER_SOFT) {
        /* OpenGL: the resolution, not the aa */
        int i = gpu_picture(), w = 0, h = 0;
        int aa_off = renderer_kind() == RENDERER_GL && i >= 0 && strcmp(gpu_pictures[i].aa, "1") != 0;
#ifdef MVC2_SDL3
        view_drawn(&w, &h);
#endif
        snprintf(buf, size, "%s: %d by %d%s", i >= 0 ? gpu_pictures[i].name : "mvc2.cfg's", w, h,
                 aa_off ? "  (AA GPU ONLY)" : "");
    } else {
        snprintf(buf, size, "%s", picture());
    }
    for (i = 0; buf[i] != 0; i++) {
        buf[i] = buf[i] >= 'a' && buf[i] <= 'z' ? buf[i] - 'a' + 'A' : buf[i];
    }
    return buf;
}

/* waiting for a key or button: for the chosen control only, or (SET ALL) for each control in turn, from row down */
enum { WAIT_ONE = 1, WAIT_ALL };
static int open_, page, player, row, waiting;
static int axis_held = -1;  /* a stick or trigger just set: the next waits for it to come back */
/* a pad's button is set as it's let go. Start or Back held a moment turns the row into FINISH or SKIP,
   which happens as it's let go */
enum { HOLD_MS = 500 };
static int held = -1;       /* the button down, not yet set */
static Uint64 held_at;
static int news_on;         /* the newer release at the top chosen, above the tab's rows */
enum { BOX_NONE, BOX_ASK, BOX_GET };
static int box, box_pick, box_f1;   /* the update's box over the menu; its chosen button; opened from F1, back to it */
static int ask;             /* MENU_ASK_*, for main_sdl.c */
static int nav_axis[2];     /* so a push moves once */

int menu_active(void) {
    return open_;
}

#ifdef MVC2_NETPLAY
void menu_open_join(const char* code) {
    open_ = 1, page = PAGE_NETPLAY, player = 0, row = 0, waiting = 0;
    netmenu_open_code(code);
}
#endif

/* a controller's buttons by their usual letters */
static const char* shown(const BINDING* b, char* buf, size_t size) {
    static const char* const buttons[SDL_GAMEPAD_BUTTON_COUNT] = {
        "A", "B", "X", "Y", "BACK", "GUIDE", "START", "L STICK", "R STICK", "LB", "RB",
        "D-UP", "D-DOWN", "D-LEFT", "D-RIGHT",
    };
    static const char* const axes[SDL_GAMEPAD_AXIS_COUNT][2] = {
        { "STICK LEFT", "STICK RIGHT" }, { "STICK UP", "STICK DOWN" },
        { "R STICK LEFT", "R STICK RIGHT" }, { "R STICK UP", "R STICK DOWN" }, { "LT", "LT" }, { "RT", "RT" },
    };
    if (b->type == BIND_KEY) {
        snprintf(buf, size, "%s", SDL_GetScancodeName(b->code));
    } else if (b->type == BIND_BUTTON && b->code < SDL_GAMEPAD_BUTTON_COUNT && buttons[b->code] != NULL) {
        snprintf(buf, size, "PAD %s", buttons[b->code]);
    } else if (b->type == BIND_AXIS && b->code < SDL_GAMEPAD_AXIS_COUNT) {
        snprintf(buf, size, "PAD %s", axes[b->code][b->dir > 0]);
    } else {
        binding_name(b, buf, size);
    }
    return buf;
}

static const char* row_name(int a) {
    switch (a) {
    case ROW_RENDERER: return "RENDERER";
    case ROW_PICTURE: return "PICTURE";
    case ROW_SPRITES: return "SPRITES";
    case ROW_HUD: return "HUD";
    case ROW_FULL: return "FULL SCREEN";
    case ROW_RATE: return "RATE";
    case ROW_VSYNC: return "VSYNC";
    case ROW_VRR: return "VRR";
    case ROW_OUTPUT: return "OUTPUT";
    case ROW_MODE: return "MODE";
    case ROW_VOLUME: return "VOLUME";
    case ROW_UNLOCK: return "UNLOCK ALL*";
    case ROW_MEDIUMS: return "MP AND MK";
    case ROW_LIGHTS: return "LIGHT, LIGHT";
    case ROW_JUMP: return "2 KICKS JUMP";
    case ROW_EASY: return "EASY INPUTS";
    case ROW_LPLK: return "LP+LK MOVES";
    case ROW_NAMES: return "ASSIST NAMES";
    case ROW_REGION: return "REGION*";
    case ROW_TEST: return "TEST MENU";
    case ROW_RESTART: return changes_waiting() ? "RESTART TO TAKE THE CHANGES" : "RESTART THE GAME";
    case ROW_UPDATE: return "REMIND ME";
    case ROW_DONE: return "DONE";
    default: return a >= ROW_CHARS ? ultimate_chars[a - ROW_CHARS].name : "EXIT THE GAME";
    }
}

/* ---- the drawing: each group in a box of its colour, its name in the box's top line; the gap line before a group
   holds the box above's bottom line. The mouse finds the rows by the same lines ---- */

enum { BOX_LEFT = LEFT - 10 };
/* the column of the values: further right on ULTIMATE, whose names are longer (mediums mod) */
#define VALUE (page == PAGE_ULTIMATE ? 18 : 14)

static const char* const page_names[PAGES] = {
    "CONTROLS", "SETTINGS", "ULTIMATE", "DISPLAY",
#ifdef MVC2_NETPLAY
    "NETPLAY",
#endif
};
static const uint32_t page_accents[PAGES] = {
    LOOK_CONTROLS, LOOK_SOUND, LOOK_GAME, LOOK_SCREEN,
#ifdef MVC2_NETPLAY
    LOOK_NETPLAY,
#endif
};
static int tab_left[PAGES], tab_right[PAGES];     /* where each tab was drawn, for the mouse */
static int news_left = -1, news_right;            /* the news of a release, at the right of line 1, when drawn */

static int line_y(int line) {
    return TOP + line * line_h;
}

/* a box's top or bottom line, in the middle of line */
static int line_mid(int line) {
    return TOP + line * line_h + line_h / 2 - 4;
}

static int box_right(void) {
    return dst_w - 10;
}

static uint32_t group_accent(int a) {
    return a < ROW_RENDERER ? LOOK_CONTROLS : a < ROW_RATE ? LOOK_SCREEN : a < ROW_OUTPUT ? LOOK_TIMING
           : a < ROW_UNLOCK ? LOOK_SOUND : a < ROW_UPDATE ? LOOK_GAME : a < ROW_MEDIUMS ? LOOK_UPDATE
           : a <= ROW_CHARS ? LOOK_GAME : LOOK_SCREEN;
}

/* the chosen row's bar, across its box */
static void row_bar(int line, uint32_t accent) {
    int top = line_y(line) - (line_h - 14) / 2, bottom = top + line_h - 1;
    look_fill(dst, dst_w, dst_h, BOX_LEFT + 4, top, box_right() - 4, bottom, accent & 0xFFFFFFu, 96);
    look_fill(dst, dst_w, dst_h, BOX_LEFT + 4, top, BOX_LEFT + 6, bottom, accent & 0xFFFFFFu, 255);
}

/* a value between its arrows, the chosen row's in LOOK_PICK; the column past it */
static int draw_value(int line, const char* v, int chosen) {
    int col = VALUE + 3 + (int)strlen(v);
    draw_text(VALUE, line, "<", LOOK_ARROW);
    draw_text(VALUE + 2, line, v, chosen ? LOOK_PICK : LOOK_VALUE);
    draw_text(col, line, ">", LOOK_ARROW);
    return col + 1;
}

/* a newer release, not in netplay */
static int news_shown(void) {
    return update_newer() != NULL && !netting();
}

/* this build's version, small and dim at the top right; a newer release's under it with UPDATE NOW, in a pill that
   up from a tab's top row (or the mouse) chooses, white when chosen */
static void draw_news(void) {
    char text[40];
    const char* mine = update_this();
    int left, top = line_y(1) - 2, bottom = line_y(1) + 15;
    menu_text(dst, dst_w, dst_h, dst_w - 12 - (int)strlen(mine) * 6, TOP + 4, mine, LOOK_ARROW, 1);
    news_left = -1;
    if (!news_shown()) {
        news_on = 0;
        return;
    }
    snprintf(text, sizeof text, "%s: UPDATE NOW", update_newer());
    left = dst_w - 16 - (int)strlen(text) * CW;
    news_left = left - 6, news_right = dst_w - 10;
    look_fill(dst, dst_w, dst_h, news_left, top, news_right, bottom, (news_on ? LOOK_VALUE : LOOK_PICK) & 0xFFFFFFu, 255);
    menu_text(dst, dst_w, dst_h, left, line_y(1), text, LOOK_TINT, SCALE);
}

int menu_news_chosen(void) {
    return news_on;
}

int menu_news_take(void) {
    news_on = news_shown();
    return news_on;
}

/* ---- the update's box: the note at the start (UPDATE NOW, LATER, DON'T REMIND ME), then the download, or why it
   can't be installed here ---- */

enum { BOX_X0 = 60, BOX_Y0 = 156, BOX_Y1 = 328, MOST_BUTTONS = 3 };
static int buttons, button_left[MOST_BUTTONS], button_right[MOST_BUTTONS], button_y;

static void upper(char* s) {
    for (; *s != 0; s++) {
        *s = *s >= 'a' && *s <= 'z' ? *s - 'a' + 'A' : *s;
    }
}

/* text wrapped at spaces to the box's width from line y on; the line after it */
static int box_text(int y, const char* s, uint32_t color) {
    char one[64];
    int most = (dst_w - 2 * BOX_X0 - 40) / CW, n;
    while (*s != 0) {
        n = (int)strlen(s);
        if (n > most) {
            for (n = most; n > 0 && s[n] != ' '; n--) {
            }
            n = n > 0 ? n : most;
        }
        snprintf(one, sizeof one, "%.*s", n, s);
        menu_text(dst, dst_w, dst_h, BOX_X0 + 20, y, one, color, SCALE);
        s += n;
        s += *s == ' ';
        y += 22;
    }
    return y;
}

static void box_buttons(int n, const char* const* names) {
    int i, x, width = 0;
    for (i = 0; i < n; i++) {
        width += (int)strlen(names[i]) * CW + 12 + (i > 0 ? 16 : 0);
    }
    buttons = n;
    button_y = BOX_Y1 - 40;
    box_pick = box_pick < n ? box_pick : 0;
    for (i = 0, x = (dst_w - width) / 2; i < n; i++) {
        int right = x + (int)strlen(names[i]) * CW + 12;
        if (i == box_pick) {
            look_fill(dst, dst_w, dst_h, x, button_y - 4, right, button_y + 17, LOOK_UPDATE & 0xFFFFFFu, 255);
        } else {
            look_fill(dst, dst_w, dst_h, x, button_y - 4, right, button_y + 17, LOOK_UPDATE & 0xFFFFFFu, 48);
        }
        menu_text(dst, dst_w, dst_h, x + 6, button_y, names[i], i == box_pick ? LOOK_TINT : LOOK_LABEL, SCALE);
        button_left[i] = x, button_right[i] = right;
        x = right + 16;
    }
}

static void draw_box(void) {
    static const char* const ask[] = { "UPDATE NOW", "LATER", "DON'T REMIND ME" };
    static const char* const failed[] = { "OPEN THE PAGE", "CLOSE" };
    static const char* const getting[] = { "STOP" };
    char text[200];
    const char* why;
    const char* v = update_newer() != NULL ? update_newer() : "";
    int pct, st = update_status(&pct, &why), y = BOX_Y0 + 26, x1 = dst_w - BOX_X0;
    look_fill(dst, dst_w, dst_h, BOX_X0, BOX_Y0, x1, BOX_Y1, LOOK_TINT & 0xFFFFFFu, 255);
    look_box(dst, dst_w, dst_h, BOX_X0, BOX_Y0, x1, BOX_Y1, LOOK_UPDATE, "UPDATE");
    if (box == BOX_ASK) {
        snprintf(text, sizeof text, "%s IS OUT. YOU HAVE %s.", v, update_this());
        y = box_text(y, text, LOOK_VALUE) + 8;
        box_text(y, update_can_install() ? "UPDATE NOW DOWNLOADS AND INSTALLS IT, THEN RESTARTS THE GAME."
                                         : "UPDATE NOW OPENS THE DOWNLOAD PAGE.", LOOK_WORD);
        box_buttons(3, ask);
    } else if (!update_can_install()) {
        snprintf(text, sizeof text, "THIS COPY CAN'T UPDATE ITSELF: %s.", update_cannot());
        upper(text);
        y = box_text(y, text, LOOK_VALUE) + 8;
        box_text(y, "GET IT FROM THE RELEASES PAGE.", LOOK_WORD);
        box_buttons(2, failed);
    } else if (st == UPDATE_FAILED) {
        snprintf(text, sizeof text, "%s WASN'T INSTALLED: %s.", v, why);
        upper(text);
        y = box_text(y, text, LOOK_WARN) + 8;
        box_text(y, "NOTHING WAS CHANGED.", LOOK_WORD);
        box_buttons(2, failed);
    } else if (st == UPDATE_READY) {
        snprintf(text, sizeof text, "%s IS INSTALLED. RESTARTING...", v);
        box_text(y, text, LOOK_VALUE);
        buttons = 0;
    } else {
        int bar0 = BOX_X0 + 20, bar1 = x1 - 20, by = y + 26;
        snprintf(text, sizeof text, "DOWNLOADING %s", v);
        box_text(y, text, LOOK_VALUE);
        look_fill(dst, dst_w, dst_h, bar0, by, bar1, by + 18, LOOK_UPDATE & 0xFFFFFFu, 48);
        look_fill(dst, dst_w, dst_h, bar0, by, bar0 + (bar1 - bar0) * pct / 100, by + 18, LOOK_UPDATE & 0xFFFFFFu, 255);
        snprintf(text, sizeof text, "%d OF 100", pct);
        menu_text(dst, dst_w, dst_h, (dst_w - (int)strlen(text) * CW) / 2, by + 30, text, LOOK_LABEL, SCALE);
        box_buttons(1, getting);
    }
}

static void close_menu(void);

static void box_close(void) {
    box = BOX_NONE;
    if (!box_f1) {
        close_menu();
    }
}

/* UPDATE NOW: the download, or the box that says why not */
static void update_now(int from_f1) {
    box = BOX_GET, box_pick = 0, box_f1 = from_f1, news_on = 0;
    if (update_can_install()) {
        update_install();
    }
}

static void box_act(int way, int enter, int back) {
    int st = update_status(NULL, NULL);
    if (way != 0 && buttons > 0) {
        box_pick = (box_pick + way + buttons) % buttons;
    } else if (box == BOX_ASK && (enter || back)) {
        int pick = back ? 1 : box_pick;
        if (pick == 0) {
            update_now(0);
        } else {
            if (pick == 2) {
                update_remind_set(0);
            }
            box_close();
        }
    } else if (st == UPDATE_GETTING && (enter || back)) {
        update_stop();
        box_close();
    } else if (st != UPDATE_READY && (enter || back)) {
        if (enter && box_pick == 0) {
            update_open();
        }
        update_stop();
        box_close();
    }
}

void menu_open_update(int now) {
    open_ = 1, page = PAGE_CONTROLS, player = 0, row = 0, waiting = 0, news_on = 0;
    box = BOX_ASK, box_pick = 0, box_f1 = 0;
    if (now) {
        update_now(0);
    }
}

/* a group's box, from its name's line to the gap after its last row */
static void group_box(int first, int last_line) {
    if (first >= 0 && last_line >= 0 && group(first)[0] != 0) {
        /* the characters' first row may be scrolled out of sight: their box starts on the same line regardless */
        int top = first == ROW_CHARS + ULT_RULES ? row_line(ROW_NAMES) + RULE_LINES + 3 : row_line(first);
        look_box(dst, dst_w, dst_h, BOX_LEFT, line_mid(top - 1), box_right(), line_mid(last_line + 1),
                 group_accent(first), group(first));
    }
}

static void draw_settings(int n) {
    char one[60];
    int a, line, star = 0, first = -1, last = -1;
    for (a = page_first(page); a < page_end(page); a++) {
        if (group(a) != NULL) {
            group_box(first, last);
            first = a, last = -1;
        }
        if (row_hidden(a)) {
            continue;
        }
        if (row_line(a) < 0) {
            continue;
        }
        line = row_line(a);
        last = line > last ? line : last;       /* the two columns: the box ends below the longer */
        star |= row_star(a);
        if (grid_row(a)) {
            int col = grid_col(a), chosen = a == row && !news_on;
            const char* v = row_off(a) ? host_word(a - ROW_CHARS) : setting(a, one, sizeof one);
            if (chosen) {
                int left = col ? LEFT + col * CW - 4 : BOX_LEFT + 4;
                int right = col ? box_right() - 4 : LEFT + GRID_COL * CW - 8;
                int top = line_y(line) - (line_h - 14) / 2;
                look_fill(dst, dst_w, dst_h, left, top, right, top + line_h - 1, group_accent(first) & 0xFFFFFFu, 96);
            }
            draw_text(col + 1, line, row_name(a), row_off(a) ? LOOK_OFF : chosen ? LOOK_VALUE : LOOK_LABEL);
            if (row_off(a)) {
                draw_text(col + GRID_VALUE + 1, line, v, LOOK_OFF);
            } else {
                int at = grid_value(a, v);
                draw_text(at, line, "<", LOOK_ARROW);
                draw_text(at + 1, line, v, chosen ? LOOK_PICK : LOOK_VALUE);
                draw_text(at + 1 + (int)strlen(v), line, ">", LOOK_ARROW);
            }
            continue;
        }
        if (a == row && !news_on) {
            row_bar(line, group(first)[0] != 0 ? group_accent(first) : LOOK_PICK);
        }
        draw_text(1, line, row_name(a), row_off(a) ? LOOK_OFF : a == row && !news_on ? LOOK_VALUE : LOOK_LABEL);
        if (a == ROW_TEST) {
            draw_text(VALUE, line, row_off(a) ? "F2  (ARCADE ONLY)" : "F2", row_off(a) ? LOOK_OFF : LOOK_ARROW);
        } else if (row_off(a)) {     /* the region in the Dreamcast version; the rate and the characters in netplay */
            draw_text(VALUE, line, a == ROW_RATE ? "NETPLAY'S" : a < ROW_CHARS ? "USA  (ARCADE ONLY)"
                                   : host_word(a - ROW_CHARS), LOOK_OFF);
        } else if (row_value(a)) {
            int col = draw_value(line, setting(a, one, sizeof one), a == row && !news_on);
            if (row_new(a)) {
                draw_text(col + 1, line, "(NEW)", LOOK_PICK);
            }
            if (a == ROW_VOLUME) {
                look_meter(dst, dst_w, dst_h, LEFT + (col + 1) * CW, line_y(line) + 1, 20, snd_volume());
                if (snd_volume() == 0) {
                    draw_text(col + 14, line, "OFF", LOOK_WORD);
                }
            }
            if (a == ROW_UPDATE) {
                draw_text(col + 1, line, "WHEN THERE'S A NEW VERSION", LOOK_WORD);
            }
        }
    }
    group_box(first, last);
    if (page == PAGE_ULTIMATE) {
        int heads = row_line(ROW_NAMES) + RULE_LINES + 3;
        draw_text(1, heads, "CAPCOM", LOOK_PICK);
        draw_text(GRID_COL + 1, heads, "MARVEL", LOOK_PICK);
    }
    if (star) {
        draw_text(0, n - 2, "* NEEDS A RESTART", LOOK_WORD);
    }
    if (page == PAGE_ULTIMATE) {
        draw_text(0, n - 2, char_top + CHAR_LINES < all_char_lines() ? "MORE CHARACTERS BELOW" : char_top ? "MORE CHARACTERS ABOVE"
                  : "CHANGES.TXT LISTS WHAT EACH ONE CHANGES", LOOK_WORD);
    }
    look_hint(dst, dst_w, dst_h, LEFT, line_y(n - 1), "UP/DOWN CHOOSE  LEFT/RIGHT CHANGE  TAB/LB/RB PAGE", SCALE);
    look_hint(dst, dst_w, dst_h, LEFT, line_y(n), "ENTER/A SELECT   ESC/B DONE", SCALE);
}

static void draw_controls(int n) {
    char line[200], one[60];
    SDL_Gamepad* pad = input_pad(player);
    int i, a, k;
    snprintf(line, sizeof line, "PLAYER %d", player + 1);
    draw_text(0, 2, "<", LOOK_ARROW);
    draw_text(2, 2, line, LOOK_VALUE);
    draw_text(11, 2, ">", LOOK_ARROW);
    draw_text(13, 2, pad != NULL ? SDL_GetGamepadName(pad) : "NO CONTROLLER", LOOK_WORD);
    look_box(dst, dst_w, dst_h, BOX_LEFT, line_mid(row_line(0) - 1), box_right(), line_mid(row_line(ACTIONS - 1) + 1),
             LOOK_CONTROLS, "KEYS AND BUTTONS");
    for (a = 0; a <= ROW_DEFAULTS; a++) {
        int l = row_line(a);
        if (a == row && !news_on) {
            row_bar(l, a < ACTIONS ? LOOK_CONTROLS : LOOK_PICK);
        }
        if (a >= ACTIONS) {
            draw_text(0, l, a == ROW_SET_ALL ? "SET ALL CONTROLS" : a == ROW_CLEAR ? "CLEAR ALL CONTROLS" : "DEFAULT CONTROLS",
                      a == row && !news_on ? LOOK_PICK : LOOK_LABEL);
            continue;
        }
        draw_text(1, l, labels[a], a == row && !news_on ? LOOK_VALUE : LOOK_LABEL);
        if (waiting && a == row) {
            int holding = held >= 0 && SDL_GetTicks() - held_at >= HOLD_MS;
            draw_text(VALUE, l, holding && held == SDL_GAMEPAD_BUTTON_START  ? "FINISH"
                                : holding && held == SDL_GAMEPAD_BUTTON_BACK ? "SKIP"
                                                                             : "PRESS A KEY OR BUTTON", LOOK_PICK);
            continue;
        }
        k = 0;
        line[0] = 0;
        for (i = 0; i < MAX_BINDINGS && bindings[player][a][i].type != BIND_NONE; i++) {
            k += snprintf(line + k, sizeof line - k, "%s%s", i > 0 ? ", " : "",
                          shown(&bindings[player][a][i], one, sizeof one));
        }
        if (k > 34) {       /* several on one control: without "PAD ", to fit the line */
            char* at;
            while ((at = strstr(line, "PAD ")) != NULL) {
                memmove(at, at + 4, strlen(at + 4) + 1);
            }
            k = (int)strlen(line);
        }
        draw_text(VALUE, l, k > 0 ? line : "-", a == row && !news_on ? LOOK_PICK : LOOK_VALUE);
    }
    if (waiting == WAIT_ONE) {
        look_hint(dst, dst_w, dst_h, LEFT, line_y(n), "CANCEL ESC/HOLD START", SCALE);
        return;
    }
    if (waiting) {
        look_hint(dst, dst_w, dst_h, LEFT, line_y(n - 1), "EACH CONTROL IN TURN, DOWN TO COIN", SCALE);
        look_hint(dst, dst_w, dst_h, LEFT, line_y(n), "SKIP F2/HOLD BACK   FINISH ESC/HOLD START", SCALE);
        return;
    }
    look_hint(dst, dst_w, dst_h, LEFT, line_y(n - 2), "SKIP F2/HOLD BACK   FINISH ESC/HOLD START", SCALE);
    look_hint(dst, dst_w, dst_h, LEFT, line_y(n - 1), "UP/DOWN CHOOSE  LEFT/RIGHT PLAYER  TAB/LB/RB PAGE", SCALE);
    look_hint(dst, dst_w, dst_h, LEFT, line_y(n), "ENTER/A ADD   DEL/X CLEAR   ESC/B DONE", SCALE);
}

void menu_draw(uint32_t* frame, int w, int h) {
    int p, x, n, a;
    dst = frame, dst_w = w, dst_h = h;
    n = row_line(ROW_EXIT) + 5; /* the last line, the help's second, after the footnote: the same on every tab */
    a = row_line(ROW_NAMES) + RULE_LINES + 3 + (all_char_lines() < CHAR_LINES ? all_char_lines() : CHAR_LINES);
    if (n < a + 4) {
        n = a + 4;
    }
    /* the chosen character's line in sight, when the choice moves */
    if (row == seen_row) {
    } else if (row >= ROW_CHARS + ULT_RULES) {
        a = char_at(row);
        char_top = a < char_top ? a : a >= char_top + CHAR_LINES ? a - CHAR_LINES + 1 : char_top;
    } else if (page == PAGE_ULTIMATE && row < ROW_CHARS) {
        char_top = 0;
    }
    seen_row = row;
    line_h = (h - TOP - 7 * SCALE) / n < CH ? (h - TOP - 7 * SCALE) / n : CH;
    look_back(frame, w, h);     /* so the menu reads over anything */
    if (box != BOX_NONE) {
        draw_box();
        return;
    }
    for (p = 0, x = LEFT; p < PAGES; p++) {
        tab_left[p] = x - 6;
        tab_right[p] = look_tab(frame, w, h, x, TOP, page_names[p], page_accents[p], p == page);
        x = tab_right[p] + 18;
    }
    draw_news();
#ifdef MVC2_NETPLAY
    if (page == PAGE_NETPLAY) {
        netmenu_draw(frame, w, h, line_h, n);
        return;
    }
#endif
    if (page_rows(page)) {
        draw_settings(n);
    } else {
        draw_controls(n);
    }
}

static void close_menu(void) {
    open_ = 0;
    input_save(0);
    input_save(1);
}

/* a control set, or skipped: with SET ALL on to the next one down, till the last */
static void wait_next(void) {
    if (waiting == WAIT_ALL && row + 1 < ACTIONS) {
        row++;
    } else {
        waiting = 0;
    }
}

static void take(const BINDING* b) {
    input_set(player, row, b);
    input_save(player);
    wait_next();
}

/* Start or Back held long enough: finished, or this one skipped */
/* a button let go: set, or (Start or Back held a moment) finished or skipped */
static void button_up(int button) {
    BINDING b = { BIND_BUTTON, 0, 0 };
    int long_ = SDL_GetTicks() - held_at >= HOLD_MS;
    if (button != held) {
        return;
    }
    held = -1;
    if (long_ && button == SDL_GAMEPAD_BUTTON_START) {
        waiting = 0;
    } else if (long_ && button == SDL_GAMEPAD_BUTTON_BACK) {
        wait_next();
    } else {
        b.code = button;
        take(&b);
    }
}

/* the next tab (way 1) or the one before (-1), at its first row */
static void turn_page(int way) {
    page = (page + way + PAGES) % PAGES;
    news_on = 0;
    row = page_rows(page) ? page_first(page) : 0;
#ifdef MVC2_NETPLAY
    if (page == PAGE_NETPLAY) {
        netmenu_open();
    }
#endif
}

/* Tab or the right shoulder button, or Shift+Tab or the left one back */
static int page_way(const SDL_Event* e) {
    if (e->type == SDL_EVENT_KEY_DOWN && key_scancode(e) == SDL_SCANCODE_TAB && !e->key.repeat) {
        return key_shift(e) ? -1 : 1;
    }
    if (e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN) {
        return e->gbutton.button == SDL_GAMEPAD_BUTTON_LEFT_SHOULDER    ? -1
               : e->gbutton.button == SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER ? 1
                                                                        : 0;
    }
    return 0;
}

#ifdef MVC2_NETPLAY
/* Escape, F1 or B: the menu closes */
static int closing(const SDL_Event* e) {
    if (e->type == SDL_EVENT_KEY_DOWN) {
        return (key_scancode(e) == SDL_SCANCODE_ESCAPE || key_scancode(e) == SDL_SCANCODE_F1) && !e->key.repeat;
    }
    return e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN && e->gbutton.button == SDL_GAMEPAD_BUTTON_EAST;
}
#endif

/* up or down a row on this page, round, past the rows that are hidden or off */
static void move(int way) {
    int order[ROWS], count = 0, a, side, at = 0, was = row, from;
    for (a = page_first(page); a < page_end(page); a++) {
        if (a < ROW_CHARS + ULT_RULES) {
            order[count++] = a;
        }
    }
    for (side = 0; page == PAGE_ULTIMATE && side < 2; side++) {
        for (a = ROW_CHARS + ULT_RULES; a < ROWS; a++) {
            if (marvel(a) == side) {
                order[count++] = a;
            }
        }
    }
    while (at < count - 1 && order[at] != row) {
        at++;
    }
    from = at;
    do {
        at = (at + way + count) % count;
        row = order[at];
    } while (row_hidden(row) || row_off(row));
    if (way < 0 && at > from && menu_news_take()) {
        row = was;      /* up from the top row: the news */
    }
}

/* from the news down: the tab's top row */
static void news_down(void) {
    news_on = 0;
#ifdef MVC2_NETPLAY
    if (page == PAGE_NETPLAY) {
        netmenu_top();
        return;
    }
#endif
    for (row = page_first(page); row_hidden(row) || row_off(row); row++) {
    }
}

int menu_take_ask(void) {
    int a = ask;
    ask = MENU_ASK_NONE;
    return a;
}

static void act(int up, int down, int left, int right, int enter, int reset, int back) {
    int a;
    if (box != BOX_NONE) {
        box_act(left || up ? -1 : right || down ? 1 : 0, enter, back);
        return;
    }
    if (news_on) {
        if (down) {
            news_down();
        } else if (enter) {
            update_now(1);
        } else if (back) {
            close_menu();
        }
        return;
    }
    if (up || down) {
        move(up ? -1 : 1);
    } else if (back) {
        close_menu();
    } else if (page == PAGE_CONTROLS) {
        if (left || right) {
            player ^= 1;
        } else if (enter && (row == ROW_CLEAR || row == ROW_DEFAULTS)) {
            for (a = 0; a < ACTIONS; a++) {
                if (row == ROW_CLEAR) {
                    input_clear(player, a);
                } else {
                    input_defaults(player, a);
                }
            }
            input_save(player);
            if (row == ROW_CLEAR) {
                row = 0;        /* ready to set them again */
            }
        } else if (enter) {
            waiting = WAIT_ONE, held = -1, axis_held = -1;
            if (row == ROW_SET_ALL) {
                waiting = WAIT_ALL, row = 0;
            }
        } else if (reset && row < ACTIONS) {
            input_clear(player, row);
            input_save(player);
        }
    } else if ((left || right || enter) && row == ROW_UNLOCK) {
        config_set("unlock", unlock_saved() ? "off" : "all");
    } else if ((left || right || enter) && row >= ROW_MEDIUMS && row <= ROW_NAMES) {     /* mediums mod */
        input_mod_turn(row - ROW_MEDIUMS, left ? -1 : 1);
    } else if ((left || right || enter) && row >= ROW_CHARS && !row_off(row)) {
        ultimate_turn(row - ROW_CHARS, left ? -1 : 1);
    } else if (enter && row == ROW_TEST) {
        close_menu();
        ask = MENU_ASK_TEST;
    } else if (enter && row == ROW_RESTART) {
        close_menu();
        ask = MENU_ASK_RESTART;
    } else if ((left || right) && row == ROW_PICTURE) {
        change_picture(right ? 1 : -1);
    } else if ((left || right || enter) && row == ROW_SPRITES) {
        change_sprites(left ? -1 : 1);
    } else if ((left || right || enter) && row == ROW_HUD) {
        change_hud(left ? -1 : 1);
    } else if ((left || right || enter) && row == ROW_FULL) {
        fullscreen_set((fullscreen_kind() + (left ? 2 : 1)) % 3);     /* off, desktop, exclusive */
    } else if ((left || right || enter) && row == ROW_RATE && !row_off(row)) {
        turn_word("rate", rates, 3, left ? -1 : 1);
        pacing_changed();
    } else if ((left || right || enter) && (row == ROW_VSYNC || row == ROW_VRR)) {
        turn_word(row == ROW_VSYNC ? "vsync" : "vrr", three, 3, left ? -1 : 1);
        pacing_changed();
    } else if ((left || right || enter) && row == ROW_OUTPUT) {
        change_output(left ? -1 : 1);
    } else if ((left || right || enter) && row == ROW_MODE) {
        change_mode();
    } else if ((left || right || reset) && row == ROW_VOLUME) {
        if (reset) {
            snd_save_volume(100);
        } else {
            change_volume(left ? -1 : 1);
        }
    } else if ((left || right || enter) && row == ROW_REGION && !row_off(row)) {
        change_region(left ? -1 : 1);
    } else if ((left || right || enter) && row == ROW_RENDERER) {
        change_renderer(left ? -1 : 1);
    } else if (enter && row == ROW_PICTURE) {
        change_picture(1);
    } else if ((left || right || enter) && row == ROW_UPDATE) {
        update_remind_set(!update_remind());
    } else if (enter && row == ROW_DONE) {
        close_menu();
    } else if (enter && row == ROW_EXIT) {
        SDL_Event quit = { SDL_EVENT_QUIT };
        close_menu();
        SDL_PushEvent(&quit);
    }
}

/* ---- the mouse: the row under it chosen; a click on a tab opens it, on a row's "<" turns it back, elsewhere on the
   row turns it on or does it; the right button turns it back (on CONTROLS, clears it); the wheel turns
   the chosen row. A click while a key is awaited stops the wait ---- */

/* the row on line, on this page, that can be chosen: -1 none */
static int row_at(int line, int x) {
    int a;
    if (page == PAGE_CONTROLS) {
        for (a = 0; a <= ROW_DEFAULTS; a++) {
            if (row_line(a) == line) {
                return a;
            }
        }
        return -1;
    }
    for (a = page_first(page); a < page_end(page); a++) {
        if (!row_hidden(a) && row_line(a) == line && (!grid_row(a) || (x >= LEFT + GRID_COL * CW) == (grid_col(a) != 0))) {
            return row_off(a) ? -1 : a;
        }
    }
    return -1;
}

/* a row with a value between arrows; the column past its ">" */
static int value_end(int a) {
    char one[60];
    if (page == PAGE_CONTROLS || !row_value(a)) {
        return -1;
    }
    if (grid_row(a)) {
        const char* v = setting(a, one, sizeof one);
        return grid_value(a, v) + 2 + (int)strlen(v);
    }
    return VALUE + 3 + (int)strlen(setting(a, one, sizeof one)) + 1;
}

/* the wheel on ULTIMATE: the characters' list by a line. A chosen character stays in sight, in its column */
static void scroll_chars(int way) {
    int last = all_char_lines() - CHAR_LINES, a, at;
    char_top += way;
    char_top = char_top > last ? last : char_top;
    char_top = char_top < 0 ? 0 : char_top;
    if (row < ROW_CHARS + ULT_RULES) {
        return;
    }
    at = char_at(row);
    at = at < char_top ? char_top : at >= char_top + CHAR_LINES ? char_top + CHAR_LINES - 1 : at;
    for (a = ROW_CHARS + ULT_RULES; a < ROWS; a++) {
        if (marvel(a) == marvel(row) && char_at(a) == at) {
            row = a;
            return;
        }
    }
}

static int moved_x = -1, moved_y = -1;     /* where the mouse last moved to */

static void mouse(SDL_Event* e) {
    int x, y, line, a, p, col, end, click;
    menu_mouse_event(e);
    if (e->type == SDL_EVENT_MOUSE_WHEEL) {
        if (page == PAGE_ULTIMATE) {    /* scrolls the characters' list */
            if (e->wheel.y != 0 && box == BOX_NONE) {
                scroll_chars(e->wheel.y > 0 ? -1 : 1);
            }
            return;
        }
        if (page_rows(page) && e->wheel.y != 0 && row_at(row_line(row), LEFT + grid_col(row) * CW) == row &&
            box == BOX_NONE && !news_on) {
            act(0, 0, e->wheel.y < 0, e->wheel.y > 0, 0, 0, 0);
        }
        return;
    }
    click = e->type == SDL_EVENT_MOUSE_BUTTON_DOWN ? e->button.button : 0;
    x = click ? (int)e->button.x : (int)e->motion.x;
    y = click ? (int)e->button.y : (int)e->motion.y;
    if (!click && x == moved_x && y == moved_y) {
        return;     /* SDL's moves that don't move: the row chosen by keys stays */
    }
    if (!click) {
        moved_x = x, moved_y = y;
    }
    line = y >= TOP - 2 ? (y - TOP + 2) / line_h : -1;
    if (waiting) {
        waiting = click ? 0 : waiting;
        return;
    }
    if (box != BOX_NONE) {      /* its buttons: the one under the mouse chosen, a click presses it */
        for (p = 0; p < buttons; p++) {
            if (x >= button_left[p] && x <= button_right[p] && y >= button_y - 6 && y <= button_y + 19) {
                box_pick = p;
                if (click == SDL_BUTTON_LEFT) {
                    box_act(0, 1, 0);
                }
            }
        }
        return;
    }
    if (news_left >= 0 && x >= news_left && x <= news_right && line == 1) {
        news_on = 1;
        if (click == SDL_BUTTON_LEFT) {
            update_now(1);
        }
        return;
    }
    for (p = 0; p < PAGES; p++) {
        if (click == SDL_BUTTON_LEFT && line == 0 && x >= tab_left[p] && x <= tab_right[p]) {
            turn_page(p - page);
            return;
        }
    }
#ifdef MVC2_NETPLAY
    if (page == PAGE_NETPLAY) {
        if (line > 1) {
            news_on = 0;
        }
        netmenu_mouse(click, line, x < LEFT ? -1 : (x - LEFT) / CW);
        return;
    }
#endif
    if (page == PAGE_CONTROLS && line == 2) {
        if (click != 0) {
            act(0, 0, 0, 1, 0, 0, 0);     /* the other player */
        }
        return;
    }
    if ((a = row_at(line, x)) < 0 || x < BOX_LEFT || x > box_right()) {
        return;
    }
    row = a, news_on = 0;
    col = x < LEFT ? -1 : (x - LEFT) / CW;
    end = value_end(a);
    if (click == SDL_BUTTON_RIGHT) {
        act(0, 0, page != PAGE_CONTROLS, 0, 0, page == PAGE_CONTROLS && a < ACTIONS, 0);
    } else if (click == SDL_BUTTON_LEFT) {
        char one[60];
        int value = grid_row(a) ? grid_value(a, setting(a, one, sizeof one)) : VALUE;
        if (end > 0 && col >= value && col <= value + 1) {
            act(0, 0, 1, 0, 0, 0, 0);
        } else if (end > 0) {
            act(0, 0, 0, 1, 0, 0, 0);
        } else {
            act(0, 0, 0, 0, 1, 0, 0);
        }
    }
}

static int mouse_event(const SDL_Event* e) {
    return e->type == SDL_EVENT_MOUSE_MOTION || e->type == SDL_EVENT_MOUSE_BUTTON_DOWN || e->type == SDL_EVENT_MOUSE_WHEEL;
}

/* 1 when it took the event */
int menu_event(const SDL_Event* e) {
    if (!open_) {
        int pl;
        if (e->type == SDL_EVENT_KEY_DOWN && key_scancode(e) == SDL_SCANCODE_F1 && !e->key.repeat) {
            open_ = 1, page = PAGE_CONTROLS, player = 0, row = 0, waiting = 0, news_on = 0;
            return 1;
        }
        if (e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN && (pl = input_pad_player(e->gbutton.which)) >= 0 &&
            input_menu_combo(pl)) {
            open_ = 1, page = PAGE_CONTROLS, player = pl, row = 0, waiting = 0, news_on = 0;
            return 1;
        }
        return 0;
    }
    if (mouse_event(e)) {
        SDL_Event m = *e;
        mouse(&m);
        return 1;
    }
#ifdef MVC2_NETPLAY
    /* the tab takes all but the page keys and the close, and those too while a code is put together on a pad */
    if (page == PAGE_NETPLAY && box == BOX_NONE && !news_on &&
        (netmenu_editing() || (page_way(e) == 0 && !closing(e)))) {
        return netmenu_event(e);
    }
#endif
    if (waiting) {
        BINDING b = { BIND_NONE, 0, 0 };
        if (e->type == SDL_EVENT_KEY_DOWN && !e->key.repeat) {
            SDL_Scancode k = key_scancode(e);
            if (k == SDL_SCANCODE_ESCAPE || k == SDL_SCANCODE_F1) {
                waiting = 0;    /* finished: what's set stays */
                return 1;
            }
            if (k == SDL_SCANCODE_F2) {
                wait_next();    /* skipped: this one as it was */
                return 1;
            }
            b.type = BIND_KEY, b.code = k;
        } else if (e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN) {
            if (held >= 0) {
                button_up(held);    /* two at once: the first as if let go */
            }
            if (waiting) {
                held = e->gbutton.button, held_at = SDL_GetTicks();
            }
            return 1;
        } else if (e->type == SDL_EVENT_GAMEPAD_BUTTON_UP) {
            button_up(e->gbutton.button);
            return 1;
        } else if (e->type == SDL_EVENT_GAMEPAD_AXIS_MOTION && e->gaxis.axis == axis_held) {
            if (e->gaxis.value < 8000 && e->gaxis.value > -8000) {
                axis_held = -1;
            }
        } else if (e->type == SDL_EVENT_GAMEPAD_AXIS_MOTION && (e->gaxis.value > 24000 || e->gaxis.value < -24000)) {
            b.type = BIND_AXIS, b.code = e->gaxis.axis, b.dir = e->gaxis.value < 0 ? -1 : 1;
            axis_held = e->gaxis.axis;
            if (e->gaxis.axis == SDL_GAMEPAD_AXIS_LEFTX || e->gaxis.axis == SDL_GAMEPAD_AXIS_LEFTY) {
                nav_axis[e->gaxis.axis == SDL_GAMEPAD_AXIS_LEFTY] = b.dir;
            }
        }
        if (b.type != BIND_NONE) {
            take(&b);
        }
        return e->type != SDL_EVENT_QUIT;
    }
    if (page_way(e) != 0 && box == BOX_NONE) {
        turn_page(page_way(e));
    } else if (page_way(e) != 0) {
    } else if (e->type == SDL_EVENT_KEY_DOWN) {
        SDL_Scancode k = key_scancode(e);
        act(k == SDL_SCANCODE_UP, k == SDL_SCANCODE_DOWN, k == SDL_SCANCODE_LEFT, k == SDL_SCANCODE_RIGHT,
            (k == SDL_SCANCODE_RETURN || k == SDL_SCANCODE_KP_ENTER) && !e->key.repeat,
            k == SDL_SCANCODE_DELETE || k == SDL_SCANCODE_BACKSPACE,
            (k == SDL_SCANCODE_ESCAPE || k == SDL_SCANCODE_F1) && !e->key.repeat);
    } else if (e->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN) {
        int b = e->gbutton.button;
        act(b == SDL_GAMEPAD_BUTTON_DPAD_UP, b == SDL_GAMEPAD_BUTTON_DPAD_DOWN,
            b == SDL_GAMEPAD_BUTTON_DPAD_LEFT, b == SDL_GAMEPAD_BUTTON_DPAD_RIGHT, b == SDL_GAMEPAD_BUTTON_SOUTH,
            b == SDL_GAMEPAD_BUTTON_WEST, b == SDL_GAMEPAD_BUTTON_EAST);
    } else if (e->type == SDL_EVENT_GAMEPAD_AXIS_MOTION &&
               (e->gaxis.axis == SDL_GAMEPAD_AXIS_LEFTX || e->gaxis.axis == SDL_GAMEPAD_AXIS_LEFTY)) {
        int way = e->gaxis.value > 24000 ? 1 : e->gaxis.value < -24000 ? -1 : 0;
        int* last = &nav_axis[e->gaxis.axis == SDL_GAMEPAD_AXIS_LEFTY];
        if (way != *last && way != 0) {
            int y = e->gaxis.axis == SDL_GAMEPAD_AXIS_LEFTY;
            act(y && way < 0, y && way > 0, !y && way < 0, !y && way > 0, 0, 0, 0);
        }
        *last = way;
    }
    return e->type != SDL_EVENT_QUIT;
}
