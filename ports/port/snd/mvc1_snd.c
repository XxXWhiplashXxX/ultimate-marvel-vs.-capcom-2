/*
 * mvc1_snd.c  Sounds of the first Marvel vs. Capcom's, for the moves of its that the mod brings back and whose sounds
 * this game doesn't have (Eternal Slumber's piano). They are made at start-up by that game's own sound program, run on
 * an emulated Z80 and QSound (ext/qsound), out of the player's own mvsc.zip, put beside mvsc2.zip or in the folder
 * above. Without it the move is silent there. Nothing here changes how the game plays.
 */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "naomi_host.h"
#include "snd.h"

#ifdef MVC1_SND

#include "../ext/qsound/qsound_ctr.h"
#include "../ext/qsound/z80.h"

#define QS_RATE 24038
#define Z80_HZ 8000000
#define IRQ_CYCLES 32000            /* 250 Hz */
#define ROM_SIZE 0x50000            /* the program: 32 KB, and its banks from 0x10000 */
#define WAVE_SIZE 0x400000          /* each of the two sample ROMs */
#define GAIN 384                    /* of 256 */
#define HUSH 0x130                  /* that game's request to fade out its gems' sounds */
#define HUSH_TIME (SND_RATE / 10)
#define REQUEST 0x4d560000u         /* apart from the game's own, for snd_heard_new */

typedef struct {
    int code;
    int seconds;                    /* at most */
    int from;                       /* the game whose sound program makes it (EXTRA_) */
    int peak;                       /* 0, or the loudest sample it is brought up to */
    int16_t* pcm;                   /* stereo, at SND_RATE */
    int length;                     /* in samples */
    int at;                         /* where it is; length when it isn't playing */
    int left;                       /* 0, or the samples until it has faded out */
} SOUND;
static SOUND sounds[] = {
    { 0x197, 6, EXTRA_MVC1 },       /* the piano */
    { 0x32d, 4, EXTRA_MVC1 },       /* the voice after it */
    { 0x16e, 3, EXTRA_MSHVSF },     /* Blackheart's Inferno, of Marvel Super Heroes vs. Street Fighter: lightning */
    { 0x170, 3, EXTRA_MSHVSF },     /* and fire */
    { 0x15d, 3, EXTRA_MSHVSF },     /* Yoga Inferno's, for Mephisto's fire */
    { 0x395, 3, EXTRA_SFA3 },       /* Chun-Li's "Spinning Bird Kick", of Street Fighter Alpha 3 */
    { 0x4f4, 3, EXTRA_SFA3, 12000 }, /* Dhalsim's "Yoga Stream", as loud as his voice in this game */
    { 0x4ef, 3, EXTRA_SFA3, 11000 }, /* and his shout for Yoga Shock */
    { 0x183, 3, EXTRA_MSH, 8000 },  /* Thanos's, of Marvel Super Heroes: the rock pillar, the wave of rock, a flame */
    { 0x181, 3, EXTRA_MSH, 8000 },
    { 0x184, 3, EXTRA_MSH, 8000 },
    { 0x18b, 4, EXTRA_MSH, 5000 },  /* the Time Gem's ring and the Mind Gem, which HUSH stops */
    { 0x18d, 4, EXTRA_MSH, 5000 },
    { 0x073, 4, EXTRA_MSH, 11000 }, /* and his calls as the two start */
    { 0x075, 4, EXTRA_MSH, 11000 },
    { 0x16d, 3, EXTRA_COTA, 4500 }, /* Iceman's Ice Beam, of X-Men: Children of the Atom */
    { 0x1ca, 3, EXTRA_COTA, 11000 }, /* and Spiral's "Switch!" */
    { 0x171, 3, EXTRA_COTA, 7000 },  /* and the warp of it */
    { 0x17d, 2, EXTRA_COTA, 8000 },  /* Sentinel's missiles: launch, */
    { 0x17e, 2, EXTRA_COTA, 8000 },  /* blow-up, */
    { 0x18a, 3, EXTRA_COTA, 9000 },  /* crouching HP's big missile */
    { 0x178, 2, EXTRA_COTA, 6000 },  /* his steam, */
    { 0x17b, 2, EXTRA_COTA, 9000 },  /* Build 16: his grab, s.MK's launch, the HP grab's aim and air down + HK (asked for since Build 14 but never made), */
    { 0x17c, 2, EXTRA_COTA, 8000 },  /* the servo of his getting up and crouching, */
    { 0x179, 2, EXTRA_COTA, 8000 },  /* the jets of air down + MP's dive, */
    { 0x18e, 3, EXTRA_COTA, 8000 },  /* air down + HP's drop */
    { 0x1e4, 4, EXTRA_COTA, 11000 }, /* and his win voice */
    { 0x291, 3, EXTRA_VSAV, 11000 }, /* Felicia's, of Vampire Savior: the hiss of Hissing Charge */
    { 0x112, 3, EXTRA_VSAV, 9000 },  /* and Toy Touch's */
};
#define SOUNDS ((int)(sizeof sounds / sizeof sounds[0]))
static int loaded;

typedef struct {
    z80 cpu;
    void* qs;
    const uint8_t* rom;
    uint8_t shared[0x1000], ram[0x1000];
    int bank;
    uint64_t due;                   /* cycles owed, times QS_RATE */
    unsigned long irq;
} BOARD;

static uint8_t board_read(void* user, uint16_t a) {
    BOARD* b = user;
    if (a < 0x8000) {
        return b->rom[a];
    }
    if (a < 0xc000) {
        return b->rom[0x10000 + b->bank * 0x4000 + (a - 0x8000)];
    }
    if (a < 0xd000) {
        return b->shared[a - 0xc000];
    }
    if (a == 0xd007) {
        return qsc_read(b->qs);
    }
    return a >= 0xf000 ? b->ram[a - 0xf000] : 0xff;
}

static void board_write(void* user, uint16_t a, uint8_t v) {
    BOARD* b = user;
    if (a >= 0xc000 && a < 0xd000) {
        b->shared[a - 0xc000] = v;
    } else if (a >= 0xd000 && a <= 0xd002) {
        qsc_write(b->qs, (uint8_t)(a - 0xd000), v);
    } else if (a == 0xd003) {
        b->bank = v & 0x0f;
    } else if (a >= 0xf000) {
        b->ram[a - 0xf000] = v;
    }
}

static uint8_t port_in(z80* cpu, uint8_t port) {
    (void)cpu, (void)port;
    return 0xff;
}

static void port_out(z80* cpu, uint8_t port, uint8_t v) {
    (void)cpu, (void)port, (void)v;
}

/* n samples; out may be NULL */
static void board_run(BOARD* b, int n, int16_t* out) {
    int16_t s[2];
    while (n-- > 0) {
        b->due += Z80_HZ;
        while ((uint64_t)b->cpu.cyc * QS_RATE < b->due) {
            if (b->cpu.cyc >= b->irq) {
                z80_gen_int(&b->cpu, 0xff);
                b->irq += IRQ_CYCLES;
            }
            z80_step(&b->cpu);
        }
        qsc_render(b->qs, 1, s);
        if (out != NULL) {
            *out++ = s[0];
            *out++ = s[1];
        }
    }
}

/* the board from its power on: its program says it is up and waits for the 68000's answer */
static BOARD* board_new(const uint8_t* rom, const uint8_t* wave) {
    BOARD* b = calloc(1, sizeof *b);
    if (b == NULL) {
        return NULL;
    }
    if ((b->qs = qsc_create()) == NULL) {
        free(b);
        return NULL;
    }
    qsc_set_rom(b->qs, wave, WAVE_SIZE * 2);
    qsc_reset(b->qs);
    b->rom = rom;
    b->irq = IRQ_CYCLES;
    memset(b->shared, 0xff, sizeof b->shared);
    b->shared[0xffd] = 0x88;
    b->shared[0xffe] = 0;
    z80_init(&b->cpu);
    b->cpu.read_byte = board_read;
    b->cpu.write_byte = board_write;
    b->cpu.port_in = port_in;
    b->cpu.port_out = port_out;
    b->cpu.userdata = b;
    board_run(b, QS_RATE / 10, NULL);
    b->shared[0xfff] = 0xff;
    board_run(b, QS_RATE / 2, NULL);
    return b;
}

static void make(SOUND* s, const uint8_t* rom, const uint8_t* wave) {
    int n = s->seconds * QS_RATE, first = 0, last = n, i;
    BOARD* b = board_new(rom, wave);
    int16_t* raw = malloc((size_t)n * 4);
    if (b != NULL && raw != NULL) {
        /* the 68000's command: twelve bytes, of which only the number is set, and then the flag */
        memset(b->shared, 0, 5);
        memset(b->shared + 6, 0, 7);
        b->shared[0] = (uint8_t)(s->code >> 8);
        b->shared[1] = (uint8_t)s->code;
        b->shared[0xf] = 0;
        board_run(b, n, raw);
        while (first < last && abs(raw[first * 2]) <= 64 && abs(raw[first * 2 + 1]) <= 64) {
            first++;
        }
        while (last > first && abs(raw[last * 2 - 2]) <= 64 && abs(raw[last * 2 - 1]) <= 64) {
            last--;
        }
        n = (int)((int64_t)(last - first) * SND_RATE / QS_RATE) - 2;
        if (n > 0 && (s->pcm = malloc((size_t)n * 4)) != NULL) {
            for (i = 0; i < n * 2; i++) {
                int64_t p = (int64_t)(i >> 1) * QS_RATE;
                const int16_t* r = &raw[(first + (int)(p / SND_RATE)) * 2 + (i & 1)];
                int part = (int)(p % SND_RATE);
                s->pcm[i] = (int16_t)(((int64_t)r[0] * (SND_RATE - part) + (int64_t)r[2] * part) / SND_RATE);
            }
            if (s->peak) {
                int most = 1;
                for (i = 0; i < n * 2; i++) {
                    most = abs(s->pcm[i]) > most ? abs(s->pcm[i]) : most;
                }
                for (i = 0; i < n * 2; i++) {
                    s->pcm[i] = (int16_t)((int64_t)s->pcm[i] * s->peak / most);
                }
            }
            s->length = s->at = n;
        }
    }
    free(raw);
    if (b != NULL) {
        qsc_destroy(b->qs);
        free(b);
    }
}

/* the sounds of one game's: its program's two ROMs, and its samples' two, each of the size */
static void load_from(int from, const char* game, const char* const* name, uint32_t size) {
    NAOMI_ZIP* z = extra_rom_open(from);
    uint8_t *rom, *wave, *part;
    clock_t t = clock();
    int i, made = 0, want = 0;
    if (z == NULL) {
        return;
    }
    rom = malloc(ROM_SIZE);
    wave = malloc(WAVE_SIZE * 2);
    part = malloc(0x20000);
    if (rom != NULL && wave != NULL && part != NULL && naomi_zip_read(z, name[0], part, 0x20000, NULL)) {
        memset(rom, 0xff, ROM_SIZE);
        memcpy(rom, part, 0x8000);
        memcpy(rom + 0x10000, part + 0x8000, 0x18000);
        memset(wave, 0, WAVE_SIZE * 2);
        if (naomi_zip_read(z, name[1], rom + 0x28000, 0x20000, NULL) &&
            naomi_zip_read(z, name[2], wave, size, NULL) &&
            naomi_zip_read(z, name[3], wave + size, size, NULL)) {
            for (i = 0; i < WAVE_SIZE * 2; i += 2) {    /* 16-bit ROMs, high byte first */
                uint8_t v = wave[i];
                wave[i] = wave[i + 1];
                wave[i + 1] = v;
            }
            for (i = 0; i < SOUNDS; i++) {
                if (sounds[i].from == from) {
                    make(&sounds[i], rom, wave);
                    made += sounds[i].length > 0;
                }
            }
        }
    }
    free(part);
    free(wave);
    free(rom);
    naomi_zip_close(z);
    for (i = 0; i < SOUNDS; i++) {
        want += sounds[i].from == from;
    }
    host_log("%s: %d of %d sounds, in %.2f s", game, made, want, (double)(clock() - t) / CLOCKS_PER_SEC);
}

static void load(void) {
    static const char* const mvc[4] = { "mvc.01", "mvc.02", "mvc.11m", "mvc.12m" };
    static const char* const sfa3[4] = { "sz3.01", "sz3.02", "sz3.11m", "sz3.12m" };
    static const char* const mshvsf[4] = { "mvs.01", "mvs.02", "mvs.11m", "mvs.12m" };
    static const char* const msh[4] = { "msh.01", "msh.02", "msh.11m", "msh.12m" };
    static const char* const cota[4] = { "xmn.01a", "xmn.02a", "xmn.11m", "xmn.12m" };
    static const char* const vsav[4] = { "vm3.01", "vm3.02", "vm3.11m", "vm3.12m" };
    load_from(EXTRA_MVC1, "mvsc.zip", mvc, WAVE_SIZE);
    load_from(EXTRA_SFA3, "sfa3.zip", sfa3, WAVE_SIZE);
    load_from(EXTRA_MSHVSF, "mshvsf.zip", mshvsf, WAVE_SIZE);
    load_from(EXTRA_MSH, "msh.zip", msh, 0x200000);
    load_from(EXTRA_COTA, "xmcota.zip", cota, 0x200000);
    load_from(EXTRA_VSAV, "vsav.zip", vsav, WAVE_SIZE);
}

/* from the game */
void mvc1_snd_req(int no) {
    int i;
    if (!snd_enabled() || !snd_heard_new(REQUEST | (uint32_t)no)) {
        return;
    }
    if (getenv("MVC2_SNDLOG") != NULL) {    /* the requests, in the log, as snd_nl.c's */
        for (i = 0; i < SOUNDS && sounds[i].code != no; i++) {
        }
        host_log("sound: extra 0x%x%s", no, i == SOUNDS ? " (none made)" : sounds[i].length ? "" : " (empty)");
    }
    for (i = 0; i < SOUNDS; i++) {
        if (sounds[i].code == no) {
            sounds[i].at = sounds[i].left = 0;
        } else if (no == HUSH && (sounds[i].code == 0x18b || sounds[i].code == 0x18d) && sounds[i].left == 0) {
            sounds[i].left = HUSH_TIME;
        }
    }
}

/* into the next frame's sound, on the game's thread (snd_prepare) */
void mvc1_snd_mix(int16_t* buf, int n) {
    int i, k;
    if (!loaded) {
        loaded = 1;
        load();
    }
    for (i = 0; i < SOUNDS; i++) {
        SOUND* s = &sounds[i];
        for (k = 0; k < n && s->at < s->length; k++, s->at++) {
            int c, gain = GAIN;
            if (s->left > 0) {
                if (--s->left == 0) {
                    s->at = s->length;
                    break;
                }
                gain = GAIN * s->left / HUSH_TIME;
            }
            for (c = 0; c < 2; c++) {
                int32_t v = buf[k * 2 + c] + s->pcm[s->at * 2 + c] * gain / 256;
                buf[k * 2 + c] = (int16_t)(v > 32767 ? 32767 : v < -32768 ? -32768 : v);
            }
        }
    }
}

/* at a restart, before the statics are put back */
void mvc1_snd_free(void) {
    int i;
    for (i = 0; i < SOUNDS; i++) {
        free(sounds[i].pcm);
        sounds[i].pcm = NULL;
        sounds[i].length = sounds[i].at = 0;
    }
    loaded = 0;
}

#else

void mvc1_snd_req(int no) {
    (void)no;
}

void mvc1_snd_mix(int16_t* buf, int n) {
    (void)buf, (void)n;
}

void mvc1_snd_free(void) {
}

#endif
