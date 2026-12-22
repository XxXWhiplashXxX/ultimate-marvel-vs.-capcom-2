/* Mediums mod: moves that the game has, but with something of theirs left out. A character's animations and attack rows
   come from the player's own disc or ROM, so what's missing is put in after they are loaded (mod_moves_set).

   Chun-Li's Shichisei Ranka, her air hyper in Marvel vs. Capcom: this game still has its routines (s_pl1b.c), its
   effects (shl1b_00.c), its boxes and every picture, but its animations are a stand-in, the attack row of its dash is
   empty and nothing looks for its command. The timings and the row are as that game has them.

   The medium versions of her specials: that game has three strengths of each, and this one keeps two. Their timings and
   attack rows are that game's; her pictures are the light's and heavy's. s_pl1b.c plays them (chun_med).

   The damage and knockback of all her attacks but the launcher, and her commands (s_pl1b.c). */
#include "player.h"
#include "pl_data.h"
#include "pl1b_def.h"
#include "pl03_def.h"
#include "hit_equ.h"
#include "char_tbl.h"

#define NEXT( n )	( n )	/* after a last frame: the place in this list that the animation goes on from */

static const Sint32 chun_char[] = {
	/* Char_Super 11: shichisei_init, the pose and the dash */
	CG_FRAME( 0, 0, 2, 0, 199, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0, 58 ),
	CG_FRAME( 0, 0, 4, 0, 199, 0x80, 0x20, ATK, 0x00, 0x14, 0, 0, 0, 0, 58 ),
	CG_FRAME( 0, 0, 2, 0, 200, 0x80, 0x20, ATK, 0x00, 0x14, 0, 0, 0, 0, 58 ),
	CG_FRAME( 0, 0, 12, 0, 193, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0, 58 ),
	CG_FRAME( 0, 1, 1, 0, 193, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0, 58 ),
	CG_FRAME( 0, 0, 4, 0, 135, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0, 105 ),
	CG_FRAME( 0, 0, 4, END_OF_DATA, 136, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0, 105 ),
	NEXT( 25 ),
	/* Char_Super 12 */
	CG_FRAME( 0, 0, 2, 0, 199, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0, 58 ),
	CG_FRAME( 0, 0, 4, 0, 199, 0x80, 0x20, ATK, 0x00, 0x14, 0, 0, 0, 0, 58 ),
	CG_FRAME( 0, 0, 2, 0, 200, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0, 58 ),
	CG_FRAME( 0, 0, 19, END_OF_DATA, 193, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0, 58 ),
	NEXT( 20 ),
	/* Char_Super 13: shichisei_dash, off the opponent when the catch fails */
	CG_FRAME( 0, 0, 4, 0, 48, 0x80, 0x00, ATE, 0x00, 0, 0, 0, 0, 0, 96 ),
	CG_FRAME( 0, 0, 4, 0, 65, 0x80, 0x20, ATE, 0x00, 0, 0, 0, 0, 0, 96 ),
	CG_FRAME( 0, 0, 4, 0, 64, 0x80, 0x20, ATE, 0x00, 0, 0, 0, 0, 0, 96 ),
	CG_FRAME( 0, 0, 4, 0, 63, 0x80, 0x20, ATE, 0x00, 0, 0, 0, 0, 0, 96 ),
	CG_FRAME( 0, 0, 4, 0, 62, 0x80, 0x20, ATE, 0x00, 0, 0, 0, 0, 0, 96 ),
	CG_FRAME( 0, 0, 4, 0, 61, 0x80, 0x20, ATE, 0x00, 0, 0, 0, 0, 0, 96 ),
	CG_FRAME( 0, 0, 4, 0, 60, 0x80, 0x20, ATE, 0x00, 0, 0, 0, 0, 0, 96 ),
	CG_FRAME( 0, 0, 4, 0, 59, 0x80, 0x20, ATE, 0x00, 0, 0, 0, 0, 0, 96 ),
	CG_FRAME( 0, 0, 4, 0, 54, 0x80, 0x20, ATE, 0x00, 0, 0, 0, 0, 0, 3 ),
	CG_FRAME( 0, 0, 4, END_OF_DATA, 125, 0x80, 0x20, ATE, 0x00, 0, 0, 0, 0, 0, 3 ),
	NEXT( 97 ),
	/* Char_Super 14: shichisei_catch */
	CG_FRAME( 0, 0, 4, END_OF_DATA, 198, 0x80, 0x20, 0, 0x00, 0, 0, 0, 0, 0x9, 0 ),
	NEXT( 108 ),
	/* Char_Super 15: shichisei_end, the landing */
	CG_FRAME( 0, 0, 4, 0, 66, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 2 ),
	CG_FRAME( 0, 0, 4, 0, 67, 0x80, 0x40, 0, 0x00, 0, 0, 0, 0, 0, 2 ),
	CG_FRAME( 0, 0, 4, END_OF_DATA, 68, 0x80, 0x40, 0, 0x00, 0, 0, 0, 0, 0, 2 ),
	NEXT( 114 ),
	/* Char_Effect 9: shl1b_00_9_init, a picture of the flurry */
	CG_FRAME( 0, 0, 1, 0, 433, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 1, 0, 434, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 1, 0, 435, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 1, 0, 436, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 1, END_OF_DATA, 437, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	NEXT( 130 ),
	/* Char_Effect 10: shl1b_00_9_init, a picture of the flurry */
	CG_FRAME( 0, 0, 1, 0, 434, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 1, 0, 435, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 1, 0, 436, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 1, END_OF_DATA, 437, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	NEXT( 130 ),
	/* Char_Effect 11: shl1b_00_9_init, a picture of the flurry */
	CG_FRAME( 0, 0, 1, 0, 435, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 1, 0, 436, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 1, END_OF_DATA, 437, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	NEXT( 130 ),
	/* Char_Effect 12: shl1b_00_9_init, a picture of the flurry */
	CG_FRAME( 0, 0, 1, 0, 436, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 1, END_OF_DATA, 437, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	NEXT( 130 ),
	/* Char_Effect 13: shl1b_00_9_init, a picture of the flurry */
	CG_FRAME( 0, 0, 1, END_OF_DATA, 437, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	NEXT( 130 ),
	/* Char_Effect 14: shl1b_00_10_init, a picture of the flurry */
	CG_FRAME( 0, 0, 2, 0, 438, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 2, 0, 439, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 3, 0, 440, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 4, 0, 441, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 4, 0, 442, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 2, 0, 443, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 96, 0, -1, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 1, 0, 438, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 1, 0, 439, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 2, 0, 440, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 2, 0, 444, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 3, END_OF_DATA, 442, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	NEXT( 245 ),
	/* Char_Effect 15: shl1b_00_10_init, a picture of the flurry */
	CG_FRAME( 0, 0, 2, 0, 444, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 2, 0, 445, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 3, 0, 446, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 4, 0, 447, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 4, 0, 448, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 4, 0, 449, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 2, 0, 450, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 96, 0, -1, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 1, 0, 438, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 1, 0, 439, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 2, 0, 440, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 3, 0, 444, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 2, 0, 442, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 1, 0, 444, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 1, 0, 445, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 2, 0, 446, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 3, 0, 444, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 2, END_OF_DATA, 442, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	NEXT( 311 ),
	/* Char_Effect 16: shl1b_00_10_init, a picture of the flurry */
	CG_FRAME( 0, 0, 2, 0, 451, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 2, 0, 452, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 3, 0, 453, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 3, 0, 454, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 4, 0, 455, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 4, 0, 456, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 4, 0, 457, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 4, 0, 458, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 96, 0, -1, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 1, 0, 444, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 1, 0, 445, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 2, 0, 446, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 3, 0, 444, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 2, 0, 442, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 1, 0, 451, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 1, 0, 452, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 2, 0, 453, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 3, 0, 451, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 3, 0, 444, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0, 2, END_OF_DATA, 442, 0x80, 0x00, 0, 0x00, 0, 0, 0, 0, 0, 0 ),
	NEXT( 407 ),
	/* Char_Special 2: Tenshoukyaku, medium */
	CG_FRAME( 0, 1, 2, 0, 66, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0, 3 ),
	CG_FRAME( 0, 0, 1, 0, 222, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0, 23 ),
	CG_FRAME( 0, 0, 2, 0, 222, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0, 24 ),
	CG_FRAME( 0, 0, 2, 0, 223, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0x0200, 23 ),
	CG_FRAME( 0x80, 6, 1, 0, 224, 0x80, 0x20, ATK, 0x00, 0x16 | CSE, 0, 0, 0, 0x0500, 25 ),
	CG_FRAME( 0, 0, 3, 0, 225, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0x0600, 25 ),
	CG_FRAME( 0, 0, 1, 0, 226, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0x0800, 25 ),
	CG_FRAME( 0, 0, 1, 0, 227, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0, 23 ),
	CG_FRAME( 0, 0, 2, 0, 228, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0x0a00, 23 ),
	CG_FRAME( 0x80, 6, 1, 0, 229, 0x80, 0x20, ATK, 0x00, 0x16 | CSE, 0, 0, 0, 0x0c00, 26 ),
	CG_FRAME( 0, 0, 3, 0, 230, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0x0e00, 26 ),
	CG_FRAME( 0, 0, 1, 0, 231, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0x1000, 26 ),
	CG_FRAME( 0, 0, 1, 0, 232, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0, 23 ),
	CG_FRAME( 0, 0, 2, 0, 223, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0x0200, 23 ),
	CG_FRAME( 0x80, 8, 1, 0, 224, 0x80, 0x20, ATK, 0x00, 0x16 | CSE, 0, 0, 0, 0x0400, 25 ),
	CG_FRAME( 0, 0, 6, 0, 225, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0x0600, 25 ),
	CG_FRAME( 0, 0, 1, 0, 226, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0x0800, 25 ),
	CG_FRAME( 0, 0, 1, 0, 227, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0, 23 ),
	CG_FRAME( 0, 0, 2, 0, 228, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0x0a00, 23 ),
	CG_FRAME( 0, 0, 3, 0, 232, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0xfe00, 23 ),
	CG_FRAME( 0, 0, 2, 0, 222, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0, 23 ),
	CG_FRAME( 0, 0, 4, END_OF_DATA, 48, 0x80, 0x20, ATE, 0x00, 0, 0, 0, 0, 0, 58 ),
	NEXT( 568 ),
	/* Char_Special 5: Sen'en Shuu, medium */
	CG_FRAME( 0, 0, 1, 0, 59, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0, 56 ),
	CG_FRAME( 0, 0, 1, 0, 60, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0, 56 ),
	CG_FRAME( 0, 0, 2, 0, 233, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0, 56 ),
	CG_FRAME( 0, 0, 2, 0, 234, 0x80, 0x0d, ATK, 0x00, 0, 0, 0, 0, 0, 56 ),
	CG_FRAME( 0, 0, 4, 0, 235, 0x80, 0x0d, ATK, 0x00, 0, 0, 0, 0, 0, 56 ),
	CG_FRAME( 0, -1, 8, 0, 236, 0x80, 0x0d, ATK, 0x00, 0, 0, 0, 0, 0, 27 ),
	CG_FRAME( 0, -1, 8, 0, 237, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0, 27 ),
	CG_FRAME( 0, -1, 4, 0, 238, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0, 27 ),
	CG_FRAME( -28, -1, 1, 0, 239, 0x80, 0x20, ATK, 0x01, 0x16 | CSE, 0, 0, 0, 0x0200, 28 ),
	CG_FRAME( 0, 0, 2, 0, 241, 0x80, 0x4b, ATK, 0x00, 0, 0, 0, 0, 0xfe00, 86 ),
	CG_FRAME( 0, 0, 10, 0, 241, 0x80, 0x4b, ATK, 0x00, 0, 0, 0, 0, 0xfe00, 87 ),
	CG_FRAME( 0, 0, 2, 0, 242, 0x80, 0x4b, ATE, 0x00, 0, 0, 0, 0, 0, 87 ),
	CG_FRAME( 0, 0, 3, 0, 243, 0x80, 0x4b, ATE, 0x00, 0, 0, 0, 0, 0, 87 ),
	CG_FRAME( 0, 0, 4, 0, 69, 0x80, 0x00, ATE, 0x00, 0, 0, 0, 0, 0, 56 ),
	CG_FRAME( 0, 0, 2, END_OF_DATA, 70, 0x80, 0x00, ATE, 0x00, 0, 0, 0, 0, 0, 56 ),
	NEXT( 574 ),
	/* its second part, where a hit jumps to: 28 words on from the kick's frame (cg_prm -28) */
	CG_FRAME( 0x80, -1, 1, 0, 240, 0x80, 0x20, ATK, 0x01, 0, 0, 0, 0, 0xfe00, 27 ),
	CG_FRAME( 0, -1, 1, 0, 240, 0x80, 0x20, ATK, 0x01, 0x03, 0, 0, 0, 0xfe00, 27 ),
	CG_FRAME( 0, 0, 2, 0, 241, 0x80, 0x4b, ATK, 0x00, 0, 0, 0, 0, 0, 86 ),
	CG_FRAME( 0, 0, 10, 0, 241, 0x80, 0x4b, ATK, 0x00, 0, 0, 0, 0, 0xfe00, 87 ),
	CG_FRAME( 0, 0, 2, 0, 242, 0x80, 0x4b, ATE, 0x00, 0, 0, 0, 0, 0, 87 ),
	CG_FRAME( 0, 0, 3, 0, 243, 0x80, 0x4b, ATE, 0x00, 0, 0, 0, 0, 0, 87 ),
	CG_FRAME( 0, 0, 4, 0, 69, 0x80, 0x00, ATE, 0x00, 0, 0, 0, 0, 0, 56 ),
	CG_FRAME( 0, 0, 2, END_OF_DATA, 70, 0x80, 0x00, ATE, 0x00, 0, 0, 0, 0, 0, 56 ),
	NEXT( 574 ),
	/* Char_Special 8: Hyakuretsukyaku, medium */
	CG_FRAME( 0, 0, 4, 0, 155, 0x80, 0x00, ATK, 0x00, 0, 0, 0, 0, 0, 56 ),
	CG_FRAME( 0, 0, 4, 0, 156, 0x80, 0x00, ATK, 0x00, 0, 0, 0, 0, 0, 56 ),
	CG_FRAME( 0, 2, 2, 0, 216, 0x80, 0x00, ATK, 0x00, 0x05, 0, 0, 0, 0x0200, 41 ),
	CG_FRAME( 0, 4, 2, 0, 217, 0x80, 0x00, ATK, 0x00, 0, 0, 0, 0, 0x0600, 92 ),
	CG_FRAME( 0, 6, 2, 0, 218, 0x80, 0x00, ATK, 0x00, 0, 0, 0, 0, 0x0800, 42 ),
	CG_FRAME( 0, 8, 2, 0, 219, 0x80, 0x00, ATK, 0x00, 0, 0, 0, 0, 0x0b00, 92 ),
	CG_FRAME( 0, 10, 2, 0, 220, 0x80, 0x00, ATK, 0x00, 0x05, 0, 0, 0, 0x0c00, 43 ),
	CG_FRAME( 0, 12, 2, 0, 219, 0x80, 0x00, ATK, 0x00, 0, 0, 0, 0, 0x0e00, 92 ),
	CG_FRAME( 0, 14, 2, 0, 221, 0x80, 0x00, ATK, 0x00, 0, 0, 0, 0, 0x1000, 44 ),
	CG_FRAME( 0, 16, 2, 0, 219, 0x80, 0x00, ATK, 0x00, 0, 0, 0, 0, 0x1300, 92 ),
	CG_FRAME( 0, 2, 2, END_OF_DATA, 216, 0x80, 0x00, ATK, 0x00, 0x05, 0, 0, 0, 0x0400, 41 ),
	NEXT( 706 ),
	/* Char_Special 11: its end */
	CG_FRAME( 0, 0, 2, 0, 156, 0x80, 0x00, ATE, 0x00, 0, 0, 0, 0, 0, 56 ),
	CG_FRAME( 0, 0, 1, 0, 129, 0x80, 0x00, ATE, 0x00, 0, 0, 0, 0, 0, 56 ),
	CG_FRAME( 0x80, 1, 1, 0, 130, 0x80, 0x00, ATE, 0x00, 0, 0, 0, 0, 0, 56 ),
	CG_FRAME( 0x80, 0, 1, 0, 131, 0x80, 0x00, ATE, 0x00, 0, 0, 0, 0, 0, 56 ),
	CG_FRAME( 0, 0, 14, 0, 132, 0x80, 0x00, ATE, 0x00, 0, 0, 0, 0, 0, 56 ),
	CG_FRAME( 0, 0, 4, END_OF_DATA, 155, 0x80, 0x00, ATE, 0x00, 0, 0, 0, 0, 0, 56 ),
	NEXT( 747 ),
	/* Char_Special 14: in the air, medium */
	CG_FRAME( 0, 0, 4, 0, 244, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0, 58 ),
	CG_FRAME( 0, 0, 4, 0, 245, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0, 58 ),
	CG_FRAME( 0, 2, 2, 0, 246, 0x80, 0x20, ATK, 0x00, 0x05, 0, 0, 0, 0x0200, 47 ),
	CG_FRAME( 0, 4, 2, 0, 247, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0x0600, 95 ),
	CG_FRAME( 0, 6, 2, 0, 248, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0x0800, 48 ),
	CG_FRAME( 0, 8, 2, 0, 249, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0x0b00, 95 ),
	CG_FRAME( 0, 10, 2, 0, 250, 0x80, 0x20, ATK, 0x00, 0x05, 0, 0, 0, 0x0c00, 49 ),
	CG_FRAME( 0, 12, 2, 0, 247, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0x0e00, 95 ),
	CG_FRAME( 0, 14, 2, 0, 251, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0x1000, 50 ),
	CG_FRAME( 0, 16, 2, 0, 249, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0x1300, 95 ),
	CG_FRAME( 0, 2, 2, END_OF_DATA, 246, 0x80, 0x20, ATK, 0x00, 0x05, 0, 0, 0, 0x0400, 47 ),
	NEXT( 793 ),
} ;
#define CHUN_CNT	( sizeof( chun_char ) / sizeof( chun_char[0] ) )

/* where each of them starts in the list, and the animation that it is */
static const struct {
	Sint16	at ;
	Uint8	group, no ;
} chun_tbl[] = {
	{ 0, Char_Super, 11 },
	{ 36, Char_Super, 12 },
	{ 57, Char_Super, 13 },
	{ 108, Char_Super, 14 },
	{ 114, Char_Super, 15 },
	{ 130, Char_Effect, 9 },
	{ 156, Char_Effect, 10 },
	{ 177, Char_Effect, 11 },
	{ 193, Char_Effect, 12 },
	{ 204, Char_Effect, 13 },
	{ 210, Char_Effect, 14 },
	{ 271, Char_Effect, 15 },
	{ 362, Char_Effect, 16 },
	{ 463, Char_Special, 2 },
	{ 574, Char_Special, 5 },
	{ 691, Char_Special, 8 },
	{ 747, Char_Special, 11 },
	{ 778, Char_Special, 14 },
} ;

static const HIT_DATA shichisei_hit =
	{ 16, 6 | NO_VEC, A_HYPER, K_L, 0, 1, 10, 0, 0x02, 8, 0x60, 3, SC300, 12, 0, 90, 113, 0, NO_WEIGHT | NO_COMBO | NO_KO, 1, 0, 0x21, 0, 0, 0, YK_GD060, { 0, 0 } } ;

/* her mediums' rows, 28 bytes each as HIT_DATA is */
static const struct {
	Uint8	no ;
	Uint8	row[28] ;
} chun_row[] = {
	{ 0x35, { 8, 0xc1, 0x10, 0x30, 0, 8, 0x1e, 0, 0x1e, 8, 0x80, 3, 0x0c, 0x0b, 3, 0x5a, 0x1c, 0x1d, 4, 1, 0, 0, 0, 0x28, 0, 5, 0, 0 } },	/* Tenshoukyaku */
	{ 0x36, { 8, 0xc1, 0x10, 0x30, 0, 12, 0x1e, 0, 0x1e, 12, 0x80, 3, 0x0c, 0x0c, 3, 0x5a, 0x1c, 0x1d, 4, 1, 0, 0, 0, 0x28, 0, 5, 0, 0 } },	/* its last kick */
	{ 0x3a, { 20, 2, 0x12, 0x20, 0, 10, 0x1e, 0, 0x14, 4, 0x80, 3, 0x0c, 0x0b, 0, 0x5a, 0x1f, 0x5a, 4, 1, 0, 0, 0, 0, 0, 6, 0, 0 } },	/* Sen'en Shuu */
	{ 0x4e, { 7, 1, 0x10, 0x10, 0, 6, 0x14, 0, 0x1a, 5, 0x80, 3, 4, 0x0b, 2, 0x0a, 0x2d, 0x2e, 4, 1, 0, 0, 0, 0x1e, 0, 6, 0, 0 } },	/* Hyakuretsukyaku */
	{ 0x54, { 6, 1, 0x10, 0x10, 0, 6, 0x14, 0, 0x1a, 5, 0x80, 3, 4, 0x0b, 2, 0x0a, 0x2d, 0x2e, 4, 1, 0, 0, 0, 0x1e, 0, 6, 0, 0 } },	/* in the air */
} ;

/* her attack rows with ULTIMATE on: the row, the byte of its HIT_DATA and the value. Each is the best of Marvel vs. Capcom,
   X-Men vs. Street Fighter and Marvel Super Heroes vs. Street Fighter: the most damage, the shortest hit stop, the longest
   guard stun and, but for knock-downs, the least knock-back. The hit stun, the launcher, the snapback and the tag kick
   stay this game's */
#define R_DAMAGE	0
#define R_TYPE	1
#define R_KIND	2	/* A_*: how it must be guarded, and the attack's class */
#define R_STUN	4
#define R_STOP	5
#define R_RECOV	6
#define R_DOWN	7
#define R_VECTOR	8
#define R_POWER	9
#define R_JUG	15
#define R_GUARD_TIME	20
#define R_METER	14	/* shc: the gauge it gives */
static const struct {
	Uint8	no, at, val ;
} chun_val[] = {
	{ 0x00, R_DAMAGE, 4 },	/* Standing LP: MvC1; MvC2 3 */
	{ 0x01, R_DAMAGE, 7 },	/* Standing MP: MSHvSF/MvC1; MvC2 6 */
	{ 0x01, R_STOP, 10 },	/* Standing MP: XvSF/MSHvSF; MvC2 11 */
	{ 0x02, R_DAMAGE, 13 },	/* Standing HP: MvC1; MvC2 12 */
	{ 0x02, R_STOP, 10 },	/* Standing HP: XvSF/MSHvSF; MvC2 12 */
	{ 0x03, R_DAMAGE, 4 },	/* Standing LK: MvC1; MvC2 3 */
	{ 0x03, R_POWER, 3 },	/* was 4 */
	{ 0x03, R_VECTOR, 0 },	/* standing LK and MK knock upward; was 24 */
	{ 0x04, R_DAMAGE, 8 },	/* Standing MK: MvC1; MvC2 6 */
	{ 0x04, R_STOP, 10 },	/* Standing MK: XvSF/MSHvSF; MvC2 11 */
	{ 0x04, R_VECTOR, 0 },	/* was 26 */
	{ 0x05, R_DAMAGE, 13 },	/* Standing HK: MSHvSF/MvC1; MvC2 12 */
	{ 0x05, R_STOP, 10 },	/* was 12 */
	{ 0x06, R_DAMAGE, 4 },	/* Crouching LP: MvC1; MvC2 3 */
	{ 0x07, R_DAMAGE, 7 },	/* Crouching MP: MSHvSF/MvC1; MvC2 6 */
	{ 0x07, R_STOP, 10 },	/* Crouching MP: XvSF/MSHvSF; MvC2 11 */
	{ 0x08, R_STOP, 10 },	/* Crouching HP: XvSF/MSHvSF; MvC2 12 */
	{ 0x09, R_DAMAGE, 4 },	/* Crouching LK: MvC1; MvC2 3 */
	{ 0x0a, R_DAMAGE, 9 },	/* Crouching MK: MvC1; MvC2 6 */
	{ 0x0a, R_DOWN, 9 },	/* was 0 */
	{ 0x0a, R_STOP, 10 },	/* Crouching MK: XvSF/MSHvSF; MvC2 11 */
	{ 0x0a, R_TYPE, 0 },	/* crouching MK doesn't knock down; was 4 */
	{ 0x0b, R_DAMAGE, 13 },	/* Crouching HK (sweep): MvC1; MvC2 12 */
	{ 0x0b, R_JUG, 100 },	/* was 90 */
	{ 0x0b, R_STOP, 10 },	/* Crouching HK (sweep): XvSF/MSHvSF; MvC2 12 */
	{ 0x0d, R_DAMAGE, 7 },	/* Jumping MP: MvC1; MvC2 6 */
	{ 0x0e, R_DAMAGE, 13 },	/* Jumping HP: MvC1; MvC2 12 */
	{ 0x0e, R_POWER, 8 },	/* Jumping HP: XvSF/MSHvSF; MvC2 12 */
	{ 0x0e, R_STOP, 10 },	/* Jumping HP: XvSF/MSHvSF; MvC2 12 */
	{ 0x0f, R_DAMAGE, 4 },	/* Jumping LK: MvC1; MvC2 3 */
	{ 0x10, R_DAMAGE, 8 },	/* Jumping MK: MvC1; MvC2 6 */
	{ 0x12, R_DAMAGE, 14 },	/* Down-back + HK, axe kick (Kaku Kyaku Raku): MvC1; MvC2 12 */
	{ 0x12, R_STOP, 10 },	/* Down-back + HK, axe kick (Kaku Kyaku Raku): XvSF/MSHvSF; MvC2 12 */
	{ 0x13, R_STOP, 10 },	/* Jumping down + HK, head stomp: XvSF/MSHvSF; MvC2 12 */
	{ 0x14, R_DAMAGE, 13 },	/* Forward + HK (Kaku Yoku Da). Air in MvC2, ground and mid in MvC1/MSHvSF: verify: MSHvSF/MvC1; MvC2 12 */
	{ 0x14, R_GUARD_TIME, 18 },	/* Forward + HK (Kaku Yoku Da). Air in MvC2, ground and mid in MvC1/MSHvSF: verify: MSHvSF/MvC1; MvC2 14 */
	{ 0x19, R_DAMAGE, 7 },	/* Jumping HK, first hit: MvC1; MvC2 6 */
	{ 0x19, R_GUARD_TIME, 18 },	/* Jumping HK, first hit: XvSF/MSHvSF; MvC2 14 */
	{ 0x19, R_STOP, 10 },	/* Jumping HK, first hit: XvSF/MSHvSF; MvC2 12 */
	{ 0x1a, R_DAMAGE, 13 },	/* Jumping HK, second hit (MvC2 uses this one): MSHvSF/MvC1; MvC2 8 */
	{ 0x20, R_DAMAGE, 22 },	/* Ground throw: XvSF; MvC2 16 */
	{ 0x20, R_STUN, 4 },	/* was 0 */
	{ 0x21, R_DAMAGE, 22 },	/* Air throw: XvSF; MvC2 16 */
	{ 0x21, R_STUN, 4 },	/* was 0 */
	{ 0x30, R_DAMAGE, 15 },	/* Kikouken, light: MvC1; MvC2 12 */
	{ 0x30, R_STOP, 4 },	/* Kikouken, light: XvSF/MSHvSF; MvC2 6 */
	{ 0x33, R_DAMAGE, 8 },	/* Tenshoukyaku light, kicks: XvSF/MvC1; MvC2 6 */
	{ 0x34, R_DAMAGE, 8 },	/* Tenshoukyaku light, last kick: XvSF/MSHvSF/MvC1; MvC2 7 */
	{ 0x34, R_STOP, 8 },	/* Tenshoukyaku light, last kick: XvSF/MSHvSF; MvC2 12 */
	{ 0x36, R_STOP, 8 },	/* Tenshoukyaku medium, last kick: XvSF/MSHvSF; MvC2 12 */
	{ 0x37, R_DAMAGE, 8 },	/* Tenshoukyaku heavy, kicks: XvSF/MvC1; MvC2 5 */
	{ 0x38, R_DAMAGE, 8 },	/* Tenshoukyaku heavy, last kick: XvSF/MSHvSF/MvC1; MvC2 5 */
	{ 0x38, R_STOP, 8 },	/* Tenshoukyaku heavy, last kick: XvSF/MSHvSF; MvC2 12 */
	{ 0x39, R_DAMAGE, 20 },	/* Sen'en Shuu light: MvC1; MvC2 16 */
	{ 0x3b, R_DAMAGE, 20 },	/* Sen'en Shuu heavy: MvC1; MvC2 16 */
	{ 0x3b, R_VECTOR, 28 },	/* was 26 */
	{ 0x3c, R_VECTOR, 28 },	/* was 26 */
	{ 0x3d, R_VECTOR, 28 },	/* was 26 */
	{ 0x3e, R_VECTOR, 28 },	/* was 26 */
	{ 0x40, R_DAMAGE, 8 },	/* Kikoushou, hits: XvSF; MvC2 4 */
	{ 0x41, R_DAMAGE, 28 },	/* Kikoushou, last hit: MvC1; MvC2 20 */
	{ 0x43, R_DAMAGE, 7 },	/* Senretsukyaku, kicks: XvSF; MvC2 4 */
	{ 0x43, R_POWER, 0 },	/* Senretsukyaku, kicks: XvSF/MSHvSF; MvC2 4 */
	{ 0x44, R_DAMAGE, 7 },	/* Senretsukyaku, low kicks: XvSF; MvC2 4 */
	{ 0x44, R_POWER, 0 },	/* Senretsukyaku, low kicks: XvSF/MSHvSF; MvC2 7 */
	{ 0x45, R_DAMAGE, 7 },	/* Senretsukyaku, kicks (mashing): XvSF; MvC2 4 */
	{ 0x46, R_GUARD_TIME, 16 },	/* Senretsu Kyaku's last kick; was 0 */
	{ 0x46, R_STOP, 12 },	/* Senretsukyaku, last kick: XvSF/MSHvSF; MvC2 16 */
	{ 0x4b, R_DAMAGE, 10 },	/* Hazan Tenshoukyaku, kicks: XvSF; MvC2 6 */
	{ 0x4b, R_POWER, 0 },	/* was 5 */
	{ 0x4b, R_TYPE, 1 },	/* Hazan Tenshoukyaku; was 65 */
	{ 0x4c, R_DAMAGE, 14 },	/* Hazan Tenshoukyaku, last kick: MvC1; MvC2 10 */
	{ 0x4c, R_STOP, 10 },	/* Hazan Tenshoukyaku, last kick: XvSF/MSHvSF; MvC2 12 */
	{ 0x4c, R_TYPE, 2 },	/* was 66 */
	{ 0x4d, R_JUG, 90 },	/* Hyakuretsukyaku; was 10 */
	{ 0x4e, R_JUG, 90 },	/* was 10 */
	{ 0x4f, R_JUG, 90 },	/* was 10 */
	{ 0x4f, R_VECTOR, 29 },	/* was 30 */
	{ 0x51, R_VECTOR, 30 },	/* was 29: the two are the other way round there */
	{ 0x53, R_JUG, 90 },	/* was 10 */
	{ 0x54, R_JUG, 90 },	/* was 10 */
	{ 0x55, R_JUG, 90 },	/* was 10 */
	{ 0x59, R_DAMAGE, 14 },	/* Forward + HP palm, part 3 (MvC2: the palm shot): MvC1; MvC2 12 */
	{ 0x59, R_JUG, 90 },	/* was 50 */
	{ 0x5a, R_DAMAGE, 12 },	/* Forward + HP palm, part 4: MSHvSF; MvC2 8 */
	{ 0x5a, R_JUG, 90 },	/* was 60 */
	{ 0x63, R_POWER, 0 },	/* was 10 */
	{ 0x63, R_TYPE, 1 },	/* Hazan Tenshoukyaku's first kicks; was 65 */
} ;


/* her animations' timings with ULTIMATE on: the shortest start-up (to the first frame that can hit) and recovery (after
   the last) of those games, her pictures and boxes staying this game's. Measured by the attack boxes (the ATK flag is on from the first frame,
   so start-ups were not cut before 2026-12-22). 0 leaves it as it is */
static const struct {
	Uint8	group, no, startup, recovery ;
} chun_time[] = {
	{ 7, 0, 0, 6 }, { 7, 1, 4, 10 }, { 7, 2, 0, 14 },	/* standing punches */
	{ 8, 0, 0, 6 }, { 8, 1, 0, 6 }, { 8, 2, 7, 8 },	/* standing kicks */
	{ 9, 0, 0, 4 }, { 9, 1, 0, 6 }, { 9, 2, 0, 8 },	/* crouching punches */
	{ 10, 0, 4, 6 }, { 10, 1, 0, 8 }, { 10, 2, 8, 0 },	/* crouching kicks */
	{ 11, 1, 0, 6 }, { 11, 2, 0, 12 },	/* jumping punches */
	{ 12, 0, 0, 4 }, { 12, 1, 0, 6 }, { 12, 2, 0, 4 },	/* jumping kicks */
	{ Char_Special, 1, 3, 0 }, { Char_Special, 2, 3, 0 }, { Char_Special, 3, 3, 0 },	/* Tenshoukyaku */
	{ Char_Special, 5, 0, 21 },	/* Sen'en Shuu, medium */
	{ Char_Super, 5, 20, 0 },	/* Senretsukyaku */
} ;

/*==============================================================*/
/*			Take frames off an animation's start-up or recovery	*/
/*			(by its attack boxes) until they are as long as		*/
/*			asked; again does nothing							*/
/*==============================================================*/
static void box_retime( PLAYER_WORK *pl_w, Uint8 *fr, int startup, int recovery )
{
	int n, k, t, first, last, cut ;
	FRAME_BOX *fb ;

	for( n = 0 ; n < 200 && !( fr[n * 20 + 3] & END_OF_DATA ) ; n ++ ) ;
	n ++ ;	/* the frames, to the last */
	first = last = -1 ;
	for( k = 0 ; k < n ; k ++ ){
		fb = &pl_w->frame_box_tbl[fr[k * 20 + 18] | fr[k * 20 + 19] << 8] ;
		if( fb->atck_box || fb->atck_box2 > 0 ){ if( first < 0 ) first = k ; last = k ; }
	}
	if( first < 0 ) return ;
	if( startup ){
		for( t = 0, k = 0 ; k < first ; k ++ ) t += fr[k * 20 + 2] ;
		cut = t + 1 - startup ;
		for( k = first - 1 ; k >= 0 && cut > 0 ; k -- ) while( cut > 0 && fr[k * 20 + 2] > 1 ){ fr[k * 20 + 2] -- ; cut -- ; }
	}
	if( recovery ){
		for( t = 0, k = last + 1 ; k < n ; k ++ ) t += fr[k * 20 + 2] ;
		cut = t - recovery ;
		for( k = n - 1 ; k > last && cut > 0 ; k -- ) while( cut > 0 && fr[k * 20 + 2] > 1 ){ fr[k * 20 + 2] -- ; cut -- ; }
	}
}

extern int mod_ultimate( int type ) ;	/* the port's (nl_am.c): F1's ULTIMATE */
extern void *memcpy( void *dst, const void *src, Uint32 n ) ;

static Sint32 chun_buff[8][CHUN_CNT] ;	/* a copy for each player work, as the places count from its data */

/*==============================================================*/
static void chun_set( PLAYER_WORK *pl_w, int no )
{
	Sint32 *buff = chun_buff[no & 7] ;
	Uint8 *top = ( Uint8 * )pl_w->char_adrs ;
	Uint32 *tbl ;
	unsigned i, n ;

	for( i = 0 ; i < CHUN_CNT ; i += 5 ){
		for( n = 0 ; n < 5 && i + n < CHUN_CNT ; n ++ ) buff[i + n] = chun_char[i + n] ;
		if( ( ( const Uint8 * )&chun_char[i] )[3] & 0x80 ){	/* its last frame: the word after it */
			buff[i + 5] = ( Sint32 )( ( Uint8 * )&buff[chun_char[i + 5]] - top ) ;
			i ++ ;
		}
	}
	for( i = 0 ; i < sizeof( chun_tbl ) / sizeof( chun_tbl[0] ) ; i ++ ){
		tbl = ( Uint32 * )( top + pl_w->char_ofs ) ;		/* the groups, then the group's animations */
		tbl = ( Uint32 * )( top + tbl[chun_tbl[i].group] ) ;
		tbl[chun_tbl[i].no] = ( Uint32 )( ( Uint8 * )&buff[chun_tbl[i].at] - top ) ;
	}
	pl_w->hit_data_tbl[pl1b_at_shichisei] = shichisei_hit ;
	for( i = 0 ; i < sizeof( chun_row ) / sizeof( chun_row[0] ) ; i ++ ) memcpy( &pl_w->hit_data_tbl[chun_row[i].no], chun_row[i].row, 28 ) ;
	if( !mod_ultimate( PL_CHUN_LI ) ) return ;
	for( i = 0 ; i < sizeof( chun_val ) / sizeof( chun_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[chun_val[i].no] )[chun_val[i].at] = chun_val[i].val ;
	for( i = 0 ; i < sizeof( chun_time ) / sizeof( chun_time[0] ) ; i ++ ){
		tbl = ( Uint32 * )( top + pl_w->char_ofs ) ;
		tbl = ( Uint32 * )( top + tbl[chun_time[i].group] ) ;
		box_retime( pl_w, top + tbl[chun_time[i].no], chun_time[i].startup, chun_time[i].recovery ) ;
	}
}

/****************************************************************/
/*			Wolverine											*/
/*			The medium specials are the first Marvel vs.		*/
/*			Capcom's, between the light and the heavy; the rows	*/
/*			0x50, 0x51, 0x3f, 0x40 and 0x5c that they use are	*/
/*			in this game, left over. The rest is that game's	*/
/*			where it was stronger. Air normals and the launcher	*/
/*			keep this game's knockback, and what this game made	*/
/*			stronger stays: standing HK, the launcher, the last	*/
/*			hit of Berserker Barrage X, the punch throw's		*/
/*			mashing, and the dive that has to be blocked		*/
/*			standing											*/
/****************************************************************/
static const Sint32 wolv_char[] = {
	/* Char_Special 7: the Tornado Claw's landing */
	CG_FRAME( 0, 0, 2, 0, 94, 0xb0, 0x00, ATE, 0x00, 0, 0, 0, 0, 0, 128 ),
	CG_FRAME( 0, 0, 3, 0, 95, 0xb0, 0x40, ATE, 0x00, 0, 0, 0, 0, 0, 128 ),
	CG_FRAME( 0, 0, 2, 0, 38, 0xb0, 0x40, ATE, 0x00, 0, 0, 0, 0, 0, 128 ),
	CG_FRAME( 0, 0, 2, 0, 96, 0xb0, 0x40, ATE, 0x00, 0, 0, 0, 0, 0, 128 ),
	CG_FRAME( 0, 0, 1, END_OF_DATA, 97, 0xb0, 0x00, ATE, 0x00, 0, 0, 0, 0, 0, 128 ),
	NEXT( 0 ),
	/* Char_Special 24: the Berserker Barrage */
	CG_FRAME( 0, 0, 7, 0, 375, 0x90, 0x00, ATK, 0x00, 0, 0, 0, 0, 0, 149 ),
	CG_FRAME( 0, 1, 4, END_OF_DATA, 73, 0x80, 0x00, ATK, 0x00, 0x15, 0, 0, 0, 0, 150 ),
	NEXT( 26 ),
	/* Char_Special 27: a slash */
	CG_FRAME( 0, 0, 3, 0, 368, 0xb0, 0x00, ATK, 0x00, 0, 0, 0, 0, 0, 152 ),
	CG_FRAME( 0, 0, 3, 0, 369, 0xb0, 0x00, ATK, 0x00, 0, 0, 0, 0, 0, 152 ),
	CG_FRAME( 0, 0, 3, END_OF_DATA, 370, 0xb0, 0x00, ATK, 0x00, 0, 0, 0, 0, 0, 152 ),
	NEXT( 47 ),
	/* Char_Special 30: the other slash */
	CG_FRAME( 0, 0, 3, 0, 365, 0xb0, 0x00, ATK, 0x00, 0, 0, 0, 0, 0, 151 ),
	CG_FRAME( 0, 0, 3, 0, 366, 0xb0, 0x00, ATK, 0x00, 0, 0, 0, 0, 0, 151 ),
	CG_FRAME( 0, 0, 3, END_OF_DATA, 367, 0xb0, 0x00, ATK, 0x00, 0, 0, 0, 0, 0, 151 ),
	NEXT( 63 ),
	/* Char_Special 33: its end */
	CG_FRAME( 0, 0, 4, 0, 397, 0xb0, 0x00, ATE, 0x00, 0, 0, 0, 0, 0, 153 ),
	CG_FRAME( 0, 0, 9, 0, 398, 0xb0, 0x00, ATE, 0x00, 0, 0, 0, 0, 0, 153 ),
	CG_FRAME( 0, 0, 5, 0, 399, 0xb0, 0x00, ATE, 0x00, 0, 0, 0, 0, 0, 153 ),
	CG_FRAME( 0, 0, 4, 0, 96, 0xb0, 0x00, ATE, 0x00, 0, 0, 0, 0, 0, 153 ),
	CG_FRAME( 0, 0, 4, END_OF_DATA, 97, 0xb0, 0x00, ATE, 0x00, 0, 0, 0, 0, 0, 154 ),
	NEXT( 69 ),
	/* Char_Special 38: the Berserker Slash */
	CG_FRAME( 0, 0, 3, 0, 38, 0x80, 0x00, ATK, 0x00, 0, 0, 0, 0, 0, 11 ),
	CG_FRAME( 0, 0, 8, END_OF_DATA, 197, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0, 8 ),
	NEXT( 95 ),
} ;
#define WOLV_CNT	( sizeof( wolv_char ) / sizeof( wolv_char[0] ) )

static const struct { Uint16 at ; Uint8 group, no ; } wolv_tbl[] = {
	{ 0, Char_Special, 7 },
	{ 26, Char_Special, 24 },
	{ 37, Char_Special, 27 },
	{ 53, Char_Special, 30 },
	{ 69, Char_Special, 33 },
	{ 95, Char_Special, 38 },
} ;

static const struct { Uint8 no, at, val ; } wolv_val[] = {
	/* the best of X-Men vs. Street Fighter, Marvel Super Heroes vs. Street Fighter and the first Marvel vs. Capcom (auto-pick, 2026-12-22) */
	{ 0x00, R_DAMAGE, 4 },	/* Standing LP: MvC1; was 3 */
	{ 0x01, R_DAMAGE, 7 },	/* Standing MP: MvC1; was 6 */
	{ 0x02, R_DAMAGE, 16 },	/* Standing HP: MvC1; was 14 */
	{ 0x02, R_STOP, 10 },	/* Standing HP: XvSF/MSHvSF; was 12 */
	{ 0x03, R_DAMAGE, 4 },	/* Standing LK: MvC1; was 3 */
	{ 0x05, R_STOP, 10 },	/* Standing HK: XvSF/MSHvSF/MvC1; was 12 */
	{ 0x06, R_DAMAGE, 4 },	/* Crouching LP: MvC1; was 3 */
	{ 0x08, R_DAMAGE, 16 },	/* Crouching HP: MvC1; was 14 */
	{ 0x09, R_DAMAGE, 5 },	/* Crouching LK: MvC1; was 3 */
	{ 0x0a, R_DAMAGE, 8 },	/* Crouching MK: MvC1; was 6 */
	{ 0x0a, R_STOP, 10 },	/* Crouching MK: XvSF/MSHvSF; was 11 */
	{ 0x0b, R_DAMAGE, 15 },	/* Crouching HK: MvC1; was 14 */
	{ 0x0c, R_DAMAGE, 5 },	/* Jumping LP: MvC1; was 3 */
	{ 0x0d, R_DAMAGE, 6 },	/* Jumping MP: MvC1; was 5 */
	{ 0x0d, R_POWER, 4 },	/* Jumping MP: XvSF/MSHvSF; was 8 */
	{ 0x0e, R_DAMAGE, 15 },	/* Jumping HP: MvC1; was 10 */
	{ 0x0e, R_STOP, 10 },	/* Jumping HP: XvSF/MSHvSF; was 12 */
	{ 0x0e, R_POWER, 6 },	/* Jumping HP: XvSF/MSHvSF; was 8 */
	{ 0x0f, R_DAMAGE, 5 },	/* Jumping LK: MvC1; was 3 */
	{ 0x10, R_DAMAGE, 7 },	/* Jumping MK: MvC1; was 6 */
	{ 0x11, R_DAMAGE, 14 },	/* Jumping HK: MvC1; was 11 */
	{ 0x11, R_STOP, 10 },	/* Jumping HK: XvSF/MSHvSF; was 12 */
	{ 0x12, R_STOP, 10 },	/* Forward + crouching HP (claw slide): MSHvSF; was 12 */
	{ 0x13, R_STOP, 10 },	/* Jumping down + HK (dive kick): MSHvSF; was 12 */
	{ 0x14, R_STOP, 10 },	/* Launcher: XvSF/MSHvSF/MvC1; was 12 */
	{ 0x19, R_DAMAGE, 4 },	/* Standing LP, second jab (LP, LP): MvC1; was 3 */
	{ 0x1a, R_DAMAGE, 4 },	/* Crouching LP, second jab: MvC1; was 3 */
	{ 0x1b, R_DAMAGE, 6 },	/* Standing MK, second hit (press again): MvC1; was 3 */
	{ 0x1b, R_STOP, 10 },	/* Standing MK, second hit (press again): XvSF/MSHvSF; was 11 */
	{ 0x1c, R_DAMAGE, 7 },	/* Standing MP, second hit (press again): MvC1; was 3 */
	{ 0x1c, R_STOP, 10 },	/* Standing MP, second hit (press again): XvSF/MSHvSF; was 11 */
	{ 0x1d, R_DAMAGE, 6 },	/* Jumping MP, second hit: MvC1; was 3 */
	{ 0x1d, R_GUARD_TIME, 14 },	/* Jumping MP, second hit: XvSF/MSHvSF; was 11 */
	{ 0x20, R_DAMAGE, 10 },	/* Punch throw, the throw: XvSF/MSHvSF; was 6 */
	{ 0x20, R_METER, 8 },	/* Punch throw, the throw meter: XvSF/MSHvSF; was 4 */
	{ 0x21, R_METER, 8 },	/* Punch throw, mashed hits meter: XvSF/MSHvSF; was 1 */
	{ 0x22, R_DAMAGE, 10 },	/* Kick throw (jumps up with them), the throw: XvSF; was 6 */
	{ 0x22, R_METER, 8 },	/* Kick throw (jumps up with them), the throw meter: XvSF/MSHvSF; was 4 */
	{ 0x23, R_DAMAGE, 4 },	/* Kick throw (jumps up with them), slam down: XvSF; was 2 */
	{ 0x23, R_METER, 8 },	/* Kick throw (jumps up with them), slam down meter: XvSF/MSHvSF; was 1 */
	{ 0x24, R_DAMAGE, 3 },	/* Kick throw (jumps up with them), mashed hits: XvSF; was 2 */
	{ 0x24, R_METER, 8 },	/* Kick throw (jumps up with them), mashed hits meter: XvSF/MSHvSF; was 1 */
	{ 0x25, R_DAMAGE, 10 },	/* Air throw, the throw: XvSF/MSHvSF; was 6 */
	{ 0x25, R_METER, 8 },	/* Air throw, the throw meter: XvSF/MSHvSF; was 4 */
	{ 0x26, R_DAMAGE, 3 },	/* Air throw, mashed hits: XvSF; was 2 */
	{ 0x26, R_METER, 8 },	/* Air throw, mashed hits meter: XvSF/MSHvSF; was 1 */
	{ 0x4b, R_DAMAGE, 10 },	/* Tornado Claw, MvC2/MvC1 last hit (row 4B): MvC1; was 2 */
	{ 0x3b, R_DAMAGE, 8 },	/* Berserker Barrage, MvC2/MvC1 (row 3B): MvC1; was 6 */
	{ 0x31, R_DAMAGE, 7 },	/* Weapon X, hit row 31: XvSF/MSHvSF; was 5 */
	{ 0x3a, R_DAMAGE, 28 },	/* Weapon X, last slash (row 3A): XvSF; was 22 */
	{ 0x44, R_DAMAGE, 6 },	/* Fatal Claw, MvC2/MvC1 row 44, MSHvSF row 59: MSHvSF; was 4 */
	{ 0x45, R_DAMAGE, 6 },	/* Fatal Claw, MvC2/MvC1 row 45, MSHvSF row 5A: MSHvSF; was 4 */
	/* the mediums and fixes from before */
	{ 0x3d, R_DAMAGE, 8 },	/* Berserker Barrage, heavy; was 5 */
	{ 0x50, R_DAMAGE, 14 },	/* Tornado Claw's medium, a row that nothing used; was 18 */
	{ 0x0a, R_TYPE, 0 },	/* crouching MK doesn't knock down; was 4 */
	{ 0x0a, R_DOWN, 9 },	/* was 0 */
	{ 0x3b, R_VECTOR, 28 },	/* was 26 */
	{ 0x3c, R_VECTOR, 28 },	/* was 26 */
	{ 0x3d, R_VECTOR, 28 },	/* was 26 */
	{ 0x3e, R_VECTOR, 28 },	/* was 26 */
	{ 0x4f, R_VECTOR, 29 },	/* was 30 */
	{ 0x51, R_VECTOR, 30 },	/* was 29: the two are the other way round there */
} ;

/* the timings with ULTIMATE on (both Wolverines, whose animations are the same): the shortest start-up (to the first
   frame with an attack box) and recovery (after the last) of X-Men vs. Street Fighter, Marvel Super Heroes vs. Street
   Fighter and the first Marvel vs. Capcom. Air normals and command normals keep this game's. 0 leaves it as it is */
static const struct {
	Uint8	group, no, startup, recovery ;
} wolv_time[] = {
	{ 7, 1, 0, 12 }, { 7, 2, 0, 30 },	/* standing MP, HP */
	{ 8, 0, 0, 4 }, { 8, 1, 3, 0 }, { 8, 2, 6, 20 },	/* standing LK, MK, HK */
	{ 9, 0, 0, 7 }, { 9, 2, 13, 0 },	/* crouching LP, HP */
	{ 10, 0, 4, 4 }, { 10, 1, 0, 12 },	/* crouching LK, MK */
} ;

static void wolv_retime( PLAYER_WORK *pl_w )
{
	Uint8 *top = ( Uint8 * )pl_w->char_adrs ;
	Uint32 *tbl ;
	unsigned i ;

	for( i = 0 ; i < sizeof( wolv_time ) / sizeof( wolv_time[0] ) ; i ++ ){
		tbl = ( Uint32 * )( top + pl_w->char_ofs ) ;
		tbl = ( Uint32 * )( top + tbl[wolv_time[i].group] ) ;
		box_retime( pl_w, top + tbl[wolv_time[i].no], wolv_time[i].startup, wolv_time[i].recovery ) ;
	}
}

static Sint32 wolv_buff[8][WOLV_CNT] ;

/*==============================================================*/
static void wolv_set( PLAYER_WORK *pl_w, int no )
{
	Sint32 *buff = wolv_buff[no & 7] ;
	Uint8 *top = ( Uint8 * )pl_w->char_adrs ;
	Uint32 *tbl ;
	unsigned i, n ;

	for( i = 0 ; i < WOLV_CNT ; i += 5 ){
		for( n = 0 ; n < 5 && i + n < WOLV_CNT ; n ++ ) buff[i + n] = wolv_char[i + n] ;
		if( ( ( const Uint8 * )&wolv_char[i] )[3] & 0x80 ){	/* its last frame: the word after it */
			buff[i + 5] = ( Sint32 )( ( Uint8 * )&buff[wolv_char[i + 5]] - top ) ;
			i ++ ;
		}
	}
	for( i = 0 ; i < sizeof( wolv_tbl ) / sizeof( wolv_tbl[0] ) ; i ++ ){
		tbl = ( Uint32 * )( top + pl_w->char_ofs ) ;
		tbl = ( Uint32 * )( top + tbl[wolv_tbl[i].group] ) ;
		tbl[wolv_tbl[i].no] = ( Uint32 )( ( Uint8 * )&buff[wolv_tbl[i].at] - top ) ;
	}
	if( !mod_ultimate( PL_WOLVERINE ) ) return ;
	for( i = 0 ; i < sizeof( wolv_val ) / sizeof( wolv_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[wolv_val[i].no] )[wolv_val[i].at] = wolv_val[i].val ;
	wolv_retime( pl_w ) ;
}

/****************************************************************/
/*			Bone Claw Wolverine									*/
/*			The damage that was higher in X-Men vs. Street		*/
/*			Fighter. His medium specials' animations are all	*/
/*			still here												*/
/****************************************************************/
static const struct { Uint8 no, at, val ; } bone_val[] = {
	/* Wolverine's older games' best where higher than his own (auto-pick, 2026-12-22) */
	{ 0x01, R_DAMAGE, 7 },	/* Standing MP: MvC1; was 6 */
	{ 0x02, R_DAMAGE, 17 },	/* Standing HP: MvC1; Wolverine 16 + 1; was 15 */
	{ 0x02, R_STOP, 10 },	/* Standing HP: XvSF/MSHvSF; was 12 */
	{ 0x05, R_STOP, 10 },	/* Standing HK: XvSF/MSHvSF/MvC1; was 12 */
	{ 0x08, R_DAMAGE, 17 },	/* Crouching HP: MvC1; Wolverine 16 + 1; was 15 */
	{ 0x09, R_DAMAGE, 6 },	/* Crouching LK: MvC1; Wolverine 5 + 1; was 4 */
	{ 0x0a, R_DAMAGE, 9 },	/* Crouching MK: MvC1; Wolverine 8 + 1; was 7 */
	{ 0x0a, R_STOP, 10 },	/* Crouching MK: XvSF/MSHvSF; was 11 */
	{ 0x0c, R_DAMAGE, 5 },	/* Jumping LP: MvC1; was 3 */
	{ 0x0d, R_POWER, 4 },	/* Jumping MP: XvSF/MSHvSF; was 8 */
	{ 0x0e, R_DAMAGE, 17 },	/* Jumping HP: MvC1; Wolverine 15 + 2; was 12 */
	{ 0x0e, R_STOP, 10 },	/* Jumping HP: XvSF/MSHvSF; was 12 */
	{ 0x0e, R_POWER, 6 },	/* Jumping HP: XvSF/MSHvSF; was 8 */
	{ 0x0f, R_DAMAGE, 6 },	/* Jumping LK: MvC1; Wolverine 5 + 1; was 4 */
	{ 0x10, R_DAMAGE, 7 },	/* Jumping MK: MvC1; was 6 */
	{ 0x11, R_DAMAGE, 15 },	/* Jumping HK: MvC1; Wolverine 14 + 1; was 12 */
	{ 0x11, R_STOP, 10 },	/* Jumping HK: XvSF/MSHvSF; was 12 */
	{ 0x12, R_STOP, 10 },	/* Forward + crouching HP (claw slide): MSHvSF; was 12 */
	{ 0x13, R_STOP, 10 },	/* Jumping down + HK (dive kick): MSHvSF; was 12 */
	{ 0x14, R_STOP, 10 },	/* Launcher: XvSF/MSHvSF/MvC1; was 12 */
	{ 0x19, R_DAMAGE, 4 },	/* Standing LP, second jab (LP, LP): MvC1; was 3 */
	{ 0x1a, R_DAMAGE, 4 },	/* Crouching LP, second jab: MvC1; was 3 */
	{ 0x1b, R_DAMAGE, 8 },	/* Standing MK, second hit (press again): MvC1; Wolverine 6 + 2; was 5 */
	{ 0x1b, R_STOP, 10 },	/* Standing MK, second hit (press again): XvSF/MSHvSF; was 11 */
	{ 0x1c, R_DAMAGE, 8 },	/* Standing MP, second hit (press again): MvC1; Wolverine 7 + 1; was 4 */
	{ 0x1c, R_STOP, 10 },	/* Standing MP, second hit (press again): XvSF/MSHvSF; was 11 */
	{ 0x1d, R_DAMAGE, 7 },	/* Jumping MP, second hit: MvC1; Wolverine 6 + 1; was 4 */
	{ 0x1d, R_GUARD_TIME, 14 },	/* Jumping MP, second hit: XvSF/MSHvSF; was 11 */
	{ 0x20, R_DAMAGE, 10 },	/* Punch throw, the throw: XvSF/MSHvSF; was 6 */
	{ 0x20, R_METER, 8 },	/* Punch throw, the throw meter: XvSF/MSHvSF; was 4 */
	{ 0x21, R_METER, 8 },	/* Punch throw, mashed hits meter: XvSF/MSHvSF; was 1 */
	{ 0x22, R_DAMAGE, 10 },	/* Kick throw (jumps up with them), the throw: XvSF; was 6 */
	{ 0x22, R_METER, 8 },	/* Kick throw (jumps up with them), the throw meter: XvSF/MSHvSF; was 4 */
	{ 0x23, R_DAMAGE, 4 },	/* Kick throw (jumps up with them), slam down: XvSF; was 2 */
	{ 0x23, R_METER, 8 },	/* Kick throw (jumps up with them), slam down meter: XvSF/MSHvSF; was 1 */
	{ 0x24, R_DAMAGE, 3 },	/* Kick throw (jumps up with them), mashed hits: XvSF; was 2 */
	{ 0x24, R_METER, 8 },	/* Kick throw (jumps up with them), mashed hits meter: XvSF/MSHvSF; was 1 */
	{ 0x25, R_DAMAGE, 10 },	/* Air throw, the throw: XvSF/MSHvSF; was 6 */
	{ 0x25, R_METER, 8 },	/* Air throw, the throw meter: XvSF/MSHvSF; was 4 */
	{ 0x26, R_DAMAGE, 3 },	/* Air throw, mashed hits: XvSF; was 2 */
	{ 0x26, R_METER, 8 },	/* Air throw, mashed hits meter: XvSF/MSHvSF; was 1 */
	{ 0x4b, R_DAMAGE, 10 },	/* Tornado Claw, MvC2/MvC1 last hit (row 4B): MvC1; was 2 */
	{ 0x31, R_DAMAGE, 7 },	/* Weapon X, hit row 31: XvSF/MSHvSF; was 5 */
	{ 0x3a, R_DAMAGE, 28 },	/* Weapon X, last slash (row 3A): XvSF; was 22 */
	{ 0x44, R_DAMAGE, 6 },	/* Fatal Claw, MvC2/MvC1 row 44, MSHvSF row 59: MSHvSF; was 4 */
	{ 0x45, R_DAMAGE, 6 },	/* Fatal Claw, MvC2/MvC1 row 45, MSHvSF row 5A: MSHvSF; was 4 */
	{ 0x00, R_DAMAGE, 5 },	/* Wolverine's 4 + 1; was 4 */
	{ 0x03, R_DAMAGE, 5 },	/* Wolverine's 4 + 1; was 4 */
	{ 0x06, R_DAMAGE, 5 },	/* Wolverine's 4 + 1; was 4 */
	{ 0x0b, R_DAMAGE, 16 },	/* Wolverine's 15 + 1; was 15 */
	{ 0x0d, R_DAMAGE, 7 },	/* Wolverine's 6 + 1; was 6 */
	{ 0x3b, R_DAMAGE, 10 },	/* Wolverine's 8 + 2; was 8 */
	/* the mediums from before */
	{ 0x3c, R_DAMAGE, 5 },	/* Berserker Barrage, light; was 3 */
	{ 0x3d, R_DAMAGE, 11 },	/* heavy; Wolverine 8 + 3; was 8 */
	{ 0x3e, R_DAMAGE, 5 },	/* was 3 */
	{ 0x3f, R_DAMAGE, 9 },	/* medium, a row that nothing used; was 8 */
	{ 0x40, R_DAMAGE, 5 },	/* was 3 */
	{ 0x4d, R_DAMAGE, 5 },	/* Tornado Claw, light; was 3 */
	{ 0x4f, R_DAMAGE, 5 },	/* heavy; was 3 */
	{ 0x50, R_DAMAGE, 14 },	/* medium, a row that nothing used, as Wolverine's; was 18 */
	{ 0x51, R_DAMAGE, 5 },	/* was 3 */
	{ 0x4f, R_VECTOR, 29 },	/* was 30 */
	{ 0x51, R_VECTOR, 30 },	/* was 29: the two are the other way round there */
} ;

static void bone_set( PLAYER_WORK *pl_w )
{
	unsigned i ;

	if( !mod_ultimate( PL_BONE_WOLVERINE ) ) return ;
	for( i = 0 ; i < sizeof( bone_val ) / sizeof( bone_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[bone_val[i].no] )[bone_val[i].at] = bone_val[i].val ;
	wolv_retime( pl_w ) ;
}

/****************************************************************/
/*			Gambit												*/
/*			His medium cards, whose pictures are the light's:	*/
/*			the strengths only change when the card leaves. The	*/
/*			damage that was higher in the first Marvel vs.		*/
/*			Capcom, and the knockback of standing LK and MK		*/
/****************************************************************/
static const Sint32 gamb_char[] = {
	/* Char_Special 1: Kinetic Card */
	CG_FRAME( 0, 0, 6, 0, 376, 0x80, 0x00, ATK, 0x00, 0, 0, 0, 0, 0, 5 ),
	CG_FRAME( 0, 0, 2, 0, 362, 0x80, 0x00, ATK, 0x00, 0, 0, 0, 0, 0, 5 ),
	CG_FRAME( 0, 0, 2, 0, 363, 0x80, 0x00, ATK, 0x00, 0, 0, 0, 0, 0x0200, 5 ),
	CG_FRAME( 0, 0, 14, 0, 364, 0x80, 0x00, ATK, 0x00, 0, 0, 0, 0, 0x0400, 5 ),
	CG_FRAME( 0, 0, 1, 0, 365, 0x80, 0x0e, ATK, 0x00, 0, 0, 0, 0, 0x0600, 5 ),
	CG_FRAME( 0, 1, 1, 0, 366, 0x80, 0x0c, ATK, 0x00, 0x14, 0, 0, 0, 0x0800, 52 ),
	CG_FRAME( 0, 0, 1, 0, 366, 0x80, 0x0c, ATK, 0x00, 0x1e, 0, 0, 0, 0x0800, 52 ),
	CG_FRAME( 0, 0, 2, 0, 367, 0x80, 0x0c, ATK, 0x00, 0, 0, 0, 0, 0x0a00, 52 ),
	CG_FRAME( 0, 0, 2, 0, 368, 0x80, 0x0c, ATK, 0x00, 0, 0, 0, 0, 0x0c00, 52 ),
	CG_FRAME( 0, 0, 2, 0, 369, 0x80, 0x0c, ATK, 0x00, 0, 0, 0, 0, 0x0e00, 52 ),
	CG_FRAME( 0, 0, 2, 0, 369, 0x80, 0x0c, ATK, 0x00, 0, 0, 0, 0, 0x1000, 52 ),
	CG_FRAME( 0, 0, 2, 0, 370, 0x80, 0x0c, ATK, 0x00, 0, 0, 0, 0, 0x1200, 52 ),
	CG_FRAME( 0, 0, 2, 0, 370, 0x80, 0x0c, ATK, 0x00, 0, 0, 0, 0, 0x1400, 52 ),
	CG_FRAME( 0, 0, 2, 0, 371, 0x80, 0x0c, ATK, 0x00, 0, 0, 0, 0, 0x1600, 52 ),
	CG_FRAME( 0, 0, 2, 0, 371, 0x80, 0x0c, ATE, 0x00, 0, 0, 0, 0, 0x1800, 52 ),
	CG_FRAME( 0, 0, 2, 0, 372, 0x80, 0x0c, ATE, 0x00, 0, 0, 0, 0, 0xfe00, 52 ),
	CG_FRAME( 0, 0, 2, 0, 372, 0x80, 0x0c, ATE, 0x00, 0, 0, 0, 0, 0, 52 ),
	CG_FRAME( 0, 0, 2, 0, 373, 0x80, 0x0c, ATE, 0x00, 0, 0, 0, 0, 0, 5 ),
	CG_FRAME( 0, 0, 2, 0, 374, 0x80, 0x0e, ATE, 0x00, 0, 0, 0, 0, 0, 5 ),
	CG_FRAME( 0, 0, 2, END_OF_DATA, 375, 0x80, 0x00, ATE, 0x00, 0, 0, 0, 0, 0, 5 ),
	NEXT( 0 ),
	/* Char_Special 4: Kinetic Card in the air */
	CG_FRAME( 0, 0, 5, 0, 389, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0x0200, 7 ),
	CG_FRAME( 0, 0, 9, 0, 390, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0x0400, 7 ),
	CG_FRAME( 0, 0, 2, 0, 391, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0x0600, 7 ),
	CG_FRAME( 0, 0, 2, 0, 392, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0x0800, 53 ),
	CG_FRAME( 0, 0, 9, 0, 393, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0x0a00, 53 ),
	CG_FRAME( 0, 1, 1, 0, 394, 0x80, 0x20, ATK, 0x00, 0x14, 0, 0, 0, 0x0c00, 53 ),
	CG_FRAME( 0, 0, 1, 0, 394, 0x80, 0x20, ATE, 0x00, 0x1e, 0, 0, 0, 0x0e00, 53 ),
	CG_FRAME( 0, 0, 1, 0, 394, 0x80, 0x20, ATE, 0x00, 0, 0, 0, 0, 0x1000, 53 ),
	CG_FRAME( 0, 0, 1, 0, 394, 0x80, 0x20, ATE, 0x00, 0, 0, 0, 0, 0x1200, 53 ),
	CG_FRAME( 0, 0, 1, 0, 394, 0x80, 0x20, ATE, 0x00, 0, 0, 0, 0, 0x1400, 53 ),
	CG_FRAME( 0, 0, 1, 0, 394, 0x80, 0x20, ATE, 0x00, 0, 0, 0, 0, 0x1600, 53 ),
	CG_FRAME( 0, 0, 1, 0, 394, 0x80, 0x20, ATE, 0x00, 0, 0, 0, 0, 0x1800, 53 ),
	CG_FRAME( 0, 0, 1, 0, 394, 0x80, 0x20, ATE, 0x00, 0, 0, 0, 0, 0x1a00, 53 ),
	CG_FRAME( 0, 0, 1, 0, 394, 0x80, 0x20, ATE, 0x00, 0, 0, 0, 0, 0x1c00, 53 ),
	CG_FRAME( 0, 0, 1, 0, 394, 0x80, 0x20, ATE, 0x00, 0, 0, 0, 0, 0x1e00, 53 ),
	CG_FRAME( 0, 0, 1, 0, 394, 0x80, 0x20, ATE, 0x00, 0, 0, 0, 0, 0x2000, 53 ),
	CG_FRAME( 0, 0, 20, 0, 395, 0x80, 0x20, ATE, 0x00, 0, 0, 0, 0, 0, 53 ),
	CG_FRAME( 0, 0, 4, END_OF_DATA, 396, 0x80, 0x20, ATE, 0x00, 0, 0, 0, 0, 0, 53 ),
	NEXT( 101 ),
	/* Char_Special 7: Trick Card */
	CG_FRAME( 0, 0, 6, 0, 376, 0x80, 0x00, ATK, 0x00, 0, 0, 0, 0, 0, 5 ),
	CG_FRAME( 0, 0, 1, 0, 377, 0x80, 0x00, ATK, 0x00, 0, 0, 0, 0, 0, 5 ),
	CG_FRAME( 0, 0, 4, 0, 378, 0x80, 0x00, ATK, 0x00, 0, 0, 0, 0, 0, 5 ),
	CG_FRAME( 0, 0, 2, 0, 379, 0x80, 0x00, ATK, 0x00, 0, 0, 0, 0, 0x0200, 5 ),
	CG_FRAME( 0, 0, 14, 0, 380, 0x80, 0x00, ATK, 0x00, 0, 0, 0, 0, 0x0400, 5 ),
	CG_FRAME( 0, 0, 4, 0, 381, 0x80, 0x0e, ATK, 0x00, 0, 0, 0, 0, 0x0600, 5 ),
	CG_FRAME( 0, 1, 2, 0, 382, 0x80, 0x0c, ATK, 0x00, 0x15, 0, 0, 0, 0x0800, 5 ),
	CG_FRAME( 0, 0, 2, 0, 383, 0x80, 0x0c, ATK, 0x00, 0x1e, 0, 0, 0, 0x0a00, 54 ),
	CG_FRAME( 0, 0, 2, 0, 384, 0x80, 0x0c, ATK, 0x00, 0, 0, 0, 0, 0x0c00, 54 ),
	CG_FRAME( 0, 0, 2, 0, 385, 0x80, 0x0c, ATK, 0x00, 0, 0, 0, 0, 0x0e00, 54 ),
	CG_FRAME( 0, 0, 2, 0, 386, 0x80, 0x0c, ATK, 0x00, 0, 0, 0, 0, 0x1000, 54 ),
	CG_FRAME( 0, 0, 2, 0, 386, 0x80, 0x0c, ATK, 0x00, 0, 0, 0, 0, 0x1200, 54 ),
	CG_FRAME( 0, 0, 2, 0, 387, 0x80, 0x0c, ATK, 0x00, 0, 0, 0, 0, 0x1400, 54 ),
	CG_FRAME( 0, 0, 2, 0, 387, 0x80, 0x0c, ATK, 0x00, 0, 0, 0, 0, 0x1600, 54 ),
	CG_FRAME( 0, 0, 2, 0, 388, 0x80, 0x0c, ATE, 0x00, 0, 0, 0, 0, 0x1800, 54 ),
	CG_FRAME( 0, 0, 2, 0, 388, 0x80, 0x0c, ATE, 0x00, 0, 0, 0, 0, 0xfe00, 54 ),
	CG_FRAME( 0, 0, 4, 0, 373, 0x80, 0x0e, ATE, 0x00, 0, 0, 0, 0, 0, 5 ),
	CG_FRAME( 0, 0, 4, 0, 374, 0x80, 0x0e, ATE, 0x00, 0, 0, 0, 0, 0, 5 ),
	CG_FRAME( 0, 0, 3, END_OF_DATA, 375, 0x80, 0x0e, ATE, 0x00, 0, 0, 0, 0, 0, 5 ),
	NEXT( 192 ),
} ;
#define GAMB_CNT	( sizeof( gamb_char ) / sizeof( gamb_char[0] ) )

static const struct { Uint16 at ; Uint8 group, no ; } gamb_tbl[] = {
	{ 0, Char_Special, 1 },
	{ 101, Char_Special, 4 },
	{ 192, Char_Special, 7 },
} ;

static const struct { Uint8 no, at, val ; } gamb_val[] = {
	{ 0x00, R_DAMAGE, 5 },	/* standing LP; was 4 */
	{ 0x01, R_DAMAGE, 11 },	/* MP; was 7 */
	{ 0x02, R_DAMAGE, 18 },	/* HP; was 13 */
	{ 0x03, R_DAMAGE, 5 },	/* LK; was 4 */
	{ 0x04, R_DAMAGE, 9 },	/* MK; was 7 */
	{ 0x05, R_DAMAGE, 16 },	/* HK; was 13 */
	{ 0x06, R_DAMAGE, 5 },	/* crouching LP; was 4 */
	{ 0x07, R_DAMAGE, 10 },	/* MP; was 7 */
	{ 0x08, R_DAMAGE, 14 },	/* HP; was 13 */
	{ 0x09, R_DAMAGE, 6 },	/* LK; was 4 */
	{ 0x0a, R_DAMAGE, 9 },	/* MK; was 7 */
	{ 0x0b, R_DAMAGE, 14 },	/* HK; was 13 */
	{ 0x0d, R_DAMAGE, 8 },	/* jumping MP; was 7 */
	{ 0x12, R_DAMAGE, 14 },	/* rows like the crouching HP; was 13 */
	{ 0x13, R_DAMAGE, 14 },	/* was 13 */
	{ 0x20, R_DAMAGE, 24 },	/* the punch throw, as in X-Men vs. Street Fighter; was 16 */
	{ 0x21, R_DAMAGE, 10 },	/* the kick throw, its end (XvSF); was 4 */
	{ 0x22, R_DAMAGE, 24 },	/* the air throw (XvSF); was 16 */
	{ 0x23, R_DAMAGE, 5 },	/* the kick throw's hits while he holds them (XvSF); was 4 */
	{ 0x37, R_DAMAGE, 8 },	/* Cajun Slash, MP's second (XvSF); was 6 */
	{ 0x3a, R_DAMAGE, 8 },	/* Cajun Slash, HP's first; was 4 */
	{ 0x3b, R_DAMAGE, 8 },	/* its second (XvSF); was 4 */
	{ 0x3e, R_DAMAGE, 20 },	/* Cajun Strike (XvSF); was 18 */
	{ 0x3f, R_DAMAGE, 5 },	/* Royal Flush, every eighth card (XvSF); was 2 */
	{ 0x40, R_DAMAGE, 5 },	/* the other cards (XvSF); was 3 */
	{ 0x48, R_DAMAGE, 9 },	/* Cajun Explosion; was 6 */
	{ 0x03, R_VECTOR, 0 },	/* standing LK and MK knock upward; was 24 */
	{ 0x03, R_POWER, 3 },	/* was 4 */
	{ 0x04, R_VECTOR, 0 },	/* was 26 */
	{ 0x05, R_POWER, 6 },	/* standing HK (XvSF); was 8 */
	/* the hit stops of X-Men vs. Street Fighter */
	{ 0x01, R_STOP, 10 }, { 0x04, R_STOP, 10 }, { 0x07, R_STOP, 10 }, { 0x0a, R_STOP, 10 },	/* standing and crouching MP, MK; was 11 */
	{ 0x02, R_STOP, 10 }, { 0x05, R_STOP, 10 }, { 0x0b, R_STOP, 10 },	/* standing HP, HK, crouching HK; was 12 */
	{ 0x0e, R_STOP, 10 }, { 0x11, R_STOP, 10 },	/* jumping HP, HK; was 12 */
	{ 0x30, R_STOP, 0 },	/* the light cards; was 2 */
	{ 0x35, R_STOP, 10 }, { 0x38, R_STOP, 10 },	/* Cajun Slash, LP and MP's last; was 11 */
	{ 0x3c, R_STOP, 10 }, { 0x3d, R_STOP, 10 }, { 0x3e, R_STOP, 10 },	/* HP's last, Cajun Escape, Cajun Strike; was 12 */
} ;

/* the timings with ULTIMATE on: the shortest start-up (to the first frame with an attack box) and recovery (after the
   last) of X-Men vs. Street Fighter, whose ones are the only shorter ones (the first Marvel vs. Capcom's are this
   game's). Air normals keep this game's. 0 leaves it as it is */
static const struct {
	Uint8	group, no, startup, recovery ;
} gamb_time[] = {
	{ 7, 1, 0, 10 },	/* standing MP */
	{ 8, 0, 0, 6 }, { 8, 1, 5, 0 }, { 8, 2, 8, 7 },	/* standing LK, MK, HK */
	{ 9, 0, 0, 4 }, { 9, 1, 7, 0 }, { 9, 2, 9, 0 },	/* crouching LP, MP, HP */
	{ 10, 0, 5, 6 }, { 10, 1, 0, 12 },	/* crouching LK, MK */
	{ Char_Special, 12, 4, 28 },	/* Cajun Slash, LP */
} ;

static Sint32 gamb_buff[8][GAMB_CNT] ;

/*==============================================================*/
static void gamb_set( PLAYER_WORK *pl_w, int no )
{
	Sint32 *buff = gamb_buff[no & 7] ;
	Uint8 *top = ( Uint8 * )pl_w->char_adrs ;
	Uint32 *tbl ;
	unsigned i, n ;

	for( i = 0 ; i < GAMB_CNT ; i += 5 ){
		for( n = 0 ; n < 5 && i + n < GAMB_CNT ; n ++ ) buff[i + n] = gamb_char[i + n] ;
		if( ( ( const Uint8 * )&gamb_char[i] )[3] & 0x80 ){	/* its last frame: the word after it */
			buff[i + 5] = ( Sint32 )( ( Uint8 * )&buff[gamb_char[i + 5]] - top ) ;
			i ++ ;
		}
	}
	for( i = 0 ; i < sizeof( gamb_tbl ) / sizeof( gamb_tbl[0] ) ; i ++ ){
		tbl = ( Uint32 * )( top + pl_w->char_ofs ) ;
		tbl = ( Uint32 * )( top + tbl[gamb_tbl[i].group] ) ;
		tbl[gamb_tbl[i].no] = ( Uint32 )( ( Uint8 * )&buff[gamb_tbl[i].at] - top ) ;
	}
	if( !mod_ultimate( PL_GAMBIT ) ) return ;
	for( i = 0 ; i < sizeof( gamb_val ) / sizeof( gamb_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[gamb_val[i].no] )[gamb_val[i].at] = gamb_val[i].val ;
	/* the light Kinetic Card on the ground: its fourth frame is 4 long, not 10, so it leaves 6 frames sooner and combos
	   after standing HK as it does in the first Marvel vs. Capcom */
	tbl = ( Uint32 * )( top + pl_w->char_ofs ) ;
	tbl = ( Uint32 * )( top + tbl[Char_Special] ) ;
	( top + tbl[0] )[3 * 20 + 2] = 4 ;
	/* X-Men vs. Street Fighter's: the light card in the air leaves 2 frames sooner, Royal Flush's first card 1 */
	( top + tbl[3] )[4 * 20 + 2] = 6 ;	/* was 8 */
	tbl = ( Uint32 * )( top + pl_w->char_ofs ) ;
	tbl = ( Uint32 * )( top + tbl[Char_Super] ) ;
	( top + tbl[0] )[5 * 20 + 2] = 5 ;	/* was 6 */
	for( i = 0 ; i < sizeof( gamb_time ) / sizeof( gamb_time[0] ) ; i ++ ){
		tbl = ( Uint32 * )( top + pl_w->char_ofs ) ;
		tbl = ( Uint32 * )( top + tbl[gamb_time[i].group] ) ;
		box_retime( pl_w, top + tbl[gamb_time[i].no], gamb_time[i].startup, gamb_time[i].recovery ) ;
	}
}

/****************************************************************/
/*			Ryu													*/
/*			The medium Hadouken, Shoryuken and air Hadouken,	*/
/*			between the light's and the heavy's. The best		*/
/*			damage, hit stop, block stun and timing of his		*/
/*			three games before, and the pop of jumping MP		*/
/****************************************************************/
static const Sint32 ryu_char[] = {
	/* Char_Special 18: Hadouken */
	CG_FRAME( 0, 0, 1, 0, 276, 0x80, 0x00, ATK, 0x00, 0, 0, 0, 0, 0, 8 ),
	CG_FRAME( 0, 0, 4, 0, 277, 0x80, 0x00, ATK, 0x00, 0, 0, 0, 0, 0, 8 ),
	CG_FRAME( 0, 0, 1, 0, 278, 0x80, 0x00, ATK, 0x00, 0, 0, 0, 0, 0, 8 ),
	CG_FRAME( 0, 0x80, 1, 0, 279, 0x80, 0x49, ATK | 1, 0x00, 0x15, 0, 0, 0, 0, 8 ),
	CG_FRAME( 0, 0, 1, 0, 279, 0x80, 0x49, ATK | 9, 0x00, 0x1e, 0, 0, 0, 0, 8 ),
	CG_FRAME( 0, 0, 2, 0, 279, 0x80, 0x49, ATK, 0x00, 0, 0, 0, 0, 0, 67 ),
	CG_FRAME( 0, 0, 4, 0, 307, 0x80, 0x49, ATK, 0x00, 0, 0, 0, 0, 0, 67 ),
	CG_FRAME( 0, 0, 4, 0, 279, 0x80, 0x49, ATK, 0x00, 0, 0, 0, 0, 0, 67 ),
	CG_FRAME( 0, 0, 4, 0, 307, 0x80, 0x49, ATK, 0x00, 0, 0, 0, 0, 0, 67 ),
	CG_FRAME( 0, 0, 4, 0, 279, 0x80, 0x49, ATE, 0x00, 0, 0, 0, 0, 0, 67 ),
	CG_FRAME( 0, 0, 4, 0, 307, 0x80, 0x49, ATE, 0x00, 0, 0, 0, 0, 0, 67 ),
	CG_FRAME( 0, 0, 4, 0, 279, 0x80, 0x49, ATE, 0x00, 0, 0, 0, 0, 0, 67 ),
	CG_FRAME( 0, 0, 4, 0, 307, 0x80, 0x49, ATE, 0x00, 0, 0, 0, 0, 0, 67 ),
	CG_FRAME( 0, 0, 4, 0, 279, 0x80, 0x49, ATE, 0x00, 0, 0, 0, 0, 0, 67 ),
	CG_FRAME( 0, 0, 4, 0, 307, 0x80, 0x49, ATE, 0x00, 0, 0, 0, 0, 0, 67 ),
	CG_FRAME( 0, 0, 3, END_OF_DATA, 207, 0x80, 0x00, ATE, 0x00, 0, 0, 0, 0, 0, 8 ),
	NEXT( 0 ),
	/* Char_Special 19: Shoryuken */
	CG_FRAME( 0, 0x80, 1, 0, 280, 0x80, 0x00, ATK, 0x00, 0, 0, 0, 0, 0, 0 ),
	CG_FRAME( 0, 0x80, 2, 0, 280, 0x80, 0x00, ATK | 2, 0x00, 0x16, 0, 0, 0, 0, 0 ),
	CG_FRAME( 53, 0x80, 4, 0, 281, 0x80, 0x00, ATK | 0x16, 0x00, 0x17 | CSE, 0, 0, 0, 0, 69 ),
	CG_FRAME( 54, 0, 6, 0, 282, 0x80, 0x00, ATK, 0x00, 0, 0, 0, 0, 0, 70 ),
	CG_FRAME( 0, 0, 8, 0, 282, 0x80, 0x00, ATK, 0x00, 0, 0, 0, 0, 0, 93 ),
	CG_FRAME( 0, 0, 6, 0, 283, 0x80, 0x00, ATE, 0x00, 0, 0, 0, 0, 0, 71 ),
	CG_FRAME( 0, 0x80, 2, 0, 284, 0x80, 0x00, ATE, 0x00, 0, 0, 0, 0, 0, 71 ),
	CG_FRAME( 0, 0x80, 2, 0, 285, 0x80, 0x00, ATE, 0x00, 0, 0, 0, 0, 0, 8 ),
	CG_FRAME( 0, 0, 1, 0, 103, 0x80, 0x00, ATE, 0x00, 0, 0, 0, 0, 0, 8 ),
	CG_FRAME( 0, 0, 6, 0, 69, 0x80, 0x00, ATE, 0x00, 0, 0, 0, 0, 0, 8 ),
	CG_FRAME( 0, 0, 3, 0, 103, 0x80, 0x00, ATE, 0x00, 0, 0, 0, 0, 0, 8 ),
	CG_FRAME( 0, 0, 3, END_OF_DATA, 102, 0x80, 0x00, ATE, 0x00, 0, 0, 0, 0, 0, 8 ),
	NEXT( 81 ),
	/* Char_Special 21: Hadouken in the air */
	CG_FRAME( 0, 0, 5, 0, 298, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0, 10 ),
	CG_FRAME( 0, 0, 1, 0, 299, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0, 10 ),
	CG_FRAME( 0, 0, 4, 0, 300, 0x80, 0x20, ATK, 0x00, 0, 0, 0, 0, 0, 10 ),
	CG_FRAME( 0, 0x80, 1, 0, 301, 0x80, 0x4e, ATK | 1, 0x00, 0x15, 0, 0, 0, 0, 72 ),
	CG_FRAME( 0, 0, 2, 0, 301, 0x80, 0x4e, ATK | 9, 0x00, 0x1e, 0, 0, 0, 0, 72 ),
	CG_FRAME( 0, 0, 3, 0, 302, 0x80, 0x4e, ATK, 0x00, 0, 0, 0, 0, 0, 72 ),
	CG_FRAME( 0, 0, 3, 0, 301, 0x80, 0x4e, ATK, 0x00, 0, 0, 0, 0, 0, 72 ),
	CG_FRAME( 0, 0, 3, 0, 302, 0x80, 0x4e, ATK, 0x00, 0, 0, 0, 0, 0, 72 ),
	CG_FRAME( 0, 0, 3, 0, 301, 0x80, 0x4e, ATK, 0x00, 0, 0, 0, 0, 0, 72 ),
	CG_FRAME( 0, 0, 1, 0, 302, 0x80, 0x4e, ATK, 0x00, 0, 0, 0, 0, 0, 72 ),
	CG_FRAME( 0, 0, 2, 0, 302, 0x80, 0x4e, ATE, 0x00, 0, 0, 0, 0, 0, 72 ),
	CG_FRAME( 0, 0, 3, 0, 301, 0x80, 0x4e, ATE, 0x00, 0, 0, 0, 0, 0, 72 ),
	CG_FRAME( 0, 0, 3, 0, 302, 0x80, 0x4e, ATE, 0x00, 0, 0, 0, 0, 0, 72 ),
	CG_FRAME( 0, 0, 3, 0, 301, 0x80, 0x4e, ATE, 0x00, 0, 0, 0, 0, 0, 72 ),
	CG_FRAME( 0, 0, 3, 0, 302, 0x80, 0x4e, ATE, 0x00, 0, 0, 0, 0, 0, 72 ),
	CG_FRAME( 0, 0, 3, 0, 301, 0x80, 0x4e, ATE, 0x00, 0, 0, 0, 0, 0, 72 ),
	CG_FRAME( 0, 0, 4, 0, 302, 0x80, 0x4e, ATE, 0x00, 0, 0, 0, 0, 0, 72 ),
	CG_FRAME( 0, 0, 3, 0, 301, 0x80, 0x4e, ATE, 0x00, 0, 0, 0, 0, 0, 72 ),
	CG_FRAME( 0, 0, 4, 0, 302, 0x80, 0x4e, ATE, 0x00, 0, 0, 0, 0, 0, 72 ),
	CG_FRAME( 0, 0, 3, 0, 301, 0x80, 0x4e, ATE, 0x00, 0, 0, 0, 0, 0, 72 ),
	CG_FRAME( 0, 0, 4, 0, 302, 0x80, 0x4e, ATE, 0x00, 0, 0, 0, 0, 0, 72 ),
	CG_FRAME( 0, 0, 2, END_OF_DATA, 303, 0x80, 0x20, ATE, 0x00, 0, 0, 0, 0, 0, 10 ),
	NEXT( 142 ),
} ;
#define RYU_CNT	( sizeof( ryu_char ) / sizeof( ryu_char[0] ) )

static const struct { Uint16 at ; Uint8 group, no ; } ryu_tbl[] = {
	{ 0, Char_Special, 18 },
	{ 81, Char_Special, 19 },
	{ 142, Char_Special, 21 },
} ;

/* MvC2's values that a game before it betters (X-Men vs. Street Fighter, Marvel Super Heroes vs. Street Fighter and the
   first Marvel vs. Capcom) */
static const struct { Uint8 no, at, val ; } ryu_val[] = {
	{ 0x00, R_DAMAGE, 6 },	/* standing LP; was 4 */
	{ 0x01, R_DAMAGE, 10 },	/* MP; was 7 */
	{ 0x02, R_DAMAGE, 16 },	/* HP; was 13 */
	{ 0x03, R_DAMAGE, 6 },	/* LK; was 4 */
	{ 0x04, R_DAMAGE, 8 },	/* MK; was 7 */
	{ 0x1a, R_DAMAGE, 6 },	/* its second hit; was 4 */
	{ 0x05, R_DAMAGE, 17 },	/* HK; was 13 */
	{ 0x06, R_DAMAGE, 6 },	/* crouching LP; was 4 */
	{ 0x07, R_DAMAGE, 11 },	/* MP; was 7 */
	{ 0x08, R_DAMAGE, 14 },	/* HP; was 11 */
	{ 0x09, R_DAMAGE, 6 },	/* LK; was 4 */
	{ 0x0a, R_DAMAGE, 11 },	/* MK; was 7 */
	{ 0x0b, R_DAMAGE, 15 },	/* HK; was 13 */
	{ 0x0c, R_DAMAGE, 5 },	/* jumping LP; was 4 */
	{ 0x15, R_DAMAGE, 6 },	/* MP; was 4 */
	{ 0x16, R_DAMAGE, 5 },	/* its second hit; was 3 */
	{ 0x0f, R_DAMAGE, 5 },	/* LK; was 4 */
	{ 0x10, R_DAMAGE, 9 },	/* MK; was 7 */
	{ 0x18, R_DAMAGE, 9 },	/* MK with the stick up; was 7 */
	{ 0x11, R_DAMAGE, 15 },	/* HK with the stick up; was 13 */
	{ 0x12, R_DAMAGE, 7 },	/* the step and punch; was 6 */
	{ 0x14, R_DAMAGE, 14 },	/* the jumping kick; was 13 */
	{ 0x20, R_DAMAGE, 24 },	/* the shoulder throw (XvSF); was 16 */
	{ 0x21, R_DAMAGE, 22 },	/* the rolling throw (XvSF); was 16 */
	{ 0x22, R_DAMAGE, 24 },	/* the air throw (XvSF); was 16 */
	{ 0x35, R_DAMAGE, 22 },	/* Shoryuken, medium, close (XvSF); was 20 */
	{ 0x36, R_DAMAGE, 19 },	/* rising; was 18 */
	{ 0x37, R_DAMAGE, 24 },	/* heavy, close (XvSF); was 20 */
	{ 0x38, R_DAMAGE, 20 },	/* rising; was 18 */
	{ 0x51, R_DAMAGE, 5 },	/* Shinkuu Tatsumaki, as in the first Marvel vs. Capcom: XvSF's 7 and 8 are too much; was 4 */
	{ 0x52, R_DAMAGE, 5 },	/* was 4 */
	{ 0x53, R_DAMAGE, 28 },	/* its last hit; was 20 */
	{ 0x55, R_DAMAGE, 5 },	/* Shinkuu Hadouken's beam, below XvSF's 7; was 4 */
	{ 0x56, R_DAMAGE, 5 },	/* was 3 */
	/* the hit stops of X-Men vs. Street Fighter */
	{ 0x1a, R_STOP, 10 }, { 0x07, R_STOP, 10 }, { 0x0a, R_STOP, 10 },	/* standing MK's second hit, crouching MP, MK; was 11 */
	{ 0x02, R_STOP, 10 }, { 0x05, R_STOP, 10 }, { 0x0b, R_STOP, 10 },	/* standing HP, HK, crouching HK; was 12 */
	{ 0x0e, R_STOP, 10 }, { 0x11, R_STOP, 10 }, { 0x19, R_STOP, 10 },	/* jumping HP, HK with the stick up, HK; was 12 */
	{ 0x13, R_STOP, 10 }, { 0x14, R_STOP, 10 },	/* the step punch's second hit, the jumping kick; was 12 */
	{ 0x30, R_STOP, 4 }, { 0x3f, R_STOP, 4 },	/* Hadouken, on the ground and in the air; was 6 */
	{ 0x55, R_STOP, 4 }, { 0x56, R_STOP, 4 },	/* Shinkuu Hadouken, which so hits more often; was 6 */
	/* the block stuns of X-Men vs. Street Fighter */
	{ 0x15, R_GUARD_TIME, 14 }, { 0x16, R_GUARD_TIME, 14 },	/* jumping MP; was 11 */
	{ 0x0e, R_GUARD_TIME, 18 },	/* HP; was 14 */
	{ 0x11, R_GUARD_TIME, 18 },	/* HK with the stick up; was 11 */
	{ 0x14, R_GUARD_TIME, 14 },	/* the jumping kick; was 11 */
	{ 0x0c, R_POWER, 5 }, { 0x0f, R_POWER, 5 },	/* jumping LP and LK knock back less; was 6 */
	{ 0x15, R_POWER, 8 },	/* jumping MP pops the opponent up; was 2 */
	{ 0x16, R_POWER, 10 },	/* was 2 */
} ;

/* the timings with ULTIMATE on: the shortest start-up and recovery of the three games before. Air normals and command
   normals keep this game's. 0 leaves it as it is */
static const struct {
	Uint8	group, no, startup, recovery ;
} ryu_time[] = {
	{ 7, 0, 3, 3 }, { 7, 1, 4, 14 }, { 7, 2, 6, 0 },	/* standing LP, MP, HP */
	{ 8, 0, 3, 6 }, { 8, 1, 6, 8 }, { 8, 2, 0, 7 },	/* standing LK, MK, HK */
	{ 9, 0, 3, 4 }, { 9, 1, 5, 8 }, { 9, 2, 5, 11 },	/* crouching LP, MP, HP */
	{ 10, 0, 0, 4 }, { 10, 1, 6, 8 }, { 10, 2, 7, 26 },	/* crouching LK, MK, HK */
	{ Char_Special, 2, 0, 18 }, { Char_Special, 19, 0, 18 }, { Char_Special, 3, 0, 18 },	/* Shoryuken, light, medium, heavy */
} ;

/* the recoveries whose frames have no attack box, so box_retime can't tell them: the frames' lengths from "from" on, 0 from the end */
static const struct { Uint8 group, no, from, ctr[13] ; } ryu_rest[] = {
	{ Char_Special, 14, 10, { 1, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1 } },	/* Hadouken in the air, light: 48 in all; was 60 */
	{ Char_Special, 21, 10, { 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 1 } },	/* medium: 49; was 63 */
	{ Char_Special, 15, 10, { 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2 } },	/* heavy: 50; was 66 */
	{ Char_Super, 7, 0, { 4, 3, 3, 4, 3, 3, 4, 3, 3, 4, 3, 3, 8 } },	/* after Shinkuu Hadouken in the air: 48; was 68 */
} ;

static Sint32 ryu_buff[8][RYU_CNT] ;

/*==============================================================*/
static void ryu_set( PLAYER_WORK *pl_w, int no )
{
	Sint32 *buff = ryu_buff[no & 7] ;
	Uint8 *top = ( Uint8 * )pl_w->char_adrs ;
	Uint32 *tbl ;
	unsigned i, n ;

	for( i = 0 ; i < RYU_CNT ; i += 5 ){
		for( n = 0 ; n < 5 && i + n < RYU_CNT ; n ++ ) buff[i + n] = ryu_char[i + n] ;
		if( ( ( const Uint8 * )&ryu_char[i] )[3] & 0x80 ){	/* its last frame: the word after it */
			buff[i + 5] = ( Sint32 )( ( Uint8 * )&buff[ryu_char[i + 5]] - top ) ;
			i ++ ;
		}
	}
	for( i = 0 ; i < sizeof( ryu_tbl ) / sizeof( ryu_tbl[0] ) ; i ++ ){
		tbl = ( Uint32 * )( top + pl_w->char_ofs ) ;
		tbl = ( Uint32 * )( top + tbl[ryu_tbl[i].group] ) ;
		tbl[ryu_tbl[i].no] = ( Uint32 )( ( Uint8 * )&buff[ryu_tbl[i].at] - top ) ;
	}
	if( !mod_ultimate( PL_RYU ) ) return ;
	for( i = 0 ; i < sizeof( ryu_val ) / sizeof( ryu_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[ryu_val[i].no] )[ryu_val[i].at] = ryu_val[i].val ;
	for( i = 0 ; i < sizeof( ryu_time ) / sizeof( ryu_time[0] ) ; i ++ ){
		tbl = ( Uint32 * )( top + pl_w->char_ofs ) ;
		tbl = ( Uint32 * )( top + tbl[ryu_time[i].group] ) ;
		box_retime( pl_w, top + tbl[ryu_time[i].no], ryu_time[i].startup, ryu_time[i].recovery ) ;
	}
	for( i = 0 ; i < sizeof( ryu_rest ) / sizeof( ryu_rest[0] ) ; i ++ ){
		Uint8 *frame ;

		tbl = ( Uint32 * )( top + pl_w->char_ofs ) ;
		tbl = ( Uint32 * )( top + tbl[ryu_rest[i].group] ) ;
		frame = top + tbl[ryu_rest[i].no] + ryu_rest[i].from * 20 ;
		for( n = 0 ; n < 13 && ryu_rest[i].ctr[n] ; n ++ ) frame[n * 20 + 2] = ryu_rest[i].ctr[n] ;
	}
}

/****************************************************************/
/*			Zangief												*/
/*			ULTIMATE: the best of XvSF, MSHvSF and MvC1 per		*/
/*			move (damage, hit stop, block stun, knockback,		*/
/*			start-up and recovery), standing LP's faster		*/
/*			recovery, and the medium specials' attack rows		*/
/*			in the empty rows 0x1a to 0x1f (s_pl01.c uses them)	*/
/****************************************************************/
static const struct { Uint8 no, at, val ; } zan_val[] = {
	{ 0x00, R_DAMAGE, 7 },	/* standing LP: MvC1; was 6 */
	{ 0x01, R_DAMAGE, 13 }, { 0x01, R_STOP, 10 },	/* MP: MvC1, hit stop XvSF/MSHvSF; was 10, 11 */
	{ 0x02, R_DAMAGE, 19 }, { 0x02, R_STOP, 10 },	/* HP; was 18, 12 */
	{ 0x03, R_DAMAGE, 7 },	/* LK; was 6 */
	{ 0x04, R_DAMAGE, 13 }, { 0x04, R_STOP, 10 },	/* MK; was 10, 11 */
	{ 0x05, R_DAMAGE, 10 },	/* HK; was 9 */
	{ 0x19, R_DAMAGE, 12 }, { 0x19, R_STOP, 10 },	/* its second hit; was 9, 11 */
	{ 0x06, R_DAMAGE, 7 },	/* crouching LP; was 6 */
	{ 0x08, R_STOP, 10 },	/* HP; was 12 */
	{ 0x0a, R_DAMAGE, 12 }, { 0x0a, R_STOP, 10 },	/* MK; was 10, 11 */
	{ 0x0b, R_STOP, 10 },	/* HK; was 12 */
	{ 0x0d, R_DAMAGE, 11 },	/* jumping MP; was 10 */
	{ 0x0e, R_STOP, 10 }, { 0x0e, R_GUARD_TIME, 18 }, { 0x0e, R_POWER, 8 },	/* HP: XvSF; was 12, 14, 12 */
	{ 0x10, R_DAMAGE, 11 },	/* MK; was 10 */
	{ 0x11, R_STOP, 10 }, { 0x11, R_GUARD_TIME, 18 }, { 0x11, R_POWER, 8 },	/* HK: XvSF; was 12, 14, 10 */
	{ 0x12, R_STOP, 10 }, { 0x12, R_POWER, 8 },	/* HP with the stick forward; was 12, 12 */
	{ 0x13, R_DAMAGE, 11 }, { 0x13, R_GUARD_TIME, 18 },	/* MP with the stick up; was 10, 14 */
	{ 0x14, R_STOP, 10 }, { 0x14, R_POWER, 8 },	/* HP with the stick down; was 12, 9 */
	{ 0x15, R_DAMAGE, 13 },	/* the dive; was 10 */
	{ 0x17, R_DAMAGE, 14 }, { 0x17, R_STOP, 10 },	/* the stomp; was 10, 11 */
	{ 0x20, R_DAMAGE, 28 },	/* punch throw: XvSF; was 16 */
	{ 0x21, R_DAMAGE, 28 },	/* air throw: XvSF; was 16 */
	{ 0x25, R_DAMAGE, 38 }, { 0x26, R_DAMAGE, 40 },	/* Spinning Pile Driver, light and heavy: XvSF; was 30, 34 */
	{ 0x3d, R_DAMAGE, 26 }, { 0x3e, R_DAMAGE, 30 },	/* in the air: XvSF; was 24, 28 */
	{ 0x3c, R_DAMAGE, 26 },	/* Aerial Russian Slam, heavy: XvSF; was 22 */
	{ 0x3f, R_DAMAGE, 14 }, { 0x40, R_DAMAGE, 14 },	/* Flying Powerbomb's grab hit: XvSF; was 8 */
	{ 0x41, R_DAMAGE, 18 }, { 0x42, R_DAMAGE, 22 },	/* its slam: XvSF; was 16, 20 */
	{ 0x43, R_DAMAGE, 28 }, { 0x44, R_DAMAGE, 28 },	/* its slam after the run: XvSF; was 20, 24 */
	{ 0x34, R_DAMAGE, 16 }, { 0x34, R_STOP, 10 },	/* Double Lariat in the air: XvSF; was 12, 11 */
	{ 0x35, R_DAMAGE, 14 },	/* Quick Double Lariat in the air: XvSF; was 10 */
	{ 0x30, R_STOP, 10 }, { 0x30, R_POWER, 4 }, { 0x31, R_STOP, 10 }, { 0x31, R_POWER, 4 },	/* Banishing Flat: XvSF; was 12, 8 */
	{ 0x2b, R_DAMAGE, 9 }, { 0x2b, R_STOP, 4 },	/* Vodka Fire: MvC1/MSHvSF damage, MSHvSF hit stop; was 3, 6 */
	{ 0x45, R_DAMAGE, 10 }, { 0x46, R_DAMAGE, 10 },	/* Final Atomic Buster, all MSHvSF: the two slams; was 8 */
	{ 0x48, R_DAMAGE, 10 }, { 0x49, R_DAMAGE, 11 }, { 0x4a, R_DAMAGE, 12 }, { 0x4b, R_DAMAGE, 13 },	/* the spin hit by mashing; was 9 to 12 */
	{ 0x4c, R_DAMAGE, 26 }, { 0x4d, R_DAMAGE, 28 }, { 0x4e, R_DAMAGE, 30 }, { 0x4f, R_DAMAGE, 32 },	/* the last slam; was 20, 24, 26, 30 */
} ;

/* the mediums' rows: a copy of the light's, with the older games' medium damage (XvSF) */
static const struct { Uint8 no, from, dmg ; } zan_med_row[] = {
	{ 0x1a, 0x25, 39 },	/* Spinning Pile Driver */
	{ 0x1b, 0x3d, 28 },	/* in the air */
	{ 0x1c, 0x3b, 24 },	/* Aerial Russian Slam */
	{ 0x1d, 0x3f, 14 },	/* Flying Powerbomb's grab hit */
	{ 0x1e, 0x41, 20 },	/* its slam */
	{ 0x1f, 0x43, 28 },	/* its slam after the run */
} ;

/* the timings with ULTIMATE on: the shortest start-up and recovery of the three games before (XvSF/MSHvSF; MvC1's are
   this game's). Air normals and command normals keep this game's. 0 leaves it as it is */
static const struct {
	Uint8	group, no, startup, recovery ;
} zan_time[] = {
	{ 7, 2, 14, 0 },	/* standing HP; was 17 */
	{ 8, 0, 4, 0 }, { 8, 2, 0, 31 },	/* standing LK; was 5. HK recovery; was 32 */
	{ 9, 1, 9, 0 }, { 9, 2, 13, 0 },	/* crouching MP, HP; was 10, 15 */
	{ 10, 0, 6, 0 },	/* crouching LK; was 7 */
	{ Char_Special, 0, 4, 0 }, { Char_Special, 2, 4, 0 },	/* Double Lariat, Quick Double Lariat: XvSF; was 5 */
} ;

/*==============================================================*/
static void zan_set( PLAYER_WORK *pl_w )
{
	Uint8 *top = ( Uint8 * )pl_w->char_adrs ;
	Uint32 *tbl ;
	Uint8 *frame ;
	unsigned i ;

	if( !mod_ultimate( PL_ZANGIEF ) ) return ;
	for( i = 0 ; i < sizeof( zan_med_row ) / sizeof( zan_med_row[0] ) ; i ++ ){
		memcpy( &pl_w->hit_data_tbl[zan_med_row[i].no], &pl_w->hit_data_tbl[zan_med_row[i].from], 28 ) ;
		( ( Uint8 * )&pl_w->hit_data_tbl[zan_med_row[i].no] )[R_DAMAGE] = zan_med_row[i].dmg ;
	}
	for( i = 0 ; i < sizeof( zan_val ) / sizeof( zan_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[zan_val[i].no] )[zan_val[i].at] = zan_val[i].val ;
	/* standing LP: its fifth frame is 4 long, as in that game; was 6 */
	tbl = ( Uint32 * )( top + pl_w->char_ofs ) ;
	tbl = ( Uint32 * )( top + tbl[Char_Stand_P] ) ;
	frame = top + tbl[0] ;
	frame[4 * 20 + 2] = 4 ;
	for( i = 0 ; i < sizeof( zan_time ) / sizeof( zan_time[0] ) ; i ++ ){
		tbl = ( Uint32 * )( top + pl_w->char_ofs ) ;
		tbl = ( Uint32 * )( top + tbl[zan_time[i].group] ) ;
		box_retime( pl_w, top + tbl[zan_time[i].no], zan_time[i].startup, zan_time[i].recovery ) ;
	}
}

/****************************************************************/
/*			Morrigan											*/
/*			She was only in the first Marvel vs. Capcom before	*/
/*			this. ULTIMATE: its damage where it is higher, the	*/
/*			medium Shadow Blade, and Eternal Slumber, whose		*/
/*			pictures this game kept and whose code it lost		*/
/*			(s_pl03.c, shl03_04.c)								*/
/****************************************************************/
static const Sint32 mori_char[] = {
	/* MORI_BLADE_M: the medium Shadow Blade */
	CG_FRAME( 0, 0, 1, 0, 486, 0x90, 0x00, ATK, 0, 0, 0, 0, 0, 0x00, 0x30 ),
	CG_FRAME( 0, 0, 2, 0, 487, 0x90, 0x00, ATK | 0x10, 0, 0x15, 0, 0, 0, 0x00, 0x30 ),
	CG_FRAME( 0, 0, 2, 0, 488, 0x90, 0x00, ATK, 0, 0, 0, 0, 0, 0x00, 0x33 ),
	CG_FRAME( 0, 1, 4, 0, 489, 0x90, 0x2a, ATK | 0x19, 1, 0, 0, 0, 0, 0x00, 0x34 ),
	CG_FRAME( 0, 1, 12, 0, 489, 0x90, 0x2a, ATK, 2, 0, 0, 0, 0, 0x00, 0x34 ),
	CG_FRAME( 0, 1, 4, 0, 489, 0x90, 0x2a, ATK, 0, 0, 0, 0, 0, 0x00, 0x47 ),
	CG_FRAME( 0, 0, 4, END_OF_DATA, 489, 0x90, 0x2a, ATK, 0, 0, 0, 0, 0, 0x00, 0x47 ),
	NEXT( 0 ),
	/* MORI_JBLADE_M: in the air */
	CG_FRAME( 0, 0, 4, 0, 553, 0x90, 0x20, ATK, 0, 0, 0, 0, 0, 0x00, 0x30 ),
	CG_FRAME( 0, 0, 2, 0, 554, 0x90, 0x20, ATK | 0x10, 0, 0x15, 0, 0, 0, 0x00, 0x30 ),
	CG_FRAME( 0, 0, 2, 0, 555, 0x90, 0x20, ATK, 0, 0, 0, 0, 0, 0x00, 0x33 ),
	CG_FRAME( 0, 1, 4, 0, 556, 0x90, 0x2a, ATK | 0x19, 0, 0, 0, 0, 0, 0x00, 0x34 ),
	CG_FRAME( 0, 1, 12, 0, 556, 0x90, 0x2a, ATK, 0, 0, 0, 0, 0, 0x00, 0x34 ),
	CG_FRAME( 0, 1, 4, 0, 556, 0x90, 0x2a, ATK, 0, 0, 0, 0, 0, 0x00, 0x47 ),
	CG_FRAME( 0, 0, 4, END_OF_DATA, 556, 0x90, 0x2a, ATK, 0, 0, 0, 0, 0, 0x00, 0x47 ),
	NEXT( 36 ),
	/* MORI_SLUM_POSE: before the flash */
	CG_FRAME( 0, 0, 2, 0, 71, 0x80, 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x01 ),
	CG_FRAME( 0, 0, 16, 0, 639, 0x80, 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x01 ),
	CG_FRAME( 0, 0, 8, END_OF_DATA, 640, 0x80, 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x5d ),
	NEXT( 72 ),
	/* MORI_SLUM_RISE: she rises while the first number is set, and waits on the last frame. The 1 near the end: Lilith and the bats show */
	CG_FRAME( 1, 0, 1, 0, 640, 0x80, 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x5d ),
	CG_FRAME( 1, 0, 2, 0, 639, 0x80, 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x5d ),
	CG_FRAME( 1, 0, 8, 0, 641, 0x80, 0x20, 0, 1, 0, 0, 0, 0, 0x00, 0x5d ),
	CG_FRAME( 1, 0, 8, 0, 642, 0x80, 0x20, 0, 1, 0, 0, 0, 0, 0x00, 0x5d ),
	CG_FRAME( 0, 0, 8, 0, 643, 0x80, 0x20, 0, 1, 0, 0, 0, 0, 0x00, 0x5d ),
	CG_FRAME( 0, 0, 8, 0, 644, 0x80, 0x20, 0, 1, 0, 0, 0, 0, 0x00, 0x5d ),
	CG_FRAME( 0, 1, 8, END_OF_DATA, 644, 0x80, 0x20, 0, 1, 0, 0, 0, 0, 0x00, 0x5d ),
	NEXT( 118 ),
	/* MORI_HEART: the heart, beating */
	CG_FRAME( 0, 0, 1, 0, 921, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x4e ),
	CG_FRAME( 0, 0, 6, 0, 922, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x4e ),
	CG_FRAME( 0, 0, 8, 0, 923, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x4e ),
	CG_FRAME( 0, 0, 11, 0, 924, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x4e ),
	CG_FRAME( 0, 0, 8, 0, 923, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x4e ),
	CG_FRAME( 0, 0, 6, 0, 922, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x4e ),
	CG_FRAME( 0, 0, 1, END_OF_DATA, 921, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x4e ),
	NEXT( 124 ),
	/* MORI_HEART_HIT: it bursts */
	CG_FRAME( 0, 0, 4, 0, 925, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 4, 0, 926, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 4, 0, 927, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 4, 0, 928, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 4, 0, 929, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 4, END_OF_DATA, 930, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	NEXT( 160 ),
	/* MORI_CURTAIN_CLOSE: the curtain */
	CG_FRAME( 0, 0, 4, 0, 903, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 4, 0, 904, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 4, 0, 905, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 4, 0, 906, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 4, 0, 907, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 4, 0, 908, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 4, END_OF_DATA, 909, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	NEXT( 191 ),
	/* MORI_CURTAIN_SHUT: shut */
	CG_FRAME( 0, 0, 32, END_OF_DATA, 909, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	NEXT( 227 ),
	/* MORI_CURTAIN_OPEN: it opens */
	CG_FRAME( 0, 0, 32, 0, 909, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 4, 0, 910, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 4, 0, 911, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 4, 0, 912, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 4, 0, 913, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 4, 0, 914, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 4, 0, 915, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 4, END_OF_DATA, 916, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	NEXT( 233 ),
	/* MORI_SLUM_SCENE + 0: the scene */
	CG_FRAME( 0, 0, 6, END_OF_DATA, 651, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x22, 0x00 ),
	NEXT( 274 ),
	/* MORI_SLUM_SCENE + 1: the same */
	CG_FRAME( 0, 0, 6, END_OF_DATA, 652, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x23, 0x00 ),
	NEXT( 280 ),
	/* MORI_SLUM_SCENE + 2: the same */
	CG_FRAME( 0, 0, 6, END_OF_DATA, 655, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x26, 0x00 ),
	NEXT( 286 ),
	/* MORI_SLUM_SCENE + 3: the same */
	CG_FRAME( 0, 0, 6, END_OF_DATA, 661, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x2c, 0x00 ),
	NEXT( 292 ),
	/* MORI_SLUM_SCENE + 4: the same */
	CG_FRAME( 0, 0, 6, END_OF_DATA, 663, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x2e, 0x00 ),
	NEXT( 298 ),
	/* MORI_SLUM_SCENE + 5: she goes to him */
	CG_FRAME( 1, 0, 6, END_OF_DATA, 666, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x31, 0x00 ),
	NEXT( 304 ),
	/* MORI_SLUM_SCENE + 6: the same */
	CG_FRAME( 0, 0, 6, END_OF_DATA, 668, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x33, 0x00 ),
	NEXT( 310 ),
	/* MORI_SLUM_SCENE + 7: the same */
	CG_FRAME( 0, 0, 6, END_OF_DATA, 664, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x2f, 0x00 ),
	NEXT( 316 ),
	/* MORI_SLUM_LAND: she lands */
	CG_FRAME( 0, 0, 2, 0, 134, 0x80, 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x01 ),
	CG_FRAME( 0, 0, 6, 0, 135, 0x80, 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x01 ),
	CG_FRAME( 0, 0, 5, 0, 136, 0x80, 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x01 ),
	CG_FRAME( 0, 0, 4, 0, 612, 0x80, 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x01 ),
	CG_FRAME( 0, 0, 4, 0, 613, 0x80, 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x01 ),
	CG_FRAME( 0, 0, 4, 0, 614, 0x80, 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x01 ),
	CG_FRAME( 0, 0, 4, 0, 615, 0x80, 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x01 ),
	CG_FRAME( 0, 0, 4, 0, 616, 0x80, 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x01 ),
	CG_FRAME( 0, 0, 4, 0, 617, 0x80, 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x01 ),
	CG_FRAME( 0, 0, 4, 0, 618, 0x80, 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x01 ),
	CG_FRAME( 0, 0, 4, 0, 619, 0x80, 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x01 ),
	CG_FRAME( 0, 0, 4, 0, 620, 0x80, 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x01 ),
	CG_FRAME( 0, 0, 10, END_OF_DATA, 621, 0x80, 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x01 ),
	NEXT( 322 ),
	/* MORI_SLUM_END: after the scene */
	CG_FRAME( 0, 0, 2, 0, 134, 0x80, 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x01 ),
	CG_FRAME( 0, 0, 6, 0, 135, 0x80, 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x01 ),
	CG_FRAME( 0, 0, 5, 0, 136, 0x80, 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x01 ),
	CG_FRAME( 0, 0, 4, 0, 612, 0x80, 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x01 ),
	CG_FRAME( 0, 0, 4, 0, 613, 0x80, 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x01 ),
	CG_FRAME( 0, 0, 4, 0, 614, 0x80, 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x01 ),
	CG_FRAME( 0, 0, 4, 0, 615, 0x80, 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x01 ),
	CG_FRAME( 0, 0, 4, 0, 616, 0x80, 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x01 ),
	CG_FRAME( 0, 0, 4, 0, 617, 0x80, 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x01 ),
	CG_FRAME( 0, 0, 4, 0, 618, 0x80, 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x01 ),
	CG_FRAME( 0, 0, 4, 0, 619, 0x80, 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x01 ),
	CG_FRAME( 0, 0, 4, 0, 620, 0x80, 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x01 ),
	CG_FRAME( 0, 0, 32, END_OF_DATA, 621, 0x80, 0x00, 0, 0, 0, 0, 0, 0, 0x00, 0x01 ),
	NEXT( 388 ),
	/* MORI_LILITH: beside her */
	CG_FRAME( 0, 0, 6, 0, 645, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 4, 0, 646, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 4, 0, 650, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 28, 0, 647, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 8, 0, 650, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 6, END_OF_DATA, 646, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	NEXT( 454 ),
	/* MORI_BED_BACK: the bats behind them */
	CG_FRAME( 0, 0, 4, 0, 931, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 4, 0, 932, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 4, 0, 933, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 4, END_OF_DATA, 934, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	NEXT( 485 ),
	/* MORI_BED_FRONT: and before them */
	CG_FRAME( 0, 0, 4, 0, 935, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 4, 0, 936, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 4, 0, 937, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 4, END_OF_DATA, 938, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	NEXT( 506 ),
	/* MORI_BEAT + 0: a small heart, beating */
	CG_FRAME( 0, 0, 3, 0, 918, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 5, 0, 919, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 16, 0, 920, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 5, 0, 919, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 3, END_OF_DATA, 918, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	NEXT( 527 ),
	/* MORI_BEAT + 1: a small heart, beating */
	CG_FRAME( 0, 0, 5, 0, 919, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 16, 0, 920, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 5, 0, 919, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 3, 0, 918, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 3, END_OF_DATA, 918, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	NEXT( 553 ),
	/* MORI_BEAT + 2: a small heart, beating */
	CG_FRAME( 0, 0, 16, 0, 920, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 5, 0, 919, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 3, 0, 918, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 3, 0, 918, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 5, END_OF_DATA, 919, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	NEXT( 579 ),
	/* MORI_BEAT + 3: a small heart, beating */
	CG_FRAME( 0, 0, 5, 0, 919, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 3, 0, 918, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 3, 0, 918, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 5, 0, 919, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	CG_FRAME( 0, 0, 16, END_OF_DATA, 920, 0x80, 0xff, 0, 0, 0, 0, 0, 0, 0x00, 0x00 ),
	NEXT( 605 ),
} ;
#define MORI_CNT	( sizeof( mori_char ) / sizeof( mori_char[0] ) )

/* where each starts, by its number in the group */
static const Uint16 mori_tbl[] = {
	0, 36, 72, 88, 124, 160, 191, 227, 233, 274, 280, 286, 292, 298, 304, 310, 316, 322, 388,
	454, 485, 506, 527, 553, 579, 605
} ;

static const struct { Uint8 no, at, val ; } mori_val[] = {
	{ 0x00, R_DAMAGE, 4 },	/* standing LP; was 3 */
	{ 0x01, R_DAMAGE, 8 },	/* MP; was 6 */
	{ 0x02, R_DAMAGE, 15 },	/* HP; was 12 */
	{ 0x03, R_DAMAGE, 5 },	/* LK; was 3 */
	{ 0x04, R_DAMAGE, 9 },	/* MK; was 6 */
	{ 0x05, R_DAMAGE, 16 },	/* HK; was 12 */
	{ 0x07, R_DAMAGE, 7 },	/* crouching MP; was 6 */
	{ 0x09, R_DAMAGE, 4 },	/* LK; was 3 */
	{ 0x0a, R_DAMAGE, 7 },	/* MK; was 6 */
	{ 0x0b, R_DAMAGE, 13 },	/* HK; was 12 */
	{ 0x0c, R_DAMAGE, 4 },	/* jumping LP; was 3 */
	{ 0x0d, R_DAMAGE, 8 },	/* MP; was 6 */
	{ 0x0e, R_DAMAGE, 13 },	/* HP; was 12 */
	{ 0x0f, R_DAMAGE, 4 },	/* LK; was 3 */
	{ 0x10, R_DAMAGE, 8 },	/* MK; was 6 */
	{ 0x11, R_DAMAGE, 15 },	/* HK; was 12 */
	{ 0x11, R_POWER, 8 },	/* and it knocks back less; was 11 */
	{ 0x12, R_DAMAGE, 15 },	/* HK with the stick down; was 12 */
	{ 0x1a, R_DAMAGE, 5 },	/* a light hit that no move of hers is seen to use; was 3 */
	{ 0x1b, R_DAMAGE, 4 },	/* crouching LP's second hit; was 3 */
	{ 0x1c, R_DAMAGE, 15 },	/* crouching HP with the stick back; was 12 */
	{ 0x3f, R_DAMAGE, 15 },	/* Darkness Illusion in the air; was 11 */
	{ 0x44, R_DAMAGE, 12 },	/* its last hit; was 11 */
	{ 0x45, R_DAMAGE, 5 },	/* Finishing Shower; was 4 */
	{ 0x46, R_DAMAGE, 5 },	/* its shots' heads; was 4 */
	{ 0x47, R_DAMAGE, 4 },	/* its shots' tails and bursts; was 2 */
	/* Eternal Slumber: the end of the scene, as strong as in that game (three levels). A hyper combo's hit, not a throw's */
	{ pl03_at_slumber, R_DAMAGE, 40 }, { pl03_at_slumber, R_KIND, 0x20 },
	/* he lies there as long as in that game, and can't recover from it early (reaction 21), so she is up first */
	{ pl03_at_slumber, R_DOWN, 60 }, { pl03_at_slumber, R_TYPE, 21 },
	/* its heart: a shot that can't be guarded */
	{ pl03_at_slumber_heart, R_DAMAGE, 2 }, { pl03_at_slumber_heart, R_KIND, 0x28 }, { pl03_at_slumber_heart, R_METER, 0 },
} ;

/* rows this game leaves empty: a copy of another, with that game's damage */
static const struct { Uint8 no, from, dmg ; } mori_row[] = {
	{ pl03_at_slumber, 0x20, 40 },
	{ pl03_at_slumber_heart, 0x37, 2 },
	{ pl03_at_blade_m, 0x31, 12 },	/* the medium Shadow Blade */
	{ pl03_at_blade_m + 1, 0x32, 5 },
	{ pl03_at_blade_m + 2, 0x33, 5 },
	{ pl03_at_jblade_m, 0x35, 11 },	/* in the air */
} ;

static Sint32 mori_buff[8][MORI_CNT] ;
static Uint32 mori_group[8][MORI_MOD_CNT] ;

/* Eternal Slumber's poses are for these places of the grip table. Only some of the characters have theirs (the ones of
   the game it comes from), so the others take Ryu's */
#define SLUM_GRIP		0x22
#define SLUM_GRIP_CNT	21

/*==============================================================*/
static void mori_set( PLAYER_WORK *pl_w, int no )
{
	Sint32 *buff = mori_buff[no & 7] ;
	Uint32 *group = mori_group[no & 7] ;
	Uint8 *top = ( Uint8 * )pl_w->char_adrs ;
	Uint8 *grip, *from = ( Uint8 * )&pl_w->catch_pos_tbl[PL_RYU][SLUM_GRIP] ;
	unsigned i, n ;

	for( i = 0 ; i < MORI_CNT ; i += 5 ){
		for( n = 0 ; n < 5 && i + n < MORI_CNT ; n ++ ) buff[i + n] = mori_char[i + n] ;
		if( ( ( const Uint8 * )&mori_char[i] )[3] & 0x80 ){	/* its last frame: the word after it */
			buff[i + 5] = ( Sint32 )( ( Uint8 * )&buff[mori_char[i + 5]] - top ) ;
			i ++ ;
		}
	}
	/* a group of her own: the data's 28th has nothing in it */
	for( i = 0 ; i < MORI_MOD_CNT ; i ++ ) group[i] = ( Uint32 )( ( Uint8 * )&buff[mori_tbl[i]] - top ) ;
	( ( Uint32 * )( top + pl_w->char_ofs ) )[Char_Mori_Mod] = ( Uint32 )( ( Uint8 * )group - top ) ;
	for( i = 0 ; i < 0x3b ; i ++ ){
		grip = ( Uint8 * )&pl_w->catch_pos_tbl[i][SLUM_GRIP] ;
		for( n = 0 ; n < SLUM_GRIP_CNT * sizeof( CATCH_POS ) && !grip[n] ; n ++ ) ;
		if( n == SLUM_GRIP_CNT * sizeof( CATCH_POS ) ) memcpy( grip, from, n ) ;
	}
	if( !mod_ultimate( PL_MORRIGAN ) ) return ;
	for( i = 0 ; i < sizeof( mori_row ) / sizeof( mori_row[0] ) ; i ++ ){
		memcpy( &pl_w->hit_data_tbl[mori_row[i].no], &pl_w->hit_data_tbl[mori_row[i].from], 28 ) ;
		( ( Uint8 * )&pl_w->hit_data_tbl[mori_row[i].no] )[R_DAMAGE] = mori_row[i].dmg ;
	}
	for( i = 0 ; i < sizeof( mori_val ) / sizeof( mori_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[mori_val[i].no] )[mori_val[i].at] = mori_val[i].val ;
}

/****************************************************************/
/*			A player's data was loaded							*/
/****************************************************************/
void mod_moves_set( PLAYER_WORK *pl_w, int no )
{
	if( pl_w->load_type == PL_CHUN_LI ) chun_set( pl_w, no ) ;
	if( pl_w->load_type == PL_WOLVERINE ) wolv_set( pl_w, no ) ;
	if( pl_w->load_type == PL_BONE_WOLVERINE ) bone_set( pl_w ) ;
	if( pl_w->load_type == PL_GAMBIT ) gamb_set( pl_w, no ) ;
	if( pl_w->load_type == PL_RYU ) ryu_set( pl_w, no ) ;
	if( pl_w->load_type == PL_ZANGIEF ) zan_set( pl_w ) ;
	if( pl_w->load_type == PL_MORRIGAN ) mori_set( pl_w, no ) ;
}
