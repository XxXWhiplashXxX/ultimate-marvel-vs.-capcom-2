/*
 * sfa3_spr.c  Drawings of Street Fighter Alpha 3's, for the moves of its that the mod brings (M. Bison's psycho waves
 * and auras, Sakura Otoshi). They are made at the first use out of the player's own sfa3.zip, put beside mvsc2.zip or in the folder
 * above. Without it this game's own flames are drawn in their place. Only the picture differs: the game keeps the same
 * sprite numbers either way (pl26_def.h), and nothing here is in the state.
 */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "naomi_host.h"

#define SPR_TOP 0x7000              /* the first of the sprite numbers (PL26_SPR_*) */
#define CELL_TOP 0xc000             /* and of their cells' */
#define PRG_TOP 0x180000            /* where sz3.06c is in that game's program */
#define PRG_SIZE 0x80000
#define GFX_SIZE 0x400000           /* each graphics ROM */
#define GFX_BANK 0x200000           /* the graphics are unshuffled this much at a time */
#define SIDE 32                     /* a cell's */
#define CELL_SIZE (4 + SIDE * SIDE / 2 / 8 * 9)
#define AURA_TOP 25                 /* the big aura's first sprite, of these four; then four more for each step back along it */
#define AURA_W 640                  /* of its 2048 across, what one of them draws: more than a screen */
#define AURA_ALL 2048
#define AURA_STEP 160               /* PL26_TAIL_STEP and PL26_TAIL_STEPS */
#define AURA_STEPS 10
#define AURA_H 256
#define CLEAR 15

/* a sprite's record there, or for the big aura its table of 128 strips, and this game's sprites drawn without the ROM */
static const struct {
    uint32_t at;
    int16_t own[2];
} src[] = {
    /* the standing HP's wave */
    { 0x1de1c8, { 275, -1 } }, { 0x1de1d8, { 276, -1 } }, { 0x1de20c, { 277, -1 } },
    { 0x1de2a6, { 277, -1 } }, { 0x1de310, { 277, -1 } }, { 0x1de356, { 278, -1 } },
    { 0x1de39c, { 278, -1 } }, { 0x1de3dc, { -1, -1 } }, { 0x1de404, { -1, -1 } },
    /* the jumping HP's */
    { 0x1de644, { 287, -1 } }, { 0x1de65a, { 288, -1 } }, { 0x1de6be, { 288, -1 } },
    { 0x1de722, { 288, -1 } }, { 0x1de768, { 289, -1 } }, { 0x1de796, { 289, -1 } },
    { 0x1de7ca, { -1, -1 } }, { 0x1de7e6, { -1, -1 } },
    /* the Psycho Crusher, him and its aura */
    { 0x1d6758, { 333, 343 } }, { 0x1d69f6, { 334, 344 } }, { 0x1d6816, { 335, 345 } },
    { 0x1d6b92, { 336, 346 } }, { 0x1d68da, { 333, 343 } }, { 0x1d69f6, { 334, 344 } },
    { 0x1d694a, { 335, 345 } }, { 0x1d6c3e, { 336, 346 } },
    /* the Final Psycho Crusher */
    { 0x1cfe56, { 310, 343 } }, { 0x1d005a, { 311, 344 } }, { 0x1d025e, { 312, 345 } },
    { 0x1d0462, { 313, 346 } },
    /* Sakura Otoshi (PL22_SPR_OTOSHI): their graphics are in the other bank */
    { 0x1f7ca0, { 117, -1 } }, { 0x1fb224, { 471, -1 } }, { 0x1fb326, { 513, -1 } }, { 0x1fb2f2, { 512, -1 } },
    { 0x1fb34e, { 513, -1 } }, { 0x1fb382, { 514, -1 } }, { 0x1fb3b6, { 515, -1 } }, { 0x1fb3d8, { 514, -1 } },
    { 0x1f82da, { 513, -1 } }, { 0x1f85b2, { 512, -1 } }, { 0x1f85f8, { 512, -1 } }, { 0x1f83b2, { 117, -1 } },
    { 0x1f8e90, { 117, -1 } }, { 0x1f8ebe, { 117, -1 } }, { 0x1f8ef2, { 117, -1 } }, { 0x1f8f26, { 117, -1 } },
    { 0x1f8f48, { 117, -1 } }, { 0x1f8f82, { 117, -1 } },
};
#define SOURCES ((int)(sizeof src / sizeof src[0]))
#define OTO_SRC (AURA_TOP + 4)      /* Sakura Otoshi's in src[] */
#define OTO_TOP (AURA_TOP + 4 * AURA_STEPS)     /* and their first sprite (PL22_SPR_OTOSHI), after the aura's */
#define SPRITES (OTO_TOP + SOURCES - OTO_SRC)

/* a sprite's place in src[]; -1 for one along the aura's tail */
static int src_of(int no) {
    return no >= OTO_TOP ? OTO_SRC + (no - OTO_TOP) : no < OTO_SRC ? no : -1;
}

static uint16_t* made[SPRITES];     /* a count of parts, then x, y, palette and cell of each */
static uint8_t* cells;
static int cell_count, cell_room;
static int16_t aura[4][3][AURA_H / SIDE][AURA_ALL / SIDE];     /* the big aura's cells, from CELL_TOP; -1 for none */
static int state;                   /* 0 not tried, 1 from the ROM, 2 this game's own */
static const uint8_t *prg, *gfx, *gfx2;   /* gfx2: the second half of the tiles, its first bank */
static const uint8_t* gfx_now;              /* the one record_put reads */

static int be16(uint32_t at) {
    at -= PRG_TOP;
    return at + 2 <= PRG_SIZE ? (int16_t)(prg[at] << 8 | prg[at + 1]) : 0;
}

static uint32_t be32(uint32_t at) {
    return (uint32_t)(be16(at) & 0xffff) << 16 | (uint32_t)(be16(at + 2) & 0xffff);
}

static void unshuffle(uint64_t* b, int n) {
    int i, h = n / 2;
    if (n == 2) {
        return;
    }
    unshuffle(b, h);
    unshuffle(b + h, h);
    for (i = 0; i < h / 2; i++) {
        uint64_t t = b[h / 2 + i];
        b[h / 2 + i] = b[h + i];
        b[h + i] = t;
    }
}

/* one record's tiles into a picture whose left top is x0, y0; the first tile in front. Pixels are palette * 16 + pen */
static void record_put(uint32_t at, uint8_t* pic, int x0, int y0, int w, int h, int dx) {
    int n = (be16(at + 4) & 0xffff) + 1, bx = be16(at + 6) + dx, by = be16(at + 8), i, tx, ty, x, y;
    if (n > 200) {
        return;
    }
    for (i = n - 1; i >= 0; i--) {
        uint32_t p = at + 10 + 6 * (uint32_t)i;
        int pos = be16(p) & 0xffff, code = be16(p + 2) & 0xffff, attr = be16(p + 4) & 0xffff;
        int nx = (attr >> 8 & 15) + 1, ny = (attr >> 12) + 1;
        for (ty = 0; ty < ny * 16; ty++) {
            for (tx = 0; tx < nx * 16; tx++) {
                const uint8_t* t = gfx_now + (uint32_t)((code + (tx >> 4) + 16 * (ty >> 4)) & 0xffff) * 128 + (ty & 15) * 8;
                int bit = 7 - (tx & 7), v;
                t += (tx & 8) ? 4 : 0;
                v = (t[0] >> bit & 1) | (t[1] >> bit & 1) << 1 | (t[2] >> bit & 1) << 2 | (t[3] >> bit & 1) << 3;
                if (v == CLEAR) {
                    continue;
                }
                x = bx + (pos & 63) * 4 + (attr & 0x20 ? nx * 16 - 1 - tx : tx) - x0;
                y = by + (pos >> 6) * 16 + (attr & 0x40 ? ny * 16 - 1 - ty : ty) - y0;
                if (x >= 0 && x < w && y >= 0 && y < h) {
                    pic[y * w + x] = (uint8_t)((attr & 15) << 4 | v);
                }
            }
        }
    }
}

/* where a 4-bit texture keeps the pixel x, y of a square */
static int twiddle(int x, int y) {
    int k, r = 0;
    for (k = 0; k < 5; k++) {
        r |= (y >> k & 1) << (2 * k) | (x >> k & 1) << (2 * k + 1);
    }
    return r;
}

/* the cell of one square and palette of the picture; -1 for an empty one. All its bytes are kept as they are, which
   lz_unpack takes with a zero before every eight */
static int cell_make(const uint8_t* pic, int w, int h, int left, int top, int pal) {
    uint8_t tex[SIDE * SIDE / 2] = { 0 }, *to;
    int x, y, i, some = 0;
    for (y = 0; y < SIDE; y++) {
        for (x = 0; x < SIDE; x++) {
            int v = left + x < w && top + y < h ? pic[(top + y) * w + left + x] : 0xff;
            if (v != 0xff && v >> 4 == pal) {
                i = twiddle(x, SIDE - 1 - y);       /* the texture's rows go up */
                tex[i >> 1] |= (uint8_t)(((v & 15) + 1) << (i & 1 ? 4 : 0));    /* this game's pen 0 is the clear one */
                some = 1;
            }
        }
    }
    if (!some) {
        return -1;
    }
    if (cell_count == cell_room) {
        uint8_t* more = realloc(cells, (size_t)(cell_room + 256) * CELL_SIZE);
        if (more == NULL) {
            return -1;
        }
        cells = more;
        cell_room += 256;
    }
    to = cells + (size_t)cell_count * CELL_SIZE;
    memset(to, SIDE / 8, 4);
    to += 4;
    for (i = 0; i < (int)sizeof tex; i++) {
        if ((i & 7) == 0) {
            *to++ = 0;
        }
        *to++ = tex[i];
    }
    return CELL_TOP + cell_count++;
}

int sfa3_room(int no);

/* all of the big aura's cells, which its sprites share */
static int aura_make(void) {
    uint8_t* pic = malloc((size_t)AURA_ALL * AURA_H);
    int k, i, pal, x, y;
    if (pic == NULL) {
        return 0;
    }
    gfx_now = gfx;
    for (k = 0; k < 4; k++) {
        memset(pic, 0xff, (size_t)AURA_ALL * AURA_H);
        for (i = 0; i < AURA_ALL / 16; i++) {
            record_put(be32(src[AURA_TOP + k].at + 4 * (uint32_t)i), pic, 0, 0, AURA_ALL, AURA_H, i * 16);
        }
        for (pal = 0; pal < 3; pal++) {
            for (y = 0; y < AURA_H / SIDE; y++) {
                for (x = 0; x < AURA_ALL / SIDE; x++) {
                    int c = cell_make(pic, AURA_ALL, AURA_H, x * SIDE, y * SIDE, pal);
                    aura[k][pal][y][x] = (int16_t)(c < 0 ? -1 : c - CELL_TOP);
                }
            }
        }
    }
    free(pic);
    return 1;
}

static uint16_t* sprite_make(int no) {
    int x0 = -160, y0 = -208, w = 384, h = 320, x, y, pal, n = 0, px = 0, py = 0;
    int big = no >= AURA_TOP && no < OTO_TOP, back = big ? (no - AURA_TOP) / 4 * AURA_STEP : 0;
    uint8_t* pic;
    uint16_t* s;
    if (big) {
        x0 = -125 + back;   /* his body where the plain flying one is */
        y0 = -189;
        w = AURA_W;
        h = AURA_H;
    }
    pic = malloc((size_t)w * h);
    s = calloc(1 + 4 * 512, 2);
    if (pic == NULL || s == NULL) {
        free(pic);
        free(s);
        return NULL;
    }
    memset(pic, 0xff, (size_t)w * h);
    if (!big) {
        gfx_now = no >= OTO_TOP ? gfx2 : gfx;
        record_put(src[src_of(no)].at, pic, x0, y0, w, h, 0);
    }
    for (pal = 0; pal < 3; pal++) {
        for (y = 0; y < h; y += SIDE) {
            for (x = 0; x < w; x += SIDE) {
                int c = -1;
                if (big) {
                    c = back + x < AURA_ALL ? aura[(no - AURA_TOP) % 4][pal][y / SIDE][(back + x) / SIDE] : -1;
                    c = c < 0 ? -1 : CELL_TOP + c;
                } else if (n < 512) {
                    c = cell_make(pic, w, h, x, y, pal);
                }
                if (c < 0) {
                    continue;
                }
                /* each part's place is from the last one's, and counts down */
                s[1 + n * 4] = (uint16_t)(px - (x0 + x));
                s[2 + n * 4] = (uint16_t)(py - (y0 + y));
                s[3 + n * 4] = (uint16_t)(pal * 16);
                s[4 + n * 4] = (uint16_t)c;
                px = x0 + x;
                py = y0 + y;
                n++;
            }
        }
    }
    s[0] = (uint16_t)n;
    if (n > sfa3_room(SPR_TOP + no)) {
        host_log("sfa3.zip: sprite %d has %d tiles", no, n);
    }
    free(pic);
    return s;
}

/* two of this game's sprites as one */
static uint16_t* own_make(int no, const uint8_t* spr_adrs) {
    int k, i, n = 0, px = 0, py = 0;
    uint16_t* s = calloc(1 + 4 * 256, 2);
    if (s == NULL) {
        return NULL;
    }
    for (k = 0; k < 2; k++) {
        int at = src_of(no);
        const int16_t* p;
        int count, x = 0, y = 0;
        if (at < 0 || src[at].own[k] < 0) {  /* the tail has none */
            continue;
        }
        p = (const int16_t*)(spr_adrs + ((const int32_t*)spr_adrs)[src[at].own[k]]);
        count = (uint16_t)*p++;
        for (i = 0; i < count && n < 256; i++, p += 4, n++) {
            x += p[0];
            y += p[1];
            s[1 + n * 4] = (uint16_t)(x - px);
            s[2 + n * 4] = (uint16_t)(y - py);
            s[3 + n * 4] = (uint16_t)p[2];
            s[4 + n * 4] = (uint16_t)p[3];
            px = x;
            py = y;
        }
    }
    s[0] = (uint16_t)n;
    return s;
}

static int load(void) {
    static const char* const parts[8] = { "sz3.13m", "sz3.15m", "sz3.17m", "sz3.19m", "sz3.14m", "sz3.16m", "sz3.18m", "sz3.20m" };
    NAOMI_ZIP* z = extra_rom_open(EXTRA_SFA3);
    uint8_t *code, *rom, *all, *all2;
    int i, j, k, ok = 0;
    if (z == NULL) {
        return 0;
    }
    code = malloc(PRG_SIZE);
    rom = malloc(GFX_SIZE);
    all = malloc(GFX_BANK * 4);     /* the first half of four of them: every tile used */
    all2 = malloc(GFX_BANK * 4);    /* and of the other four, for Sakura's */
    if (code != NULL && rom != NULL && all != NULL && all2 != NULL && naomi_zip_read(z, "sz3.06c", code, PRG_SIZE, NULL)) {
        for (i = 0; i < PRG_SIZE; i += 2) {
            uint8_t v = code[i];
            code[i] = code[i + 1];
            code[i + 1] = v;
        }
        prg = code;
        ok = be16(0x1d6758) == 6 && be16(0x1d675e) == -112 && be32(0x1cfe56) == 0x1d704a;
        for (j = 0; j < 2 && ok; j++) {
            uint8_t* to = j ? all2 : all;
            for (k = 0; k < 4 && ok; k++) {
                ok = naomi_zip_read(z, parts[j * 4 + k], rom, GFX_SIZE, NULL);
                for (i = 0; i < GFX_BANK && ok; i += 2) {
                    to[i * 4 + k * 2] = rom[i];
                    to[i * 4 + k * 2 + 1] = rom[i + 1];
                }
            }
            for (i = 0; i < 4 && ok; i++) {
                unshuffle((uint64_t*)(void*)(to + i * GFX_BANK), GFX_BANK / 8);
            }
        }
        if (ok) {
            gfx = all;
            gfx2 = all2;
            ok = aura_make();
            for (i = 0; i < SPRITES && ok; i++) {
                ok = (made[i] = sprite_make(i)) != NULL;
            }
        }
    }
    free(code);
    free(rom);
    free(all);
    free(all2);
    prg = gfx = gfx2 = NULL;
    naomi_zip_close(z);
    host_log(ok ? "sfa3.zip: M. Bison's waves and auras and Sakura Otoshi, %d cells" : "sfa3.zip: not the set the mod knows (%d)", cell_count);
    return ok;
}

/* from sprite.c: the parts of the sprite no, of a player whose own are at spr_adrs; NULL if it isn't one of these */
void* sfa3_sprite(int no, void* spr_adrs) {
    static uint16_t none[1];
    no -= SPR_TOP;
    if (no < 0 || no >= SPRITES) {
        return NULL;
    }
    if (state == 0) {
        state = load() ? 1 : 2;
        if (state == 2) {
            memset(made, 0, sizeof made);
        }
    }
    if (made[no] == NULL && state == 2) {
        made[no] = own_make(no, spr_adrs);
    }
    return made[no] != NULL ? made[no] : none;
}

/* and one of their cells; NULL if it's the game's */
void* sfa3_cell(int no) {
    no -= CELL_TOP;
    return no >= 0 && no < cell_count ? cells + (size_t)no * CELL_SIZE : NULL;
}

#define TILES 0x300

static uint32_t tiles[TILES + 1];       /* sprite.c's SPR_TILE */
static uint32_t buff[0x40000 / 4];

void* sfa3_tile(int no) {
    return &tiles[no >= 0 && no < TILES ? no : TILES];
}

void* sfa3_buff(void) {
    return buff;
}

/* the waves', the Psycho Crusher's and the big aura's: at least what either way of drawing them takes */
int sfa3_room(int no) {
    no -= SPR_TOP;
    return no >= OTO_TOP ? 48 : no < 17 ? 32 : no < 25 ? 104 : 176;
}
