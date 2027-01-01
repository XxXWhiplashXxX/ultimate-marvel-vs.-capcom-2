/*
 * sfa3_spr.c  Drawings of Street Fighter Alpha 3's, for the moves of its that the mod brings (M. Bison's psycho waves
 * and auras, Sakura Otoshi, Ryu's elbow, Ken's step kick, Chun-Li's flip kick and Spinning Bird Kick). They are made at the first use out of the player's own sfa3.zip, put beside mvsc2.zip or in the folder
 * above. Without it this game's own flames are drawn in their place. Only the picture differs: the game keeps the same
 * sprite numbers either way (pl26_def.h), and nothing here is in the state.
 * Mephisto's head and fire, for Blackheart's grab, are made the same way out of Marvel Super Heroes vs. Street Fighter's
 * mshvsf.zip (vsf_load). Without it nothing is drawn for them. So is Akuma's dive kick of before this game, for his Demon
 * Flip; without it he has this game's. So are Blackheart's Inferno's fire and lightning, which without it are this game's
 * ice in their colours.
 */

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "naomi_host.h"

#define SPR_TOP 0x7000              /* the first of the sprite numbers (PL26_SPR_*) */
#define CELL_TOP 0xc000             /* and of their cells' */
#define PRG_TOP 0x100000            /* where sz3.05c, sz3.06c and then sz3.07c are in that game's program */
#define PRG_PART 0x80000
#define PRG_SIZE (PRG_PART * 3)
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
    uint32_t add;       /* a second record drawn with it, ADD_DX over: Yoga Stream's fire on him */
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
    /* Ryu's elbow, Ken's step kick, Chun-Li's flip kick and Spinning Bird Kick (PL_SPR_SFA on, mod_moves.c) */
    { 0x15102e, { 313, -1 } }, { 0x151068, { 313, -1 } }, { 0x150e1e, { 277, -1 } }, { 0x150e64, { 278, -1 } },
    { 0x150e92, { 278, -1 } }, { 0x150ed2, { 278, -1 } }, { 0x150f0c, { 277, -1 } }, { 0x150f52, { 313, -1 } },
    { 0x15b232, { 151, -1 } }, { 0x15b266, { 151, -1 } }, { 0x15b294, { 152, -1 } }, { 0x15b2aa, { 152, -1 } },
    { 0x15b2cc, { 159, -1 } }, { 0x15b2f4, { 160, -1 } }, { 0x15b31c, { 161, -1 } }, { 0x15b374, { 161, -1 } },
    { 0x15b3cc, { 156, -1 } }, { 0x15b3fa, { 157, -1 } }, { 0x15b428, { 158, -1 } }, { 0x15b456, { 49, -1 } },
    { 0x157d46, { 282, -1 } }, { 0x18370a, { 162, -1 } }, { 0x18374a, { 162, -1 } }, { 0x18378a, { 163, -1 } },
    { 0x1837c4, { 163, -1 } }, { 0x1837ec, { 164, -1 } }, { 0x18383e, { 165, -1 } }, { 0x18387e, { 165, -1 } },
    { 0x1838b2, { 59, -1 } }, { 0x1815ba, { 55, -1 } }, { 0x1815f4, { 56, -1 } }, { 0x180f30, { 66, -1 } },
    { 0x180f82, { 67, -1 } }, { 0x181430, { 48, -1 } }, { 0x1816e4, { 59, -1 } }, { 0x181718, { 60, -1 } },
    { 0x18403e, { 233, -1 } }, { 0x184066, { 234, -1 } }, { 0x184088, { 235, -1 } }, { 0x1840b6, { 236, -1 } },
    { 0x1841ee, { 236, -1 } }, { 0x184210, { 235, -1 } }, { 0x184238, { 234, -1 } }, { 0x1840e4, { 233, -1 } },
    { 0x18411e, { 236, -1 } }, { 0x184152, { 235, -1 } }, { 0x184180, { 234, -1 } }, { 0x1841b4, { 233, -1 } },
    { 0x18425a, { 236, -1 } }, { 0x184288, { 235, -1 } }, { 0x1842b6, { 234, -1 } }, { 0x1842d8, { 233, -1 } },
    { 0x184300, { 60, -1 } }, { 0x18432e, { 59, -1 } }, { 0x18163a, { 57, -1 } }, { 0x181686, { 58, -1 } },
    /* Charlie's Knee Bazooka */
    { 0x170110, { 83, -1 } }, { 0x17015c, { 83, -1 } }, { 0x17019c, { 204, -1 } }, { 0x1701e8, { 204, -1 } },
    { 0x170234, { 204, -1 } }, { 0x16d2d2, { 83, -1 } }, { 0x16d306, { 84, -1 } },
    /* Zangief's headbutts, low kicks and knee drop (their graphics are in the other bank) */
    { 0x221ee6, { 17, -1 } }, { 0x2213f2, { 17, -1 } }, { 0x226b0e, { 63, -1 } }, { 0x226b60, { 63, -1 } },
    { 0x226bb8, { 63, -1 } }, { 0x226bec, { 63, -1 } }, { 0x221e38, { 63, -1 } }, { 0x225348, { 67, -1 } },
    { 0x2252b6, { 175, -1 } }, { 0x2252f6, { 175, -1 } }, { 0x2214a8, { 67, -1 } }, { 0x226c32, { 63, -1 } },
    { 0x226c66, { 63, -1 } }, { 0x226c94, { 63, -1 } },
    /* Dhalsim's Yoga Shock and Yoga Stream */
    { 0x217754, { 23, -1 } }, { 0x2177ac, { 23, -1 } }, { 0x2177f2, { 217, -1 } }, { 0x21784a, { 217, -1 } },
    { 0x2163c6, { 61, -1 } }, { 0x2163ee, { 61, -1 } }, { 0x216416, { 61, -1 } }, { 0x21bbec, { 217, -1 } },
    { 0x21bc14, { 215, -1 } }, { 0x21bc48, { 23, -1 } }, { 0x21bc76, { 61, -1 } }, { 0x21bcbc, { 61, -1 } },
    { 0x2168ca, { 23, -1 } },
    /* and lying with each of the fire's drawings in front of him */
    { 0x21bcbc, { 61, -1 }, 0x21b9a0 },
    { 0x21bcbc, { 61, -1 }, 0x21b9b0 },
    { 0x21bcbc, { 61, -1 }, 0x21b9cc },
    { 0x21bcbc, { 61, -1 }, 0x21b9e8 },
    { 0x21bcbc, { 61, -1 }, 0x21ba10 },
    { 0x21bcbc, { 61, -1 }, 0x21ba3e },
    { 0x21bcbc, { 61, -1 }, 0x21ba6c },
    { 0x21bcbc, { 61, -1 }, 0x21baa0 },
    { 0x21bcbc, { 61, -1 }, 0x21bad4 },
};
#define SOURCES ((int)(sizeof src / sizeof src[0]))
#define OTO_SRC (AURA_TOP + 4)      /* Sakura Otoshi's in src[] */
#define OTO_TOP (AURA_TOP + 4 * AURA_STEPS)     /* and their first sprite (PL22_SPR_OTOSHI), after the aura's */
#define BODY_TOP (OTO_TOP + 18)                 /* then PL_SPR_SFA */
#define SPRITES (OTO_TOP + SOURCES - OTO_SRC)
#define ZAN_TOP (BODY_TOP + 63)                 /* Zangief's among them */
#define ZAN_SPRITES 14
#define FIRE_TOP (BODY_TOP + 90)                /* and the drawings with Yoga Stream's fire */
#define FIRE_SPRITES 9
#define ADD_DX -75                              /* the fire is 75 dots before him */

/* a sprite's place in src[]; -1 for one along the aura's tail */
static int src_of(int no) {
    return no >= OTO_TOP ? OTO_SRC + (no - OTO_TOP) : no < OTO_SRC ? no : -1;
}

static uint16_t* made[SPRITES];     /* a count of parts, then x, y, palette and cell of each */
static uint8_t* cells;
static int cell_count, cell_room;
static int cell_base = CELL_TOP;    /* Build 16: the first number cell_make gives; Sentinel's drawings (cota_load) have their own */
static int16_t aura[4][3][AURA_H / SIDE][AURA_ALL / SIDE];     /* the big aura's cells, from CELL_TOP; -1 for none */
static int state;                   /* 0 not tried, 1 from the ROM, 2 this game's own */
static uint32_t prg_top = PRG_TOP; /* where prg is from in its game */
static uint32_t prg_size = PRG_SIZE;
static const uint8_t *prg, *gfx, *gfx2;   /* gfx2: the second half of the tiles, its first bank */
static const uint8_t* gfx_now;              /* the one record_put reads */

static int be16(uint32_t at) {
    at -= prg_top;
    return at < prg_size && at + 2 <= prg_size ? (int16_t)(prg[at] << 8 | prg[at + 1]) : 0;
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
    if (cell_count >= 0x10000 - cell_base) {
        return -1;      /* mediums mod: no cell numbers left (a sprite's parts are 16 bits) */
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
    return cell_base + cell_count++;
}

int sfa3_room(int no);

/* a picture's cells as a sprite: the palette lines from line to line + lines - 1 */
static uint16_t* parts_make(const uint8_t* pic, int x0, int y0, int w, int h, int line, int lines) {
    int x, y, pal, n = 0, px = 0, py = 0;
    uint16_t* s = calloc(1 + 4 * 512, 2);
    if (s == NULL) {
        return NULL;
    }
    for (pal = line; pal < line + lines; pal++) {
        for (y = 0; y < h; y += SIDE) {
            for (x = 0; x < w; x += SIDE) {
                int c = n < 512 ? cell_make(pic, w, h, x, y, pal) : -1;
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
    return s;
}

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
    if (!big) {
        pic = malloc((size_t)w * h);
        if (pic == NULL) {
            return NULL;
        }
        memset(pic, 0xff, (size_t)w * h);
        gfx_now = (no >= OTO_TOP && no < BODY_TOP) || (no >= ZAN_TOP && no < ZAN_TOP + ZAN_SPRITES) ? gfx2 : gfx;
        if (src[src_of(no)].add) {
            x0 = -260;      /* the fire reaches further forward */
            memset(pic, 0xff, (size_t)w * h);
            record_put(src[src_of(no)].add, pic, x0, y0, w, h, ADD_DX);
        }
        {   /* him first, so the fire is in front */
            uint8_t* body = src[src_of(no)].add ? malloc((size_t)w * h) : NULL;
            if (body != NULL) {
                int i;
                memset(body, 0xff, (size_t)w * h);
                record_put(src[src_of(no)].at, body, x0, y0, w, h, 0);
                for (i = 0; i < w * h; i++) {
                    if (pic[i] == 0xff) {
                        pic[i] = body[i];
                    }
                }
                free(body);
            } else {
                record_put(src[src_of(no)].at, pic, x0, y0, w, h, 0);
            }
        }
        s = parts_make(pic, x0, y0, w, h, 0, 3);
        if (s != NULL && s[0] > sfa3_room(SPR_TOP + no)) {
            host_log("sfa3.zip: sprite %d has %d tiles", no, s[0]);
        }
        free(pic);
        return s;
    }
    s = calloc(1 + 4 * 512, 2);
    if (s == NULL) {
        return NULL;
    }
    for (pal = 0; pal < 3; pal++) {
        for (y = 0; y < h; y += SIDE) {
            for (x = 0; x < w; x += SIDE) {
                int c = back + x < AURA_ALL && n < 512 ? aura[(no - AURA_TOP) % 4][pal][y / SIDE][(back + x) / SIDE] : -1;
                if (c < 0) {
                    continue;
                }
                /* each part's place is from the last one's, and counts down */
                s[1 + n * 4] = (uint16_t)(px - (x0 + x));
                s[2 + n * 4] = (uint16_t)(py - (y0 + y));
                s[3 + n * 4] = (uint16_t)(pal * 16);
                s[4 + n * 4] = (uint16_t)(CELL_TOP + c);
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

/* a half of four graphics ROMs, unshuffled */
static int gfx_read(NAOMI_ZIP* z, const char* const parts[4], int half, uint8_t* rom, uint8_t* to) {
    int i, k;
    for (k = 0; k < 4; k++) {
        if (!naomi_zip_read(z, parts[k], rom, GFX_SIZE, NULL)) {
            return 0;
        }
        for (i = 0; i < GFX_BANK; i += 2) {
            to[i * 4 + k * 2] = rom[half * GFX_BANK + i];
            to[i * 4 + k * 2 + 1] = rom[half * GFX_BANK + i + 1];
        }
    }
    for (i = 0; i < 4; i++) {
        unshuffle((uint64_t*)(void*)(to + i * GFX_BANK), GFX_BANK / 8);
    }
    return 1;
}

/* a program ROM's bytes as the game sees them */
static void swap_bytes(uint8_t* p, int n) {
    int i;
    for (i = 0; i < n; i += 2) {
        uint8_t v = p[i];
        p[i] = p[i + 1];
        p[i + 1] = v;
    }
}

static int load(void) {
    static const char* const parts[8] = { "sz3.13m", "sz3.15m", "sz3.17m", "sz3.19m", "sz3.14m", "sz3.16m", "sz3.18m", "sz3.20m" };
    NAOMI_ZIP* z = extra_rom_open(EXTRA_SFA3);
    uint8_t *code, *rom, *all, *all2;
    int i, ok = 0;
    if (z == NULL) {
        return 0;
    }
    code = malloc(PRG_SIZE);
    rom = malloc(GFX_SIZE);
    all = malloc(GFX_BANK * 4);     /* the first half of four of them: every tile used */
    all2 = malloc(GFX_BANK * 4);    /* and of the other four, for Sakura's */
    if (code != NULL && rom != NULL && all != NULL && all2 != NULL && naomi_zip_read(z, "sz3.05c", code, PRG_PART, NULL)
        && naomi_zip_read(z, "sz3.06c", code + PRG_PART, PRG_PART, NULL)
        && naomi_zip_read(z, "sz3.07c", code + PRG_PART * 2, PRG_PART, NULL)) {
        swap_bytes(code, PRG_SIZE);
        prg = code;
        prg_top = PRG_TOP;
        prg_size = PRG_SIZE;
        ok = be16(0x15102e) == 6 && be16(0x15b232) == 6 && be16(0x18370a) == 6 && be16(0x1d6758) == 6 && be16(0x1d675e) == -112 && be32(0x1cfe56) == 0x1d704a && be16(0x221ee6) == 6 && be16(0x217754) == 6;
        ok = ok && gfx_read(z, parts, 0, rom, all) && gfx_read(z, parts + 4, 0, rom, all2);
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
    host_log(ok ? "sfa3.zip: drawings of the moves it brings, %d cells" : "sfa3.zip: not the set the mod knows (%d)", cell_count);
    return ok;
}

/* Mephisto, in Marvel Super Heroes vs. Street Fighter: his head, then his fire (PL35_SPR_HEAD on). Its sprites are a list
   of tiles with their palettes, and apart from it a list of their places */
#define VSF_TOP 0x7100
#define VSF_PRG 0x280000            /* mvs.08a, mvs.09b and then mvs.10b in its program */
#define VSF_PRG_SIZE (PRG_PART * 3)
#define VSF_X -288                  /* the pictures' left top and size: they are from -287 to 65 and -64 to 128 */
#define VSF_Y -64
#define VSF_W 384
#define VSF_H 192

static const uint32_t vsf_src[] = {
    0x2eea46, 0x2f85f2, 0x2f8608, 0x2f8642, 0x2f866c, 0x2f869a, 0x2f86d0, 0x2f86fe, 0x2f872c, 0x2f875a, 0x2f8788, 0x2f87be,
};
#define VSF_SPRITES ((int)(sizeof vsf_src / sizeof vsf_src[0]))

/* and Akuma's dive kick (PL1E_SPR_DIVE), after them. Its tiles are in the second half of the other four graphics ROMs */
#define DIVE_NO (VSF_TOP + VSF_SPRITES)
#define DIVE_AT 0x315fec
#define DIVE_X -160
#define DIVE_Y -160
#define DIVE_SIDE 256
#define DIVE_OWN 279                /* this game's */

static uint16_t* dive_made;

/* and Blackheart's Inferno (PL35_SPR_INFERNO on), and this game's own drawing in its place: the fire's column (its start, the light, 16
   of what flies in it), the ground before it and under it, and three kinds of pieces; then the lightning and its ball */
#define INF_TOP (DIVE_NO + 1)
#define INF_X -96                   /* the pictures' left top and size */
#define INF_Y -238
#define INF_W 192
#define INF_H 288
static const struct {
    uint32_t at;
    int own;
} inf_src[] = {
    { 0x2f5642, 735 }, { 0x2f5478, 32815 }, { 0x2f4d88, 32799 }, { 0x2f4e02, 32800 }, { 0x2f4e44, 32801 }, { 0x2f4eae, 32802 },
    { 0x2f4f28, 32803 }, { 0x2f4fa2, 32804 }, { 0x2f4fe6, 32805 }, { 0x2f5058, 32806 }, { 0x2f50de, 32807 }, { 0x2f5168, 32808 },
    { 0x2f51b4, 32809 }, { 0x2f5232, 32810 }, { 0x2f52bc, 32811 }, { 0x2f5342, 32812 }, { 0x2f5388, 32813 }, { 0x2f53fa, 32814 },
    { 0x2f4c8c, 704 }, { 0x2f4cc6, 705 }, { 0x2f4cd4, 706 }, { 0x2f4ce2, 707 }, { 0x2f4cf0, 708 }, { 0x2f4cfe, 709 },
    { 0x2f4d0c, 710 }, { 0x2f4d22, 711 }, { 0x2f4d44, 712 }, { 0x2f4d66, 713 }, { 0x2f562c, 32816 }, { 0x2f7680, 32831 },
    { 0x2f768e, 32831 }, { 0x2f769c, 32831 }, { 0x2f75e6, 32830 }, { 0x2f75f4, 32830 }, { 0x2f7602, 32830 }, { 0x2f7610, 32830 },
    { 0x2f761e, 32830 }, { 0x2f7556, 32829 }, { 0x2f4ae8, 32815 }, { 0x2f4b3a, 32815 }, { 0x2f4b7c, 32815 }, { 0x2f4bba, 32815 },
    { 0x2f4c0c, 32815 }, { 0x2f4c4e, 32815 }, { 0x2f370e, 32817 }, { 0x2f3790, 32817 }, { 0x2f381a, 32817 }, { 0x2f3890, 32817 },
    { 0x2f391e, 32817 }, { 0x2f3994, 32817 }, { 0x2f3a1a, 32817 }, { 0x2f3a98, 32817 }, { 0x2f3b22, 32817 }, { 0x2f3ba4, 32817 },
    { 0x2f3c26, 32817 }, { 0x2f3ca0, 32817 }, { 0x2f3d1a, 32817 }, { 0x2f3d98, 32817 }, { 0x2f3e22, 32817 }, { 0x2f3ea4, 32817 },
    { 0x2f3f32, 32817 }, { 0x2f3fb8, 32817 }, { 0x2f403e, 32817 }, { 0x2f40bc, 32817 }, { 0x2f4136, 32817 },
};
#define INF_SPRITES ((int)(sizeof inf_src / sizeof inf_src[0]))
#define OWN_SET 0x8000              /* the game's SPR_NO_SET */

static uint16_t* inf_made[INF_SPRITES];
static uint16_t* vsf_made[VSF_SPRITES];
static int vsf_state;               /* as state; 2 for none */

static void vsf_put(uint32_t at, uint8_t* pic, int x0, int y0, int w, int h);

static int vsf_cota;                /* X-Men: Children of the Atom's records: the count first, then the kind */
static int vsf_sen;                 /* Sentinel's (cota_load): flipped pieces take their tiles in a row, as MAME's cps2 and the data viewer */
static int vsf_fy;                  /* Sentinel's: 0x8000 | pivot, the whole drawing upside down about it (COTA 013A64/013A70) */

static void vsf_put(uint32_t at, uint8_t* pic, int x0, int y0, int w, int h) {
    int one = be16(vsf_cota ? at + 2 : at) == 0;    /* the one kind has the same attribute for all its pieces */
    int n = one ? be16(vsf_cota ? at : at + 2) : be16(at + 4) + 1, x = 0, y = 0, i, tx, ty, bytes;
    uint32_t pos = be32(at + 6);
    int left[200], top[200];
    if (n < 1 || n > 200) {
        return;
    }
    bytes = be16(pos) != 0;         /* all but the first place as bytes; each is from the last one's */
    pos += 2;
    for (i = 0; i < n; i++) {
        if (i == 0 || !bytes) {
            x += be16(pos);
            y += be16(pos + 2);
            pos += 4;
        } else {
            int v = be16(pos);
            x += (int8_t)(v >> 8);
            y += (int8_t)v;
            pos += 2;
        }
        left[i] = x;
        top[i] = y;
    }
    /* the last piece is drawn first (on the bottom); Sentinel's (vsf_sen): the other way, the last on top, as the COTA
       recomp's screen shows (Build 12: idle frames 24EC8A / 24EF28 / 24F0FC, 3475 / 2890 / 3712 overlapping pixels agree) */
    for (int k = 0; k < n; k++) {
        i = vsf_sen ? k : n - 1 - k;
        int code = be16(at + 10 + (one ? 2 : 4) * (uint32_t)i) & 0xffff;
        int attr = be16(one ? at + 4 : at + 12 + 4 * (uint32_t)i) & 0xffff;
        int nx = (attr >> 8 & 15) + 1, ny = (attr >> 12) + 1, line = (attr & 0x1f) - 12;
        for (ty = 0; ty < ny * 16; ty++) {
            for (tx = 0; tx < nx * 16; tx++) {
                int tile = (vsf_sen && (attr & 0x60)) ? code + (tx >> 4) + 16 * (ty >> 4) : (code & ~15) + ((code + (tx >> 4)) & 15) + 16 * (ty >> 4), bit = 7 - (tx & 7), v;
                const uint8_t* t = gfx_now + (uint32_t)(tile & 0xffff) * 128 + (ty & 15) * 8 + ((tx & 8) ? 4 : 0);
                v = (t[0] >> bit & 1) | (t[1] >> bit & 1) << 1 | (t[2] >> bit & 1) << 2 | (t[3] >> bit & 1) << 3;
                if (v == CLEAR) {
                    continue;
                }
                x = left[i] + (attr & 0x20 ? nx * 16 - 1 - tx : tx) - x0;
                y = top[i] + (attr & 0x40 ? ny * 16 - 1 - ty : ty);
                if (vsf_fy) {
                    y = -(vsf_fy & 0xfff) - 1 - y;
                }
                y -= y0;
                if (x >= 0 && x < w && y >= 0 && y < h) {
                    pic[y * w + x] = (uint8_t)((line & 15) << 4 | v);
                }
            }
        }
    }
}

static int vsf_load(void) {
    static const char* const parts[8] = { "mvs.13m", "mvs.15m", "mvs.17m", "mvs.19m", "mvs.14m", "mvs.16m", "mvs.18m", "mvs.20m" };
    NAOMI_ZIP* z = extra_rom_open(EXTRA_MSHVSF);
    uint8_t *code, *rom, *all, *pic;
    int i, ok = 0, most = 0;
    if (z == NULL) {
        return 0;
    }
    code = malloc(VSF_PRG_SIZE);
    rom = malloc(GFX_SIZE);
    all = malloc(GFX_BANK * 4);
    pic = malloc(VSF_W * VSF_H);
    if (code != NULL && rom != NULL && all != NULL && pic != NULL && naomi_zip_read(z, "mvs.08a", code, PRG_PART, NULL)
        && naomi_zip_read(z, "mvs.09b", code + PRG_PART, PRG_PART, NULL)
        && naomi_zip_read(z, "mvs.10b", code + PRG_PART * 2, PRG_PART, NULL)) {
        swap_bytes(code, VSF_PRG_SIZE);
        prg = code;
        prg_top = VSF_PRG;
        prg_size = VSF_PRG_SIZE;
        ok = be32(vsf_src[0] + 6) == 0x35d5b6 && be16(DIVE_AT) == 2 && be32(DIVE_AT + 6) == 0x38ea80;
        for (i = 0; i < VSF_SPRITES && ok; i++) {
            ok = be16(vsf_src[i]) == 2;
        }
        ok = ok && gfx_read(z, parts, 0, rom, all);
        gfx_now = all;
        for (i = 0; i < VSF_SPRITES && ok; i++) {
            memset(pic, 0xff, VSF_W * VSF_H);
            vsf_put(vsf_src[i], pic, VSF_X, VSF_Y, VSF_W, VSF_H);
            ok = (vsf_made[i] = parts_make(pic, VSF_X, VSF_Y, VSF_W, VSF_H, 1, 2)) != NULL;
            if (ok && vsf_made[i][0] > most) {
                most = vsf_made[i][0];
            }
            if (ok && vsf_made[i][0] > sfa3_room(VSF_TOP + i)) {
                host_log("mshvsf.zip: drawing %d has %d tiles", i, vsf_made[i][0]);
            }
        }
        for (i = 0; i < INF_SPRITES && ok; i++) {
            memset(pic, 0xff, VSF_W * VSF_H);
            vsf_put(inf_src[i].at, pic, INF_X, INF_Y, INF_W, INF_H);
            ok = (be16(inf_src[i].at) == 2 || be16(inf_src[i].at) == 0)
                && (inf_made[i] = parts_make(pic, INF_X, INF_Y, INF_W, INF_H, 1, 1)) != NULL;
            if (ok && inf_made[i][0] > sfa3_room(INF_TOP + i)) {
                host_log("mshvsf.zip: the Inferno's drawing %d has %d tiles", i, inf_made[i][0]);
            }
        }
        if (ok && gfx_read(z, parts + 4, 1, rom, all)) {
            uint8_t* body = malloc(DIVE_SIDE * DIVE_SIDE);
            if (body != NULL) {
                memset(body, 0xff, DIVE_SIDE * DIVE_SIDE);
                vsf_put(DIVE_AT, body, DIVE_X, DIVE_Y, DIVE_SIDE, DIVE_SIDE);
                dive_made = parts_make(body, DIVE_X, DIVE_Y, DIVE_SIDE, DIVE_SIDE, 0, 1);
                free(body);
            }
        }
    }
    free(code);
    free(rom);
    free(all);
    free(pic);
    prg = gfx_now = NULL;
    naomi_zip_close(z);
    host_log(ok ? "mshvsf.zip: Mephisto's drawings, up to %d tiles" : "mshvsf.zip: not the set the mod knows (%d)", most);
    return ok;
}

/* Juggernaut's command grab (PL29_SPR_HAND on), from X-Men vs. Street Fighter's xmvsf.zip: the open hand, then its two
   wider cracks in the ground. Its pictures are made as Mephisto's are. The cracks are put where this game's small one
   (sprite 246) is from the same place, which is what shows without the zip */
#define XSF_TOP 0x7200
#define XSF_SPRITES 3
#define XSF_PRG 0x200000            /* xvs.07 and then xvs.08 in its program */
#define XSF_SIDE 384
static const struct {
    uint32_t at;
    int16_t own, dx, dy;            /* this game's sprite in its place, and how far the picture is moved */
} xsf_src[XSF_SPRITES] = {
    { 0x24ba6e, 136, 0, 0 }, { 0x24dfb0, 246, -173, 18 }, { 0x24df9e, 246, -173, 12 },
};
static uint16_t* xsf_made[XSF_SPRITES];
static int xsf_state;

static int xsf_load(void) {
    static const char* const parts[4] = { "xvs.13m", "xvs.15m", "xvs.17m", "xvs.19m" };
    NAOMI_ZIP* z = extra_rom_open(EXTRA_XMVSF);
    uint8_t *code, *rom, *all, *pic;
    int i, ok = 0;
    if (z == NULL) {
        return 0;
    }
    code = malloc(PRG_PART * 2);
    rom = malloc(GFX_SIZE);
    all = malloc(GFX_BANK * 4);
    pic = malloc(XSF_SIDE * XSF_SIDE);
    if (code != NULL && rom != NULL && all != NULL && pic != NULL && naomi_zip_read(z, "xvs.07", code, PRG_PART, NULL)
        && naomi_zip_read(z, "xvs.08", code + PRG_PART, PRG_PART, NULL)) {
        swap_bytes(code, PRG_PART * 2);
        prg = code;
        prg_top = XSF_PRG;
        prg_size = PRG_PART * 2;
        ok = gfx_read(z, parts, 0, rom, all);
        gfx_now = all;
        for (i = 0; i < XSF_SPRITES && ok; i++) {
            ok = be16(xsf_src[i].at) == 2;
            if (ok) {
                memset(pic, 0xff, XSF_SIDE * XSF_SIDE);
                vsf_put(xsf_src[i].at, pic, -XSF_SIDE / 2, -XSF_SIDE / 2, XSF_SIDE, XSF_SIDE);
                ok = (xsf_made[i] = parts_make(pic, -XSF_SIDE / 2 + xsf_src[i].dx, -XSF_SIDE / 2 + xsf_src[i].dy,
                                               XSF_SIDE, XSF_SIDE, 0, 3)) != NULL;
                if (ok && xsf_made[i][0] > sfa3_room(XSF_TOP + i)) {
                    host_log("xmvsf.zip: drawing %d has %d tiles", i, xsf_made[i][0]);
                }
            }
        }
    }
    free(code);
    free(rom);
    free(all);
    free(pic);
    prg = gfx_now = NULL;
    naomi_zip_close(z);
    host_log(ok ? "xmvsf.zip: the drawings of Juggernaut's grab" : "xmvsf.zip: not the set the mod knows");
    return ok;
}

/* Thanos's moves this game left out (PL36_SPR_* in pl36_def.h), from Marvel Super Heroes' msh.zip: him with the rock
   pillar, the wave of rock and the wave of fire, then the boulder, the flame and the Time Gem's ring. That game gave the
   gems on his glove a palette of their own, which this one doesn't: each of their colours is the nearest of his. The
   rocks are in his palette 2 here, the flame and the ring in 3. Without the zip it is his own drawings nearest to them */
#define MSH_TOP 0x7300
#define MSH_PRG 0x300000            /* msh.09a and then msh.10b in its program */
#define MSH_X -352                  /* the pictures' left top and size */
#define MSH_Y -224
#define MSH_W 480
#define MSH_H 288
enum { MSH_PILLAR, MSH_WAVE, MSH_BODY, MSH_ROCK, MSH_FLAME, MSH_RING };
static const struct {
    uint32_t at;
    int16_t own, kind;              /* this game's sprite in its place */
} msh_src[] = {
    { 0x32ed4a, 257, MSH_PILLAR }, { 0x32ed88, 258, MSH_PILLAR }, { 0x32ee06, 260, MSH_PILLAR },
    { 0x32eecc, 262, MSH_PILLAR }, { 0x32efda, 264, MSH_PILLAR }, { 0x32f0b4, 266, MSH_PILLAR },
    { 0x32f126, 268, MSH_PILLAR }, { 0x32f160, 268, MSH_PILLAR }, { 0x32ed08, 257, MSH_PILLAR },
    { 0x32f3c2, 288, MSH_WAVE }, { 0x32f3ec, 288, MSH_WAVE }, { 0x32f422, 289, MSH_WAVE }, { 0x32f4e0, 290, MSH_WAVE },
    { 0x32f5ba, 291, MSH_WAVE }, { 0x32f6ac, 291, MSH_WAVE }, { 0x32f79a, 291, MSH_WAVE }, { 0x32f890, 291, MSH_WAVE },
    { 0x32f986, 291, MSH_WAVE }, { 0x32fa5c, 290, MSH_WAVE }, { 0x32fb06, 290, MSH_WAVE }, { 0x32fb80, 289, MSH_WAVE },
    { 0x32fbd6, 289, MSH_WAVE }, { 0x32fc20, 288, MSH_WAVE }, { 0x32d27e, 288, MSH_WAVE },
    { 0x32fdc4, 297, MSH_BODY }, { 0x32fe16, 297, MSH_BODY }, { 0x32fe68, 298, MSH_BODY },
    { 0x32fe96, 298, MSH_BODY }, { 0x32fecc, 298, MSH_BODY }, { 0x32ff0e, 297, MSH_BODY },
    { 0x334c0c, 533, MSH_ROCK }, { 0x334c62, 533, MSH_ROCK }, { 0x334cb0, 533, MSH_ROCK }, { 0x334d02, 533, MSH_ROCK },
    { 0x334d58, 533, MSH_ROCK }, { 0x334dae, 533, MSH_ROCK }, { 0x334dfc, 533, MSH_ROCK }, { 0x334e4e, 533, MSH_ROCK },
    { 0x334ff8, 533, MSH_FLAME }, { 0x335006, 533, MSH_FLAME }, { 0x33501c, 533, MSH_FLAME },
    { 0x33503a, 533, MSH_FLAME }, { 0x335054, 533, MSH_FLAME }, { 0x335066, 533, MSH_FLAME },
    { 0x337602, 533, MSH_RING }, { 0x33768c, 533, MSH_RING }, { 0x3376ca, 533, MSH_RING }, { 0x337728, 533, MSH_RING },
    { 0x3377f6, 533, MSH_RING }, { 0x337868, 533, MSH_RING }, { 0x3378d6, 533, MSH_RING }, { 0x3379d0, 533, MSH_RING },
    { 0x337a5a, 533, MSH_RING }, { 0x337b0c, 533, MSH_RING }, { 0x337c0e, 533, MSH_RING }, { 0x337ca0, 533, MSH_RING },
    { 0x337d52, 533, MSH_RING }, { 0x337e54, 533, MSH_RING }, { 0x337ee6, 533, MSH_RING }, { 0x337f40, 533, MSH_RING },
};
#define MSH_SPRITES ((int)(sizeof msh_src / sizeof msh_src[0]))
static uint16_t* msh_made[MSH_SPRITES];
static int msh_state;

/* the glove's colours there, and his body's, by pen */
static const uint16_t msh_glove[15] = {
    0xd54, 0xf54, 0xfa4, 0xfc4, 0xff7, 0xdf4, 0x9f4, 0x4d4, 0xaff, 0x5cf, 0x49f, 0xdbf, 0xc8f, 0xd7d, 0xfff
};
static const uint16_t msh_body[15] = {
    0x111, 0xacf, 0x89f, 0x67e, 0x45b, 0x008, 0xdaf, 0xb7e, 0x84c, 0xfc6, 0xfa5, 0xf70, 0xe50, 0xb00, 0xfff
};

static void msh_colors(uint8_t* pic, int kind) {
    uint8_t near[15];
    int i, k, c;
    for (i = 0; i < 15; i++) {
        int best = 0x7fffffff;
        for (k = 0; k < 15; k++) {
            int far = 0;
            for (c = 0; c < 12; c += 4) {
                int d = (msh_glove[i] >> c & 15) - (msh_body[k] >> c & 15);
                far += d * d;
            }
            if (far < best) {
                best = far;
                near[i] = (uint8_t)k;
            }
        }
    }
    for (i = 0; i < MSH_W * MSH_H; i++) {
        if (pic[i] == 0xff) {
            continue;
        }
        if (pic[i] >> 4 == 1) {
            pic[i] = near[pic[i] & 15];
        } else if (pic[i] >> 4 == 2 && kind >= MSH_FLAME) {
            pic[i] += 0x10;
        }
    }
}

static int msh_load(void) {
    static const char* const parts[4] = { "msh.14m", "msh.16m", "msh.18m", "msh.20m" };
    NAOMI_ZIP* z = extra_rom_open(EXTRA_MSH);
    uint8_t *code, *rom, *all, *pic;
    int i, ok = 0;
    if (z == NULL) {
        return 0;
    }
    code = malloc(PRG_PART * 2);
    rom = malloc(GFX_SIZE);
    all = malloc(GFX_BANK * 4);
    pic = malloc(MSH_W * MSH_H);
    if (code != NULL && rom != NULL && all != NULL && pic != NULL && naomi_zip_read(z, "msh.09a", code, PRG_PART, NULL)
        && naomi_zip_read(z, "msh.10b", code + PRG_PART, PRG_PART, NULL)) {
        swap_bytes(code, PRG_PART * 2);
        prg = code;
        prg_top = MSH_PRG;
        prg_size = PRG_PART * 2;
        ok = gfx_read(z, parts, 1, rom, all);
        gfx_now = all;
        for (i = 0; i < MSH_SPRITES && ok; i++) {
            ok = be16(msh_src[i].at) == 2;
            if (ok) {
                memset(pic, 0xff, MSH_W * MSH_H);
                vsf_put(msh_src[i].at, pic, MSH_X, MSH_Y, MSH_W, MSH_H);
                msh_colors(pic, msh_src[i].kind);
                ok = (msh_made[i] = parts_make(pic, MSH_X, MSH_Y, MSH_W, MSH_H, 0, 4)) != NULL;
                if (ok && msh_made[i][0] > sfa3_room(MSH_TOP + i)) {
                    host_log("msh.zip: drawing %d has %d tiles", i, msh_made[i][0]);
                }
            }
        }
    }
    free(code);
    free(rom);
    free(all);
    free(pic);
    prg = gfx_now = NULL;
    naomi_zip_close(z);
    host_log(ok ? "msh.zip: the drawings of Thanos's rocks, fire and Time Gem" : "msh.zip: not the set the mod knows");
    return ok;
}

/* Felicia's moves of Vampire Savior's that this game left out (PL20_SPR_* in pl20_def.h), from that game's vsav.zip:
   Hissing Charge (4 drawings), the head ride (5) and Toy Touch (8). Her pens are that game's, so this game's palette of
   hers colours them. Without the zip she crouches instead */
#define VSV_TOP 0x7500
#define VSV_PRG 0x180000            /* vm3.06a, 07b and 08a in its program */
#define VSV_OWN 135                 /* her crouch */
#define VSV_X -192                  /* the pictures' left top and size */
#define VSV_Y -192
#define VSV_W 384
#define VSV_H 224
static const uint32_t vsv_src[] = {
    0x1c33e0, 0x1c340a, 0x1c3428, 0x1c3446,
    0x1c3474, 0x1c349a, 0x1c34c8, 0x1c34f6, 0x1c3520,
    0x1c32f2, 0x1c3314, 0x1c333e, 0x1c335c, 0x1c337a, 0x1c3390, 0x1c33b6, 0x1bd4bc, 0x1bd486,
};
#define VSV_SPRITES ((int)(sizeof vsv_src / sizeof vsv_src[0]))
static uint16_t* vsv_made[VSV_SPRITES];
static int vsv_state;

/* a record there: 2, a number, the pieces less one, where their places are, then each one's tile and attributes; the
   places are x and y from the anchor */
static void vsv_put(uint32_t at, uint8_t* pic) {
    int n = be16(at + 4) + 1, i, tx, ty;
    uint32_t pos = be32(at + 6);
    if (n < 1 || n > 200) {
        return;
    }
    for (i = n - 1; i >= 0; i--) {
        int left = be16(pos + 4 * (uint32_t)i), top = be16(pos + 4 * (uint32_t)i + 2);
        int code = be16(at + 10 + 4 * (uint32_t)i) & 0xffff, attr = be16(at + 12 + 4 * (uint32_t)i) & 0xffff;
        int nx = (attr >> 8 & 15) + 1, ny = (attr >> 12) + 1;
        for (ty = 0; ty < ny * 16; ty++) {
            for (tx = 0; tx < nx * 16; tx++) {
                int tile = (code & ~15) + ((code + (tx >> 4)) & 15) + 16 * (ty >> 4), bit = 7 - (tx & 7), v, x, y;
                const uint8_t* t = gfx_now + (uint32_t)(tile & 0xffff) * 128 + (ty & 15) * 8 + ((tx & 8) ? 4 : 0);
                v = (t[0] >> bit & 1) | (t[1] >> bit & 1) << 1 | (t[2] >> bit & 1) << 2 | (t[3] >> bit & 1) << 3;
                if (v == CLEAR) {
                    continue;
                }
                x = left + (attr & 0x20 ? nx * 16 - 1 - tx : tx) - VSV_X;
                y = top + (attr & 0x40 ? ny * 16 - 1 - ty : ty) - VSV_Y;
                if (x >= 0 && x < VSV_W && y >= 0 && y < VSV_H) {
                    pic[y * VSV_W + x] = (uint8_t)v;
                }
            }
        }
    }
}

static int vsv_load(void) {
    static const char* const parts[4] = { "vm3.14m", "vm3.16m", "vm3.18m", "vm3.20m" };
    NAOMI_ZIP* z = extra_rom_open(EXTRA_VSAV);
    uint8_t *code, *rom, *all, *pic;
    int i, ok = 0;
    if (z == NULL) {
        return 0;
    }
    code = malloc(PRG_PART * 3);
    rom = malloc(GFX_SIZE);
    all = malloc(GFX_BANK * 4);
    pic = malloc(VSV_W * VSV_H);
    if (code != NULL && rom != NULL && all != NULL && pic != NULL && naomi_zip_read(z, "vm3.06a", code, PRG_PART, NULL)
        && naomi_zip_read(z, "vm3.07b", code + PRG_PART, PRG_PART, NULL)
        && naomi_zip_read(z, "vm3.08a", code + PRG_PART * 2, PRG_PART, NULL)) {
        swap_bytes(code, PRG_PART * 3);
        prg = code;
        prg_top = VSV_PRG;
        prg_size = PRG_PART * 3;
        ok = gfx_read(z, parts, 0, rom, all);
        gfx_now = all;
        for (i = 0; i < VSV_SPRITES && ok; i++) {
            ok = be16(vsv_src[i]) == 2;
            if (ok) {
                memset(pic, 0xff, VSV_W * VSV_H);
                vsv_put(vsv_src[i], pic);
                ok = (vsv_made[i] = parts_make(pic, VSV_X, VSV_Y, VSV_W, VSV_H, 0, 1)) != NULL;
                if (ok && vsv_made[i][0] > sfa3_room(VSV_TOP + i)) {
                    host_log("vsav.zip: drawing %d has %d tiles", i, vsv_made[i][0]);
                }
            }
        }
    }
    free(code);
    free(rom);
    free(all);
    free(pic);
    prg = gfx_now = NULL;
    naomi_zip_close(z);
    host_log(ok ? "vsav.zip: Felicia's drawings" : "vsav.zip: not the set the mod knows");
    return ok;
}

/* joseph's drawings for the medium moves (art_data.h): the player's own drawing with the pixels they changed, or a
   whole new small one (the sight line, the muzzle flash). Made at the first use */
#include "art_data.h"

#define ART_TOP 0x7400
#define ART_SPRITES ((int)(sizeof art_src / sizeof art_src[0]))

static uint16_t* art_made[ART_SPRITES];

/* the game's own unpacking of a cell (pl_char.c's lz_unpack) */
static void art_unpack(const uint8_t* src, int size, uint8_t* dst) {
    uint8_t* to = dst;
    int flag = 0, bit = 0;
    while (to < dst + size) {
        if (!bit) {
            flag = *src++;
            bit = 0x80;
        }
        if (flag & bit) {
            int c = *src++, n = (c & 15) + 2;
            const uint8_t* p = to - (c >> 4) - 1;
            while (n--) {
                *to = p < dst ? 0 : *p;
                to++, p++;
            }
        } else {
            *to++ = *src++;
        }
        bit >>= 1;
    }
}

static void art_base(uint8_t* pic, int i, const uint8_t* spr_adrs, const uint8_t* cell_adrs) {
    const uint8_t* p = spr_adrs + ((const int32_t*)spr_adrs)[art_src[i].base];
    static uint8_t buf[0x20000];
    int cnt = p[0] | p[1] << 8, n, ox = 0, oy = 0;
    for (n = 0, p += 2; n < cnt; n++, p += 8) {
        int attr = p[4] | p[5] << 8, no = p[6] | p[7] << 8, x, y, dw, dh, tw, th, q;
        const uint8_t* c = cell_adrs + ((const int32_t*)cell_adrs)[no];
        ox -= (int16_t)(p[0] | p[1] << 8);
        oy -= (int16_t)(p[2] | p[3] << 8);
        dw = c[0] * 8, dh = c[1] * 8, tw = c[2] * 8, th = c[3] * 8;
        if (tw == 0 || th == 0 || tw * th / 2 > (int)sizeof buf - 32) {
            continue;
        }
        art_unpack(c + 4, tw * th / 2, buf);
        q = tw < th ? tw : th;
        for (y = 0; y < th; y++) {
            for (x = 0; x < tw; x++) {
                int k, r = 0, v, cx = x, cy = th - 1 - y, px, py;
                for (k = 0; k < 7; k++) {
                    r |= ((y % q) >> k & 1) << (2 * k) | ((x % q) >> k & 1) << (2 * k + 1);
                }
                r += (tw <= th ? y / q : x / q) * q * q;
                v = buf[r >> 1] >> (r & 1 ? 4 : 0) & 15;
                if (!v || cx >= dw || cy >= dh) {
                    continue;
                }
                px = ox + (attr & 0x8000 ? dw - 1 - cx : cx) - art_src[i].x;
                py = oy + (attr & 0x4000 ? dh - 1 - cy : cy) - art_src[i].y;
                if (px >= 0 && px < art_src[i].w && py >= 0 && py < art_src[i].h && pic[py * art_src[i].w + px] == 0xff) {
                    pic[py * art_src[i].w + px] = (uint8_t)(((attr & 0x3ff) >> 4) * 16 + v - 1);
                }
            }
        }
    }
}

/* from sprite.c: the parts of the drawing no; NULL if it isn't one of these */
void* art_sprite(int no, const uint8_t* spr_adrs, const uint8_t* cell_adrs) {
    static uint16_t none[1];
    uint8_t* pic;
    int i = no - ART_TOP, k, w, h;
    if (i < 0 || i >= ART_SPRITES) {
        return NULL;
    }
    if (art_made[i] == NULL) {
        w = art_src[i].w, h = art_src[i].h;
        pic = malloc((size_t)w * h);
        if (pic == NULL) {
            return none;
        }
        memset(pic, 0xff, (size_t)w * h);
        if (art_src[i].base >= 0) {
            art_base(pic, i, spr_adrs, cell_adrs);
        }
        for (k = 0; k < art_src[i].n; k++) {
            const ART_PIX* a = &art_src[i].pix[k];
            int x = a->x - art_src[i].x, y = a->y - art_src[i].y;
            if (x >= 0 && x < w && y >= 0 && y < h) {
                pic[y * w + x] = a->v;
            }
        }
        art_made[i] = parts_make(pic, art_src[i].x, art_src[i].y, w, h, 0, 8);
        free(pic);
    }
    return art_made[i] != NULL ? art_made[i] : none;
}

/* Sentinel's drawings of X-Men: Children of the Atom that this game left out (mod_moves.c's sen_set), from xmcota.zip:
   its program (eight parts, all of it) for the records, and the first half of its first four graphics ROMs. Its palette
   lines 12 to 15 are this game's 0 to 3 of his. Without the zip, this game's nearest drawing; the tiles kept are the same
   either way, so netplay's two sides draw alike */
#define COTA_TOP 0x7600
#include "cota_sen.h"
static uint16_t* cota_made[COTA_SEN_SPRITES];
static int cota_state;
/* Build 16: Sentinel's cells, numbered from 0 in a list of their own (sfa3_cota_cell): his 593 drawings make some 16,600
   cells, more than the 16,384 numbers from CELL_TOP that every other game's drawings and the custom art share, which
   they had used up at start-up (sfa3_cota_ok), so the others' drawings came out empty */
static uint8_t* cota_cells;
static int cota_cell_count, cota_cell_room;

static int cota_load(void) {
    static const char* const parts[4] = { "xmn.13m", "xmn.15m", "xmn.17m", "xmn.19m" };
    static const char* const code_parts[8] = { "xmne.03f", "xmne.04f", "xmne.05b", "xmn.06a", "xmn.07a", "xmn.08a", "xmn.09a", "xmne.10b" };
    NAOMI_ZIP* z = extra_rom_open(EXTRA_COTA);
    uint8_t *code, *rom, *all, *pic = NULL;
    int i, ok = 0, most = 0;
    if (z == NULL) {
        return 0;
    }
    for (i = 0; i < COTA_SEN_SPRITES; i++) {
        most = cota_sen_src[i].w * cota_sen_src[i].h > most ? cota_sen_src[i].w * cota_sen_src[i].h : most;
    }
    code = malloc(PRG_PART * 8);
    rom = malloc(GFX_SIZE);
    all = malloc(GFX_BANK * 4);
    pic = malloc((size_t)most);
    if (code != NULL && rom != NULL && all != NULL && pic != NULL) {
        ok = 1;
        for (i = 0; i < 8 && ok; i++) {
            ok = naomi_zip_read(z, code_parts[i], code + PRG_PART * i, PRG_PART, NULL);
        }
    }
    {   /* his own cells (a new try starts them again) */
        free(cota_cells);
        cota_cells = NULL;
        cota_cell_count = cota_cell_room = 0;
    }
    uint8_t* keep_cells = cells;
    int keep_count = cell_count, keep_room = cell_room;
    cells = NULL;
    cell_count = cell_room = 0;
    cell_base = 0;
    if (ok) {
        swap_bytes(code, PRG_PART * 8);
        prg = code;
        prg_top = 0;
        prg_size = PRG_PART * 8;
        ok = gfx_read(z, parts, 0, rom, all);
        gfx_now = all;
        vsf_cota = 1;
        if (ok) {   /* the program the records were taken from (a record's type 4 is drawn as the others, so isn't a test) */
            uint32_t sum = 0;
            for (i = 0; i < COTA_SEN_SPRITES; i++) {
                int k;
                for (k = 0; k < 10; k += 2) {
                    sum += (uint32_t)(be16(cota_sen_src[i].at + (uint32_t)k) & 0xffff);
                }
            }
            ok = sum == COTA_SEN_SUM;
            if (!ok) {
                host_log("xmcota.zip: Sentinel's records differ (%08x)", (unsigned)sum);
            }
        }
        for (i = 0; i < COTA_SEN_SPRITES && ok; i++) {
            const uint32_t at = cota_sen_src[i].at;
            int w = cota_sen_src[i].w, h = cota_sen_src[i].h;
            {
                memset(pic, 0xff, (size_t)w * h);
                vsf_sen = 1;
                vsf_fy = cota_sen_src[i].fy;
                vsf_put(at, pic, cota_sen_src[i].x, cota_sen_src[i].y, w, h);
                vsf_sen = vsf_fy = 0;
                ok = (cota_made[i] = parts_make(pic, cota_sen_src[i].x, cota_sen_src[i].y, w, h, 0, 4)) != NULL;
                if (ok && cota_made[i][0] > cota_sen_src[i].room) {
                    host_log("xmcota.zip: Sentinel's drawing %d has %d tiles", i, cota_made[i][0]);
                }
            }
        }
    }
    cota_cells = cells;
    cota_cell_count = cell_count;
    cota_cell_room = cell_room;
    cells = keep_cells;
    cell_count = keep_count;
    cell_room = keep_room;
    cell_base = CELL_TOP;
    if (!ok) {
        for (i = 0; i < COTA_SEN_SPRITES; i++) {
            free(cota_made[i]);
            cota_made[i] = NULL;
        }
        free(cota_cells);
        cota_cells = NULL;
        cota_cell_count = cota_cell_room = 0;
    }
    free(code);
    free(rom);
    free(all);
    free(pic);
    prg = gfx_now = NULL;
    prg_top = PRG_TOP;
    prg_size = PRG_SIZE;
    vsf_cota = 0;
    naomi_zip_close(z);
    host_log(ok ? "xmcota.zip: Sentinel's drawings of X-Men: Children of the Atom" : "xmcota.zip: not the set the mod knows");
    return ok;
}

/* from sprite.c: the parts of the sprite no, of a player whose own are at spr_adrs; NULL if it isn't one of these */
void* sfa3_sprite(int no, void* spr_adrs) {
    static uint16_t none[1];
    if (no >= COTA_TOP && no < COTA_TOP + COTA_SEN_SPRITES) {
        no -= COTA_TOP;
        if (cota_state == 0) {
            cota_state = cota_load() ? 1 : 2;
        }
        if (cota_state == 1) return (void*)cota_made[no];
        if (cota_sen_src[no].own == 0x7fff || cota_sen_src[no].own & OWN_SET) {
            return (void*)none;     /* an effect's: drawn out of its own set (sfa3_own_set) or not at all */
        }
        return (uint8_t*)spr_adrs + ((const int32_t*)spr_adrs)[cota_sen_src[no].own];
    }
    if (no >= VSV_TOP && no < VSV_TOP + VSV_SPRITES) {
        if (vsv_state == 0) {
            vsv_state = vsv_load() ? 1 : 2;
        }
        return vsv_state == 1 ? (void*)vsv_made[no - VSV_TOP] : (uint8_t*)spr_adrs + ((const int32_t*)spr_adrs)[VSV_OWN];
    }
    if (no >= MSH_TOP && no < MSH_TOP + MSH_SPRITES) {
        no -= MSH_TOP;
        if (msh_state == 0) {
            msh_state = msh_load() ? 1 : 2;
        }
        return msh_state == 1 ? (void*)msh_made[no] : (uint8_t*)spr_adrs + ((const int32_t*)spr_adrs)[msh_src[no].own];
    }
    if (no >= XSF_TOP && no < XSF_TOP + XSF_SPRITES) {
        no -= XSF_TOP;
        if (xsf_state == 0) {
            xsf_state = xsf_load() ? 1 : 2;
        }
        return xsf_state == 1 ? (void*)xsf_made[no] : (uint8_t*)spr_adrs + ((const int32_t*)spr_adrs)[xsf_src[no].own];
    }
    if (no >= VSF_TOP && no < INF_TOP + INF_SPRITES) {
        if (vsf_state == 0) {
            vsf_state = vsf_load() ? 1 : 2;
        }
        if (no == DIVE_NO) {
            return dive_made != NULL ? (void*)dive_made : (uint8_t*)spr_adrs + ((const int32_t*)spr_adrs)[DIVE_OWN];
        }
        if (no >= INF_TOP) {
            no -= INF_TOP;
            if (vsf_state == 1) {
                return inf_made[no];
            }
            return inf_src[no].own & OWN_SET ? (void*)none : (uint8_t*)spr_adrs + ((const int32_t*)spr_adrs)[inf_src[no].own];
        }
        return vsf_state == 1 ? vsf_made[no - VSF_TOP] : none;
    }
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

/* the game's own drawing out of its loaded set to show in place of the sprite no; 0 for none */
/* whether Sentinel's drawings can be made: the whole of xmcota.zip's parts read (start.c's ultimate_needs) */
int sfa3_cota_ok(void) {
    if (cota_state != 1) {  /* tried again at each look (a game's start), so a zip put in meanwhile counts */
        cota_state = cota_load() ? 1 : 2;
    }
    return cota_state == 1;
}

int sfa3_own_set(int no) {
    int own;
    if (no >= COTA_TOP && no < COTA_TOP + COTA_SEN_SPRITES) {   /* Sentinel's effects without the zip */
        own = cota_sen_src[no - COTA_TOP].own;
        return cota_state == 2 && own != 0x7fff && own & OWN_SET ? own : 0;
    }
    if (no < INF_TOP || no >= INF_TOP + INF_SPRITES || vsf_state != 2) {
        return 0;
    }
    own = inf_src[no - INF_TOP].own;
    return own & OWN_SET ? own : 0;
}

/* Build 16: a cell of the sprite spr's, when it is one of Sentinel's made drawings (their own list); NULL otherwise */
void* sfa3_cota_cell(int spr, int no) {
    if (spr < COTA_TOP || spr >= COTA_TOP + COTA_SEN_SPRITES || cota_state != 1) {
        return NULL;
    }
    return no >= 0 && no < cota_cell_count ? cota_cells + (size_t)no * CELL_SIZE : NULL;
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
    if (no >= COTA_TOP) {           /* Sentinel's */
        return no < COTA_TOP + COTA_SEN_SPRITES ? cota_sen_src[no - COTA_TOP].room : 0;
    }
    if (no >= 0x7500) {             /* Felicia's (VSV_TOP) */
        return 96;
    }
    if (no >= ART_TOP) {
        return no < ART_TOP + ART_SPRITES ? art_src[no - ART_TOP].room : 0;
    }
    if (no >= MSH_TOP) {            /* Thanos's, by kind */
        static const uint8_t room[] = { 64, 80, 40, 12, 12, 40 };
        return no < MSH_TOP + MSH_SPRITES ? room[msh_src[no - MSH_TOP].kind] : 0;
    }
    if (no >= 0x7200) {             /* Juggernaut's hand and cracks */
        return no == 0x7200 ? 96 : 32;
    }
    if (no >= INF_TOP) {            /* as few as will do: a frame has 384, and up to 32 of the pieces */
        no -= INF_TOP;
        return no == 0 ? 96 : no < 18 ? 32 : no < 28 ? 16 : no < 29 ? 8 : no < 37 ? 3 : no < 38 ? 6 : no < 44 ? 34 : 12;
    }
    if (no >= VSF_TOP) {
        return no == VSF_TOP || no == DIVE_NO ? 48 : 80;
    }
    no -= SPR_TOP;
    if (no >= FIRE_TOP && no < FIRE_TOP + FIRE_SPRITES) {
        return 80;
    }
    return no >= OTO_TOP ? 48 : no < 17 ? 32 : no < 25 ? 104 : 176;
}
