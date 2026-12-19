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

/* where Marvel vs. Capcom's attack rows differ: the row, the byte of its HIT_DATA and that game's value. The launcher, the
   snapback and the tag kick stay this game's */
#define R_DAMAGE	0
#define R_TYPE	1
#define R_STUN	4
#define R_POWER	9
#define R_JUG	15
#define R_GUARD_TIME	20
static const struct {
	Uint8	no, at, val ;
} chun_val[] = {
	{ 0x00, R_DAMAGE, 4 },	/* standing normals; was 3 */
	{ 0x01, R_DAMAGE, 7 },	/* was 6 */
	{ 0x02, R_DAMAGE, 13 },	/* was 12 */
	{ 0x03, R_DAMAGE, 4 },	/* was 3 */
	{ 0x04, R_DAMAGE, 8 },	/* was 6 */
	{ 0x05, R_DAMAGE, 13 },	/* was 12 */
	{ 0x06, R_DAMAGE, 4 },	/* crouching; was 3 */
	{ 0x07, R_DAMAGE, 7 },	/* was 6 */
	{ 0x09, R_DAMAGE, 4 },	/* was 3 */
	{ 0x0a, R_DAMAGE, 9 },	/* was 6 */
	{ 0x0b, R_DAMAGE, 13 },	/* was 12 */
	{ 0x0b, R_JUG, 100 },	/* was 90 */
	{ 0x0d, R_DAMAGE, 7 },	/* was 6 */
	{ 0x0e, R_DAMAGE, 13 },	/* was 12 */
	{ 0x0f, R_DAMAGE, 4 },	/* was 3 */
	{ 0x10, R_DAMAGE, 8 },	/* was 6 */
	{ 0x12, R_DAMAGE, 14 },	/* the axe kick; was 12 */
	{ 0x13, R_DAMAGE, 8 },	/* head stomp; was 10 */
	{ 0x19, R_DAMAGE, 7 },	/* the jumping HK's two halves; was 6 */
	{ 0x1a, R_DAMAGE, 13 },	/* was 8 */
	{ 0x20, R_DAMAGE, 14 },	/* throws; was 16 */
	{ 0x20, R_STUN, 4 },	/* was 0 */
	{ 0x21, R_DAMAGE, 14 },	/* was 16 */
	{ 0x21, R_STUN, 4 },	/* was 0 */
	{ 0x30, R_DAMAGE, 15 },	/* Kikouken; was 12 */
	{ 0x33, R_DAMAGE, 8 },	/* Tenshoukyaku; was 6 */
	{ 0x34, R_DAMAGE, 8 },	/* was 7 */
	{ 0x37, R_DAMAGE, 8 },	/* was 5 */
	{ 0x38, R_DAMAGE, 8 },	/* was 5 */
	{ 0x39, R_DAMAGE, 20 },	/* Sen'en Shuu; was 16 */
	{ 0x3b, R_DAMAGE, 20 },	/* was 16 */
	{ 0x40, R_DAMAGE, 5 },	/* Kikoushou; was 4 */
	{ 0x41, R_DAMAGE, 28 },	/* was 20 */
	{ 0x46, R_GUARD_TIME, 16 },	/* Senretsu Kyaku's last kick; was 0 */
	{ 0x4b, R_TYPE, 1 },	/* Hazan Tenshoukyaku; was 65 */
	{ 0x4b, R_POWER, 0 },	/* was 5 */
	{ 0x4c, R_DAMAGE, 14 },	/* was 10 */
	{ 0x4c, R_TYPE, 2 },	/* was 66 */
	{ 0x4d, R_JUG, 90 },	/* Hyakuretsukyaku; was 10 */
	{ 0x4e, R_JUG, 90 },	/* was 10 */
	{ 0x4f, R_JUG, 90 },	/* was 10 */
	{ 0x53, R_JUG, 90 },	/* was 10 */
	{ 0x54, R_JUG, 90 },	/* was 10 */
	{ 0x55, R_JUG, 90 },	/* was 10 */
	{ 0x59, R_DAMAGE, 14 },	/* the palm shot; was 12 */
	{ 0x59, R_JUG, 90 },	/* was 50 */
	{ 0x5a, R_JUG, 90 },	/* was 60 */
	{ 0x63, R_TYPE, 1 },	/* Hazan Tenshoukyaku's first kicks; was 65 */
	{ 0x63, R_POWER, 0 },	/* was 10 */
} ;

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
}

/****************************************************************/
/*			A player's data was loaded							*/
/****************************************************************/
void mod_moves_set( PLAYER_WORK *pl_w, int no )
{
	if( pl_w->load_type == PL_CHUN_LI ) chun_set( pl_w, no ) ;
}
