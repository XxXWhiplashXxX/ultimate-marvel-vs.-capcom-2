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
#define REQUEST 0x4d560000u         /* apart from the game's own, for snd_heard_new */

typedef struct {
    int code;
    int seconds;                    /* at most */
    int16_t* pcm;                   /* stereo, at SND_RATE */
    int length;                     /* in samples */
    int at;                         /* where it is; length when it isn't playing */
} SOUND;
static SOUND sounds[] = {
    { 0x197, 6 },                   /* the piano */
    { 0x32d, 4 },                   /* the voice after it */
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
            s->length = s->at = n;
        }
    }
    free(raw);
    if (b != NULL) {
        qsc_destroy(b->qs);
        free(b);
    }
}

static NAOMI_ZIP* open_zip(void) {
    static const char* const places[] = { "mvsc.zip", "../mvsc.zip", "mvsc/mvsc.zip", "../mvsc/mvsc.zip" };
    char path[1100];
    NAOMI_ZIP* z;
    unsigned i;
    for (i = 0; i < sizeof places / sizeof places[0]; i++) {
        /* the Dreamcast's version has no set open: the usual folder, beside the game */
        snprintf(path, sizeof path, "%s/%s", naomi_rom_dir()[0] ? naomi_rom_dir() : "roms", places[i]);
        if ((z = naomi_zip_open(path)) != NULL) {
            return z;
        }
    }
    return NULL;
}

static void load(void) {
    NAOMI_ZIP* z = open_zip();
    uint8_t *rom, *wave, *part;
    clock_t t = clock();
    int i, made = 0;
    if (z == NULL) {
        return;
    }
    rom = malloc(ROM_SIZE);
    wave = malloc(WAVE_SIZE * 2);
    part = malloc(0x20000);
    if (rom != NULL && wave != NULL && part != NULL && naomi_zip_read(z, "mvc.01", part, 0x20000, NULL)) {
        memset(rom, 0xff, ROM_SIZE);
        memcpy(rom, part, 0x8000);
        memcpy(rom + 0x10000, part + 0x8000, 0x18000);
        if (naomi_zip_read(z, "mvc.02", rom + 0x28000, 0x20000, NULL) &&
            naomi_zip_read(z, "mvc.11m", wave, WAVE_SIZE, NULL) &&
            naomi_zip_read(z, "mvc.12m", wave + WAVE_SIZE, WAVE_SIZE, NULL)) {
            for (i = 0; i < WAVE_SIZE * 2; i += 2) {    /* 16-bit ROMs, high byte first */
                uint8_t v = wave[i];
                wave[i] = wave[i + 1];
                wave[i + 1] = v;
            }
            for (i = 0; i < SOUNDS; i++) {
                make(&sounds[i], rom, wave);
                made += sounds[i].length > 0;
            }
        }
    }
    free(part);
    free(wave);
    free(rom);
    naomi_zip_close(z);
    host_log("mvsc.zip: %d of %d sounds, in %.2f s", made, SOUNDS, (double)(clock() - t) / CLOCKS_PER_SEC);
}

/* from the game */
void mvc1_snd_req(int no) {
    int i;
    if (!snd_enabled() || !snd_heard_new(REQUEST | (uint32_t)no)) {
        return;
    }
    for (i = 0; i < SOUNDS; i++) {
        if (sounds[i].code == no) {
            sounds[i].at = 0;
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
            int c;
            for (c = 0; c < 2; c++) {
                int32_t v = buf[k * 2 + c] + s->pcm[s->at * 2 + c] * GAIN / 256;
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
