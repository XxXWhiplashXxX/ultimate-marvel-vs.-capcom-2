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
#include "pl1e_def.h"
#include "pl1c_def.h"
#include "pl03_def.h"
#include "pl2e_def.h"
#include "pl33_def.h"
#include "pl0e_def.h"
#include "pl0b_def.h"
#include "pl06_def.h"
#include "pl0c_def.h"
#include "pl0d_def.h"
#include "pl37_def.h"
#include "pl27_def.h"
#include "pl22_def.h"
#include "pl26_def.h"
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
/* joseph's rule for every character: air normals and launchers keep MvC2's knockback (no R_VECTOR or R_POWER on
   their rows); the one exception is Ryu's air MP, the first Marvel vs. Capcom's */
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
	{ 0x0e, R_DAMAGE, 15 },	/* Jumping HP: MvC1; was 10 */
	{ 0x0e, R_STOP, 10 },	/* Jumping HP: XvSF/MSHvSF; was 12 */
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
	/* Bone Claw's in this game, where they are the highest of all */
	{ 0x13, R_DAMAGE, 13 },	/* Jumping down + HK (dive kick); was 12 */
	{ 0x52, R_DAMAGE, 16 },	/* Drill Claw; was 15 */
	{ 0x53, R_DAMAGE, 16 },	/* Drill Claw; was 15 */
	{ 0x54, R_DAMAGE, 16 },	/* Drill Claw; was 15 */
	{ 0x55, R_DAMAGE, 16 },	/* Drill Claw; was 15 */
	{ 0x56, R_DAMAGE, 16 },	/* Drill Claw; was 15 */
	{ 0x57, R_DAMAGE, 16 },	/* Drill Claw; was 15 */
	{ 0x58, R_DAMAGE, 16 },	/* Drill Claw; was 15 */
	{ 0x59, R_DAMAGE, 16 },	/* Drill Claw; was 15 */
	{ 0x5a, R_DAMAGE, 18 },	/* Berserker Slash; was 16 */
	{ 0x5b, R_DAMAGE, 18 },	/* Berserker Slash; was 16 */
	{ 0x5c, R_DAMAGE, 18 },	/* Berserker Slash; was 16 */
	{ 0x61, R_DAMAGE, 7 },	/* Berserker Charge; was 5 */
	/* X-Men vs. Street Fighter's (joseph's yes, 2026-12-22) */
	{ 0x3c, R_DAMAGE, 5 },	/* Berserker Barrage, the repeated hits; was 3 */
	{ 0x3e, R_DAMAGE, 5 },	/* Berserker Barrage, the repeated hits; was 3 */
	{ 0x40, R_DAMAGE, 5 },	/* Berserker Barrage, the repeated hits; was 3 */
	{ 0x4d, R_DAMAGE, 5 },	/* Tornado Claw, the spins; was 3 */
	{ 0x4f, R_DAMAGE, 5 },	/* Tornado Claw, the spins; was 3 */
	{ 0x51, R_DAMAGE, 5 },	/* Tornado Claw, the spins; was 3 */
} ;

/* the timings with ULTIMATE on (Bone Claw's only; Wolverine has the damage and keeps this game's timings): the shortest start-up (to the first
   frame with an attack box) and recovery (after the last) of X-Men vs. Street Fighter, Marvel Super Heroes vs. Street
   Fighter and the first Marvel vs. Capcom. Air normals and command normals keep this game's. 0 leaves it as it is */
static const struct {
	Uint8	group, no, startup, recovery ;
} bone_time[] = {
	{ 7, 2, 0, 30 },	/* standing HP. Standing MP keeps its recovery: its frames are the window for pressing again */
	{ 8, 0, 0, 4 }, { 8, 1, 3, 0 }, { 8, 2, 6, 20 },	/* standing LK, MK, HK */
	{ 9, 0, 0, 7 }, { 9, 2, 13, 0 },	/* crouching LP, HP */
	{ 10, 0, 4, 4 }, { 10, 1, 0, 12 },	/* crouching LK, MK */
} ;

static void bone_retime( PLAYER_WORK *pl_w )
{
	Uint8 *top = ( Uint8 * )pl_w->char_adrs ;
	Uint32 *tbl ;
	unsigned i ;

	for( i = 0 ; i < sizeof( bone_time ) / sizeof( bone_time[0] ) ; i ++ ){
		tbl = ( Uint32 * )( top + pl_w->char_ofs ) ;
		tbl = ( Uint32 * )( top + tbl[bone_time[i].group] ) ;
		box_retime( pl_w, top + tbl[bone_time[i].no], bone_time[i].startup, bone_time[i].recovery ) ;
	}
}

/* both Wolverines' */
static void wolv_loop( PLAYER_WORK *pl_w )
{
	Uint8 *top = ( Uint8 * )pl_w->char_adrs ;
	Uint32 *tbl ;

	/* the medium punch's second swipe, standing and jumping, can be pressed again: type 2 goes back to the first */
	tbl = ( Uint32 * )( top + pl_w->char_ofs ) ;
	( top + ( ( Uint32 * )( top + tbl[7] ) )[4] )[5 * 20 + 1] = 2 ;		/* its frames 9 to 20 */
	( top + ( ( Uint32 * )( top + tbl[11] ) )[4] )[3 * 20 + 1] = 2 ;	/* 9 to 22 */
	( top + ( ( Uint32 * )( top + tbl[11] ) )[4] )[4 * 20 + 1] = 2 ;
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
	wolv_loop( pl_w ) ;
}

/****************************************************************/
/*			Bone Claw Wolverine									*/
/*			The fast one, with this game's own damage. His		*/
/*			medium specials' animations are all still here		*/
/****************************************************************/
static const struct { Uint8 no, at, val ; } bone_val[] = {
	/* Wolverine's older games' best, but for the damage: his is this game's own, and Wolverine has the high one */
	{ 0x02, R_STOP, 10 },	/* Standing HP: XvSF/MSHvSF; was 12 */
	{ 0x05, R_STOP, 10 },	/* Standing HK: XvSF/MSHvSF/MvC1; was 12 */
	{ 0x0a, R_STOP, 10 },	/* Crouching MK: XvSF/MSHvSF; was 11 */
	{ 0x0e, R_STOP, 10 },	/* Jumping HP: XvSF/MSHvSF; was 12 */
	{ 0x11, R_STOP, 10 },	/* Jumping HK: XvSF/MSHvSF; was 12 */
	{ 0x12, R_STOP, 10 },	/* Forward + crouching HP (claw slide): MSHvSF; was 12 */
	{ 0x13, R_STOP, 10 },	/* Jumping down + HK (dive kick): MSHvSF; was 12 */
	{ 0x14, R_STOP, 10 },	/* Launcher: XvSF/MSHvSF/MvC1; was 12 */
	{ 0x1b, R_STOP, 10 },	/* Standing MK, second hit (press again): XvSF/MSHvSF; was 11 */
	{ 0x1c, R_STOP, 10 },	/* Standing MP, second hit (press again): XvSF/MSHvSF; was 11 */
	{ 0x1d, R_GUARD_TIME, 14 },	/* Jumping MP, second hit: XvSF/MSHvSF; was 11 */
	{ 0x20, R_METER, 8 },	/* Punch throw, the throw meter: XvSF/MSHvSF; was 4 */
	{ 0x21, R_METER, 8 },	/* Punch throw, mashed hits meter: XvSF/MSHvSF; was 1 */
	{ 0x22, R_METER, 8 },	/* Kick throw (jumps up with them), the throw meter: XvSF/MSHvSF; was 4 */
	{ 0x23, R_METER, 8 },	/* Kick throw (jumps up with them), slam down meter: XvSF/MSHvSF; was 1 */
	{ 0x24, R_METER, 8 },	/* Kick throw (jumps up with them), mashed hits meter: XvSF/MSHvSF; was 1 */
	{ 0x25, R_METER, 8 },	/* Air throw, the throw meter: XvSF/MSHvSF; was 4 */
	{ 0x26, R_METER, 8 },	/* Air throw, mashed hits meter: XvSF/MSHvSF; was 1 */
	/* the mediums from before */
	{ 0x50, R_DAMAGE, 14 },	/* medium, a row that nothing used, as Wolverine's; was 18 */
	{ 0x4f, R_VECTOR, 29 },	/* was 30 */
	{ 0x51, R_VECTOR, 30 },	/* was 29: the two are the other way round there */
} ;

static void bone_set( PLAYER_WORK *pl_w )
{
	unsigned i ;

	if( !mod_ultimate( PL_BONE_WOLVERINE ) ) return ;
	for( i = 0 ; i < sizeof( bone_val ) / sizeof( bone_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[bone_val[i].no] )[bone_val[i].at] = bone_val[i].val ;
	bone_retime( pl_w ) ;
	wolv_loop( pl_w ) ;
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
	{ 0x0e, R_STOP, 10 }, { 0x0e, R_GUARD_TIME, 18 },	/* HP: XvSF; was 12, 14, 12 */
	{ 0x10, R_DAMAGE, 11 },	/* MK; was 10 */
	{ 0x11, R_STOP, 10 }, { 0x11, R_GUARD_TIME, 18 },	/* HK: XvSF; was 12, 14, 10 */
	{ 0x12, R_STOP, 10 },	/* HP with the stick forward; was 12, 12 */
	{ 0x13, R_DAMAGE, 11 }, { 0x13, R_GUARD_TIME, 18 },	/* MP with the stick up; was 10, 14 */
	{ 0x14, R_STOP, 10 },	/* HP with the stick down; was 12, 9 */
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
	/* Hyper Lariat's spin on its own (s_pl01.c's ZAN_AT_LARIAT_H): the team hyper's, with a knock-back that keeps them in
	   it, so its last hit lands; was 4 */
	memcpy( &pl_w->hit_data_tbl[0x39], &pl_w->hit_data_tbl[0x37], 28 ) ;
	( ( Uint8 * )&pl_w->hit_data_tbl[0x39] )[R_POWER] = 1 ;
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
/*			Captain Commando									*/
/*			The damage of the first Marvel vs. Capcom, the only	*/
/*			game before this one that he is in, where it is		*/
/*			higher. The rows and animations of his medium		*/
/*			specials are still in this game's data				*/
/*			(s_pl38.c and shl38_00.c play them)					*/
/****************************************************************/
static const struct { Uint8 no, at, val ; } comm_val[] = {
	{ 0x00, R_DAMAGE, 7 },	/* standing LP; was 4 */
	{ 0x01, R_DAMAGE, 10 },	/* MP; was 7 */
	{ 0x02, R_DAMAGE, 18 },	/* HP; was 13 */
	{ 0x03, R_DAMAGE, 5 },	/* LK; was 4 */
	{ 0x04, R_DAMAGE, 9 },	/* MK; was 7 */
	{ 0x19, R_DAMAGE, 15 },	/* HK; was 12 */
	{ 0x06, R_DAMAGE, 7 },	/* crouching LP; was 4 */
	{ 0x07, R_DAMAGE, 9 },	/* MP; was 6 */
	{ 0x08, R_DAMAGE, 16 },	/* HP; was 13 */
	{ 0x09, R_DAMAGE, 5 },	/* LK; was 4 */
	{ 0x0a, R_DAMAGE, 10 },	/* MK; was 7 */
	{ 0x0b, R_DAMAGE, 14 },	/* HK; was 13 */
	{ 0x0c, R_DAMAGE, 5 },	/* jumping LP; was 4 */
	{ 0x0d, R_DAMAGE, 8 },	/* MP; was 7 */
	{ 0x26, R_DAMAGE, 5 },	/* the helper's hits in his punch throw; was 4 */
	{ 0x40, R_DAMAGE, 36 },	/* Captain Storm's last hit, when it catches the opponent; was 20 */
} ;

/* the medium Captain Corridor: this game's animations of it are the heavy's, so they get that game's lengths */
static const struct { Uint8 no, frame, ctr ; } comm_ctr[] = {
	{ 7, 2, 5 }, { 7, 8, 28 },	/* his; were 6 and 32 */
	{ 22, 9, 2 },	/* the sparks at its sides; was 3 */
} ;

/*==============================================================*/
static void comm_set( PLAYER_WORK *pl_w )
{
	Uint8 *top = ( Uint8 * )pl_w->char_adrs ;
	Uint32 *tbl ;
	unsigned i ;

	if( !mod_ultimate( PL_CAPTAIN_COMMANDO ) ) return ;
	for( i = 0 ; i < sizeof( comm_val ) / sizeof( comm_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[comm_val[i].no] )[comm_val[i].at] = comm_val[i].val ;
	tbl = ( Uint32 * )( top + pl_w->char_ofs ) ;
	tbl = ( Uint32 * )( top + tbl[Char_Super] ) ;
	for( i = 0 ; i < sizeof( comm_ctr ) / sizeof( comm_ctr[0] ) ; i ++ ) ( top + tbl[comm_ctr[i].no] )[comm_ctr[i].frame * 20 + 2] = comm_ctr[i].ctr ;
}

/****************************************************************/
/*			Mega Man											*/
/*			He was only in the first Marvel vs. Capcom before	*/
/*			this. ULTIMATE: its damage where it is higher, its	*/
/*			shorter hit stop on the uppercut, and its medium	*/
/*			Mega Uppercut (s_pl1c.c)							*/
/****************************************************************/
static const struct { Uint8 no, at, val ; } rock_val[] = {
	{ 0x00, R_DAMAGE, 4 },	/* standing LP; was 3 */
	{ 0x01, R_DAMAGE, 8 },	/* MP; was 7 */
	{ 0x03, R_DAMAGE, 4 },	/* LK; was 3 */
	{ 0x05, R_DAMAGE, 13 },	/* HK; was 12 */
	{ 0x34, R_STOP, 8 }, { 0x38, R_STOP, 8 },	/* Mega Uppercut on the ground; was 12 */
	{ 0x39, R_DAMAGE, 12 },	/* Rock Ball; was 10 */
	{ 0x44, R_DAMAGE, 5 }, { 0x4c, R_DAMAGE, 6 },	/* Hyper Mega Man's main fire; was 4 and 5 */
	{ 0x4e, R_DAMAGE, 5 },	/* Beat Plane, the first arm; was 4 (that game's row 3e) */
} ;

/*==============================================================*/
static void rock_set( PLAYER_WORK *pl_w )
{
	Uint8 *top = ( Uint8 * )pl_w->char_adrs ;
	Uint32 *tbl ;
	unsigned i ;

	if( !mod_ultimate( PL_MEGAMAN ) ) return ;
	for( i = 0 ; i < sizeof( rock_val ) / sizeof( rock_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[rock_val[i].no] )[rock_val[i].at] = rock_val[i].val ;
	/* the medium uppercut's rows: copies of the light's */
	memcpy( &pl_w->hit_data_tbl[pl1c_at_jupper_m], &pl_w->hit_data_tbl[0x33], 28 ) ;
	memcpy( &pl_w->hit_data_tbl[pl1c_at_upper_m], &pl_w->hit_data_tbl[0x34], 28 ) ;
	/* its animation: the one the heavy no longer uses, with the hit out as long as that game's medium; was 29 */
	tbl = ( Uint32 * )( top + pl_w->char_ofs ) ;
	tbl = ( Uint32 * )( top + tbl[Char_Special] ) ;
	( top + tbl[4] )[5 * 20 + 2] = 21 ;
}

/****************************************************************/
/*			Roll												*/
/*			The first Marvel vs. Capcom's damage, hit stop and	*/
/*			meter where they are better. Her Flowers,	*/
/*			weapons and MP throws are in s_pl1d.c				*/
/****************************************************************/
static const struct { Uint8 no, at, val ; } roll_val[] = {
	{ 0x05, R_STOP, 10 },	/* standing HK; was 11 */
	{ 0x07, R_STOP, 10 },	/* crouching MP; was 11 */
	{ 0x11, R_STOP, 10 },	/* jumping HK; was 18 */
	{ 0x31, R_DAMAGE, 13 }, { 0x31, R_STOP, 4 }, { 0x31, R_METER, 8 },	/* Roll Buster's shot; was 10, 6 and 5 */
	{ 0x39, R_DAMAGE, 10 },	/* Rock Ball; was 8 */
	{ 0x3a, R_DAMAGE, 6 },	/* Tornado Hold and Leaf Shield; was 4 */
	{ 0x3d, R_DAMAGE, 8 },	/* Roll Buster in the air; was 6 */
	{ 0x44, R_DAMAGE, 5 },	/* Hyper Roll's fire; was 3 */
} ;

/*==============================================================*/
static void roll_set( PLAYER_WORK *pl_w )
{
	unsigned i ;

	if( !mod_ultimate( PL_ROLL ) ) return ;
	for( i = 0 ; i < sizeof( roll_val ) / sizeof( roll_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[roll_val[i].no] )[roll_val[i].at] = roll_val[i].val ;
}

/****************************************************************/
/*			Strider												*/
/*			The damage of the first Marvel vs. Capcom, the only	*/
/*			game before this one that he is in, where it is		*/
/*			higher, and the rows of that game's medium specials,	*/
/*			which this one leaves empty (s_pl05.c plays them)	*/
/****************************************************************/
/* a medium's row: the light one's, with that game's damage, angle and knockback */
static const struct { Uint8 no, from, dmg, vec, pow ; } stri_row[] = {
	{ 0x31, 0x30, 14, 26, 8 },	/* Ame no Murakumo */
	{ 0x37, 0x36, 18, 26, 8 },	/* Gram */
	{ 0x3a, 0x39, 16, 26, 8 },	/* Low Gram, and Gram in the air */
	{ 0x3d, 0x3c, 18, 26, 8 },
	{ 0x41, 0x40, 12, 27, 6 },	/* the kick from the wall */
	{ 0x4d, 0x4c, 7, 30, 9 },	/* Excalibur, punch */
	{ 0x50, 0x4f, 7, 28, 9 },	/* Excalibur, kick */
} ;

static const struct { Uint8 no, at, val ; } stri_val[] = {
	{ 0x00, R_DAMAGE, 4 },	/* standing LP; was 3 */
	{ 0x01, R_DAMAGE, 10 },	/* MP; was 6 */
	{ 0x02, R_DAMAGE, 15 },	/* HP; was 12 */
	{ 0x03, R_DAMAGE, 5 },	/* LK; was 3 */
	{ 0x04, R_DAMAGE, 9 },	/* MK; was 6 */
	{ 0x05, R_DAMAGE, 14 },	/* HK; was 12 */
	{ 0x06, R_DAMAGE, 4 },	/* crouching LP; was 3 */
	{ 0x07, R_DAMAGE, 10 },	/* MP; was 6 */
	{ 0x08, R_DAMAGE, 13 },	/* HP; was 12 */
	{ 0x09, R_DAMAGE, 4 },	/* LK; was 3 */
	{ 0x0a, R_DAMAGE, 9 },	/* MK; was 6 */
	{ 0x0b, R_DAMAGE, 14 },	/* HK; was 12 */
	{ 0x0c, R_DAMAGE, 4 },	/* jumping LP; was 3 */
	{ 0x0d, R_DAMAGE, 8 },	/* MP; was 6 */
	{ 0x0e, R_DAMAGE, 13 },	/* HP; was 12 */
	{ 0x0f, R_DAMAGE, 4 },	/* LK; was 3 */
	{ 0x10, R_DAMAGE, 7 },	/* MK; was 6 */
	{ 0x11, R_DAMAGE, 13 },	/* HK; was 12 */
	{ 0x23, R_DAMAGE, 18 },	/* punch throw; was 16 */
	{ 0x35, R_DAMAGE, 5 },	/* Ouroboros; was 2 */
	{ 0x57, R_DAMAGE, 5 },	/* was 2 */
} ;

/*==============================================================*/
static void stri_set( PLAYER_WORK *pl_w )
{
	Uint8 *row ;
	unsigned i ;

	if( !mod_ultimate( PL_STRIDER ) ) return ;
	for( i = 0 ; i < sizeof( stri_row ) / sizeof( stri_row[0] ) ; i ++ ){
		memcpy( &pl_w->hit_data_tbl[stri_row[i].no], &pl_w->hit_data_tbl[stri_row[i].from], 28 ) ;
		row = ( Uint8 * )&pl_w->hit_data_tbl[stri_row[i].no] ;
		row[R_DAMAGE] = stri_row[i].dmg ;
		row[R_VECTOR] = stri_row[i].vec ;
		row[R_POWER] = stri_row[i].pow ;
	}
	for( i = 0 ; i < sizeof( stri_val ) / sizeof( stri_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[stri_val[i].no] )[stri_val[i].at] = stri_val[i].val ;
}

/****************************************************************/
/*			Jin													*/
/*			The damage of the first Marvel vs. Capcom, the only	*/
/*			game before this one that he is in, where it is		*/
/*			higher. His timings are the same or faster here		*/
/****************************************************************/
static const struct { Uint8 no, at, val ; } jin_val[] = {
	{ 0x00, R_DAMAGE, 7 },	/* standing LP; was 2 */
	{ 0x12, R_DAMAGE, 13 },	/* the dive, one hit there; was 5, up to three times */
	{ 0x01, R_DAMAGE, 10 },	/* MP; was 9 */
	{ 0x07, R_DAMAGE, 10 },	/* crouching MP; was 9 */
	{ 0x0c, R_DAMAGE, 6 },	/* jumping LP; was 4 */
	{ 0x0d, R_DAMAGE, 10 },	/* MP; was 7 */
	{ 0x0f, R_DAMAGE, 5 },	/* LK; was 4 */
	{ 0x10, R_DAMAGE, 10 },	/* MK; was 7 */
	{ 0x15, R_DAMAGE, 10 },	/* launcher (that game's standing MP); was 9 */
	{ 0x19, R_DAMAGE, 6 },	/* standing MK's second hit; was 3 */
	{ 0x1a, R_DAMAGE, 6 },	/* crouching MK's; was 3 */
	{ 0x1b, R_DAMAGE, 7 },	/* jumping HK's; was 6 */
} ;

/*==============================================================*/
static void jin_set( PLAYER_WORK *pl_w )
{
	unsigned i ;

	if( !mod_ultimate( PL_JIN ) ) return ;
	for( i = 0 ; i < sizeof( jin_val ) / sizeof( jin_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[jin_val[i].no] )[jin_val[i].at] = jin_val[i].val ;
	/* the second light punches: as the first, with that game's strongest push */
	memcpy( &pl_w->hit_data_tbl[pl37_at_stand_lp_2], &pl_w->hit_data_tbl[0x00], 28 ) ;
	memcpy( &pl_w->hit_data_tbl[pl37_at_crouch_lp_2], &pl_w->hit_data_tbl[0x06], 28 ) ;
	pl_w->hit_data_tbl[pl37_at_stand_lp_2].damage_kind |= 8 ;
	pl_w->hit_data_tbl[pl37_at_crouch_lp_2].damage_kind |= 8 ;
}

/****************************************************************/
/*			Spider-Man											*/
/*			ULTIMATE: the best of Marvel Super Heroes vs.		*/
/*			Street Fighter and the first Marvel vs. Capcom per	*/
/*			move. His medium specials' rows are still in this	*/
/*			game's data, after the light's and the heavy's;		*/
/*			their animations are copies with that game's		*/
/*			timings (s_pl0c.c and shl0c_00.c play them)			*/
/****************************************************************/
static const struct { Uint8 no, at, val ; } spi_val[] = {
	{ 0x00, R_DAMAGE, 6 },	/* standing LP; was 3 */
	{ 0x01, R_DAMAGE, 9 }, { 0x01, R_STOP, 10 },	/* MP; was 6, 11 */
	{ 0x02, R_DAMAGE, 16 }, { 0x02, R_STOP, 11 },	/* HP; was 12, 12 */
	{ 0x03, R_DAMAGE, 5 },	/* LK; was 3 */
	{ 0x04, R_DAMAGE, 7 }, { 0x04, R_STOP, 10 },	/* MK; was 6, 11 */
	{ 0x05, R_DAMAGE, 14 }, { 0x05, R_STOP, 10 },	/* HK; was 12, 12 */
	{ 0x06, R_DAMAGE, 5 },	/* crouching LP; was 3 */
	{ 0x07, R_DAMAGE, 10 }, { 0x07, R_STOP, 10 },	/* MP; was 6, 11 */
	{ 0x08, R_DAMAGE, 15 },	/* HP; was 12 */
	{ 0x09, R_DAMAGE, 5 }, { 0x09, R_STOP, 6 },	/* LK; was 3, 10 */
	{ 0x0a, R_DAMAGE, 8 },	/* MK; was 6 */
	{ 0x0b, R_DAMAGE, 14 },	/* HK; was 12 */
	{ 0x0c, R_DAMAGE, 5 },	/* jumping LP; was 3 */
	{ 0x0d, R_DAMAGE, 8 }, { 0x0d, R_GUARD_TIME, 14 },	/* MP; was 6, 11 */
	{ 0x0f, R_DAMAGE, 5 },	/* LK; was 3 */
	{ 0x10, R_DAMAGE, 9 }, { 0x10, R_GUARD_TIME, 14 },	/* MK; was 6, 11 */
	{ 0x11, R_DAMAGE, 15 },	/* HK; was 12 */
	{ 0x19, R_DAMAGE, 6 },	/* standing LP pressed again; was 3 */
	{ 0x2b, R_DAMAGE, 9 },	/* the standing punch launcher; was 6 */
	{ 0x34, R_DAMAGE, 12 },	/* heavy Spider Sting's second hit; was 10 */
	{ 0x3c, R_STOP, 8 }, { 0x3f, R_STOP, 8 },	/* Web Swing, ground and air; was 10 */
	{ 0x5e, R_DAMAGE, 10 },	/* Crawler Assault's start; was 8 */
	{ 0x62, R_STOP, 10 },	/* its last hit; was 16 */
} ;

/* the timings with ULTIMATE on: Marvel Super Heroes vs. Street Fighter's shorter start-ups and recoveries. Air normals and
   the launchers keep this game's. 0 leaves it as it is */
static const struct {
	Uint8	group, no, startup, recovery ;
} spi_time[] = {
	{ 7, 0, 2, 0 }, { 7, 1, 0, 17 }, { 7, 2, 0, 18 },	/* standing LP, MP, HP; was 3, 30, 33 */
	{ 7, 3, 2, 0 },	/* standing LP pressed again; was 3 */
	{ 8, 0, 3, 15 }, { 8, 1, 6, 0 },	/* standing LK, MK; was 4 and 17, 7 */
	{ 9, 1, 0, 16 }, { 9, 2, 0, 23 },	/* crouching MP, HP; was 17, 25 */
	{ 10, 0, 4, 0 }, { 10, 1, 0, 12 }, { 10, 2, 0, 28 },	/* crouching LK, MK, HK; was 5, 25, 35 */
	{ Char_Special, 0, 4, 0 },	/* Spider Sting, light; was 5 */
} ;

/* Crawler Assault's end has no attack box, so box_retime can't tell it: 31 frames; was 37 */
static const Uint8 spi_crawler_end[6] = { 3, 4, 6, 7, 5, 6 } ;

/* the medium specials' animations: a copy of the heavy one's frames with these lengths */
#define SPI_FRAMES	18
static const struct { Uint8 from, cnt, ctr[SPI_FRAMES] ; } spi_med[SPI_MED_CNT] = {
	{ 1, 10, { 4, 2, 2, 1, 3, 3, 4, 4, 4, 4 } },	/* Spider Sting: hits on its 7th frame */
	{ 6, 4, { 3, 6, 5, 2 } },	/* its landing: 16 */
	{ 8, 13, { 4, 5, 3, 2, 2, 1, 2, 2, 14, 6, 4, 6, 4 } },	/* Web Ball: 55 */
	{ 10, 18, { 4, 3, 3, 2, 2, 2, 2, 3, 4, 4, 2, 3, 3, 3, 3, 3, 3, 3 } },	/* in the air: 52, between this game's 38 and 66 */
	{ 15, 7, { 5, 1, 3, 3, 4, 3, 3 } },	/* Web Swing in the air: hits on its 13th frame */
} ;

/* the first Marvel vs. Capcom's heavy Web Throw, straight up. This game kept its pictures, boxes and attack row but not its
   animations: these are that game's, on the diagonal one's frames */
static const struct { Uint8 of, prm, type, ctr, box ; Uint16 spr ; } spi_throw[] = {
	/* throwing it */
	{ 0, 0, 0, 2, 110, 226 }, { 1, 0, 0, 3, 110, 663 }, { 2, 0, 0, 5, 110, 664 }, { 3, 0, 0, 3, 110, 665 },
	{ 4, 0, 2, 1, 125, 670 }, { 5, 0, 2, 1, 125, 670 }, { 6, 0, 2, 2, 125, 671 }, { 7, 0, 2, 2, 125, 694 },
	/* pulling */
	{ 0, 0, 2, 9, 0, 670 }, { 0, 31, 2, 4, 0, 670 }, { 0, 30, 2, 4, 0, 671 }, { 0, 29, 2, 4, 0, 671 }, { 2, 28, 3, 4, 0, 672 },
	{ 2, 27, 3, 4, 0, 672 }, { 2, 26, 4, 4, 0, 673 }, { 2, 25, 4, 4, 0, 673 }, { 4, 24, 5, 7, 0, 674 },
	/* missing */
	{ 0, 8, 0, 3, 125, 671 }, { 1, 8, 0, 3, 125, 694 }, { 2, 8, 0, 3, 125, 671 }, { 3, 8, 0, 3, 125, 694 }, { 4, 8, 0, 2, 125, 671 },
	{ 5, 8, 0, 2, 125, 694 }, { 6, 8, 0, 2, 125, 671 }, { 7, 8, 0, 2, 125, 694 }, { 8, 0, 0, 3, 108, 230 }, { 9, 0, 0, 3, 110, 199 },
} ;
/* its three animations: this game's diagonal one, the frames above */
static const struct { Uint8 from, at, cnt ; } spi_throw_anm[3] = { { 19, 0, 8 }, { 22, 8, 9 }, { 26, 17, 10 } } ;

static Uint8 spi_web[8][( 27 + SPI_LINE_CNT * 7 ) * 20 + ( SPI_MOD_CNT - SPI_MED_CNT ) * 4] __attribute__(( aligned( 4 ) )) ;
static Uint8 spi_buff[8][SPI_MED_CNT][SPI_FRAMES * 20 + 4] __attribute__(( aligned( 4 ) )) ;
static Uint32 spi_group[8][SPI_MOD_CNT] ;

/*==============================================================*/
/*			One frame of the Web Throw straight up, copied from	*/
/*			fr with its own picture, length and boxes			*/
/*==============================================================*/
static Uint8 *spi_frame( Uint8 *to, const Uint8 *fr, int type, int ctr, int spr, int box )
{
	memcpy( to, fr, 20 ) ;
	to[1] = type ;
	to[2] = ctr ;
	to[3] = 0 ;
	*( Uint16 * )( to + 4 ) = spr ;
	*( Uint16 * )( to + 18 ) = box ;
	return to + 20 ;
}

/* ends an animation: its last frame, and the frame it goes on from */
static Uint8 *spi_frame_end( Uint8 *to, Uint32 next )
{
	to[3 - 20] = 0x80 ;
	*( Uint32 * )to = next ;
	return to + 4 ;
}

/*==============================================================*/
/*			The Web Throw straight up: his three animations,	*/
/*			the web's, and the ball's and the end's for each	*/
/*			length												*/
/*==============================================================*/
static void spi_throw_set( Uint8 *top, Uint32 *dir, Uint32 *group, Uint8 *to )
{
	Uint32 *sp = ( Uint32 * )( top + dir[Char_Special] ) ;
	Uint32 *ef = ( Uint32 * )( top + dir[Char_Effect] ) ;
	Uint8 *fr ;
	int i, n, k, spr ;

	for( i = 0 ; i < 3 ; i ++ ){
		fr = top + sp[spi_throw_anm[i].from] ;
		group[SPI_THROW_SHOT + i] = ( Uint32 )( to - top ) ;
		for( n = 0 ; n < spi_throw_anm[i].cnt ; n ++ ){
			k = spi_throw_anm[i].at + n ;
			to = spi_frame( to, fr + spi_throw[k].of * 20, spi_throw[k].type, spi_throw[k].ctr, spi_throw[k].spr, spi_throw[k].box ) ;
			to[0 - 20] = spi_throw[k].prm ;
		}
		to = spi_frame_end( to, ( Uint32 )( to - top ) - ( i ? 20 : 40 ) ) ;	/* the first goes on with its last two frames while the web flies */
	}
	/* the web: 975 is its shortest picture, then seven for each length from 989: it, the end's four and the ball's two */
	fr = top + ef[37] ;
	group[SPI_LINE] = ( Uint32 )( to - top ) ;
	for( n = 0 ; n < SPI_LINE_CNT ; n ++ ) to = spi_frame( to, fr, n, n < 8 ? 1 : 2, n ? 982 + n * 7 : 975, 146 + n ) ;
	to = spi_frame_end( to, ( Uint32 )( to - top ) - 20 ) ;
	for( n = 0 ; n < SPI_LINE_CNT ; n ++ ){
		spr = n ? 982 + n * 7 : 975 ;
		group[SPI_LINE_BALL + n] = ( Uint32 )( to - top ) ;
		for( k = 0 ; k < 2 ; k ++ ) to = spi_frame( to, top + ef[55], n, 4, spr + 5 + k, 146 + n ) ;
		to = spi_frame_end( to, ( Uint32 )( to - top ) - 40 ) ;
		group[SPI_LINE_END + n] = ( Uint32 )( to - top ) ;
		for( k = 0 ; k < 4 ; k ++ ) to = spi_frame( to, top + ef[75], 0, 4, spr + 1 + k, 0 ) ;
		to = spi_frame_end( to, ( Uint32 )( to - top ) - 20 ) ;
	}
}

/*==============================================================*/
static void spi_set( PLAYER_WORK *pl_w, int no )
{
	Uint8 *top = ( Uint8 * )pl_w->char_adrs ;
	Uint8 *fr, *to ;
	Uint32 *dir = ( Uint32 * )( top + pl_w->char_ofs ) ;
	Uint32 *tbl = ( Uint32 * )( top + dir[Char_Special] ) ;
	Uint32 next ;
	unsigned i, n, size ;

	/* the copies go in with ULTIMATE off too: nothing plays them then */
	for( i = 0 ; i < SPI_MED_CNT ; i ++ ){
		fr = top + tbl[spi_med[i].from] ;
		to = spi_buff[no & 7][i] ;
		size = spi_med[i].cnt * 20 ;
		memcpy( to, fr, size + 4 ) ;	/* and the word after the last frame: where it goes on from */
		next = *( Uint32 * )( fr + size ) ;
		if( next >= tbl[spi_med[i].from] && next < tbl[spi_med[i].from] + size ) next += ( Uint32 )( to - fr ) ;	/* in the copy itself */
		*( Uint32 * )( to + size ) = next ;
		for( n = 0 ; n < spi_med[i].cnt ; n ++ ) to[n * 20 + 2] = spi_med[i].ctr[n] ;
		spi_group[no & 7][i] = ( Uint32 )( to - top ) ;
	}
	spi_throw_set( top, dir, spi_group[no & 7], spi_web[no & 7] ) ;
	dir[Char_Spi_Mod] = ( Uint32 )( ( Uint8 * )spi_group[no & 7] - top ) ;
	if( !mod_ultimate( PL_SPIDERMAN ) ) return ;
	for( i = 0 ; i < sizeof( spi_val ) / sizeof( spi_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[spi_val[i].no] )[spi_val[i].at] = spi_val[i].val ;
	for( i = 0 ; i < sizeof( spi_time ) / sizeof( spi_time[0] ) ; i ++ ){
		tbl = ( Uint32 * )( top + dir[spi_time[i].group] ) ;
		box_retime( pl_w, top + tbl[spi_time[i].no], spi_time[i].startup, spi_time[i].recovery ) ;
	}
	tbl = ( Uint32 * )( top + dir[Char_Super] ) ;
	fr = top + tbl[31] ;
	for( n = 0 ; n < 6 ; n ++ ) fr[n * 20 + 2] = spi_crawler_end[n] ;
}

/****************************************************************/
/*			Venom												*/
/*			The first Marvel vs. Capcom's, the only game before	*/
/*			this one that he is in, where it is stronger. The	*/
/*			timing is the same in both; s_pl0e.c plays the		*/
/*			medium specials										*/
/****************************************************************/
static const struct { Uint8 no, at, val ; } veno_val[] = {
	{ 0x00, R_DAMAGE, 6 },	/* standing LP; was 5 */
	{ 0x01, R_DAMAGE, 9 }, { 0x01, R_STOP, 10 },	/* MP; was 8, 11 */
	{ 0x02, R_DAMAGE, 17 },	/* HP; was 15 */
	{ 0x04, R_DAMAGE, 6 },	/* MK; was 4 */
	{ 0x05, R_DAMAGE, 10 },	/* HK; was 7 */
	{ 0x06, R_DAMAGE, 6 },	/* crouching LP; was 5 */
	{ 0x07, R_DAMAGE, 9 },	/* MP; was 8 */
	{ 0x08, R_DAMAGE, 18 },	/* HP; was 14 */
	{ 0x0a, R_DAMAGE, 10 },	/* MK; was 8 */
	{ 0x0b, R_DAMAGE, 16 },	/* HK; was 14 */
	{ 0x0c, R_DAMAGE, 5 },	/* jumping LP; was 4 */
	{ 0x0e, R_DAMAGE, 10 },	/* HP; was 7 */
	{ 0x12, R_DAMAGE, 9 },	/* the launcher; was 8 */
	{ 0x13, R_DAMAGE, 6 },	/* a second standing LP's row; was 5 */
	{ 0x19, R_DAMAGE, 5 }, { 0x19, R_METER, 4 },	/* standing MK, second hit; was 4, 2 */
	{ 0x1a, R_DAMAGE, 8 }, { 0x1a, R_METER, 8 },	/* standing HK, second hit; was 7, 4 */
	{ 0x1b, R_DAMAGE, 8 }, { 0x1b, R_METER, 8 },	/* jumping HP, second hit; was 7, 4 */
	/* Venom Fang carries them up with him instead of knocking them away, so that a super can follow */
	{ 0x28, R_TYPE, 0xc1 }, { 0x28, R_VECTOR, 28 }, { 0x28, R_POWER, 5 }, { 0x28, R_RECOV, 40 },
	{ 0x29, R_TYPE, 0xc1 }, { 0x29, R_VECTOR, 27 }, { 0x29, R_POWER, 5 }, { 0x29, R_RECOV, 40 },
	{ 0x2a, R_TYPE, 0xc1 }, { 0x2a, R_VECTOR, 26 }, { 0x2a, R_POWER, 9 }, { 0x2a, R_RECOV, 40 },
	{ 0x2b, R_TYPE, 0xc2 }, { 0x2b, R_VECTOR, 29 }, { 0x2b, R_POWER, 6 }, { 0x2b, R_RECOV, 40 },
	{ 0x2c, R_TYPE, 0xc2 }, { 0x2c, R_VECTOR, 29 }, { 0x2c, R_POWER, 6 }, { 0x2c, R_RECOV, 40 },
	{ 0x2d, R_TYPE, 0xc2 }, { 0x2d, R_VECTOR, 28 }, { 0x2d, R_POWER, 6 }, { 0x2d, R_RECOV, 40 },
	{ 0x2e, R_TYPE, 0xc1 }, { 0x2e, R_VECTOR, 27 }, { 0x2e, R_POWER, 5 }, { 0x2e, R_RECOV, 40 },
	{ 0x2f, R_TYPE, 0xc1 }, { 0x2f, R_VECTOR, 27 }, { 0x2f, R_POWER, 5 }, { 0x2f, R_RECOV, 40 },
	{ 0x30, R_TYPE, 0xc1 }, { 0x30, R_VECTOR, 27 }, { 0x30, R_POWER, 5 }, { 0x30, R_RECOV, 40 },
	{ 0x31, R_TYPE, 0xc2 }, { 0x31, R_VECTOR, 29 }, { 0x31, R_POWER, 6 }, { 0x31, R_RECOV, 40 },
	{ pl0e_at_fang_m, R_VECTOR, 27 }, { pl0e_at_fang_m, R_POWER, 8 },	/* the medium and heavy leap further, so their first hits do too */
	{ pl0e_at_fang_h, R_VECTOR, 27 }, { pl0e_at_fang_h, R_POWER, 10 },
	{ 0x35, R_STOP, 4 },	/* Web Throw's slam; was 8 */
	{ 0x38, R_DAMAGE, 6 },	/* Venom Web's bites; was 5 */
	{ 0x39, R_DAMAGE, 5 },	/* was 4 */
	{ 0x3a, R_DAMAGE, 5 },	/* was 4 */
} ;

/* that game's heavy Web Throw, straight up. This game kept his pictures, the boxes and the attack row, but not the
   animations: these are that game's, on the frames of his other Web Throws' (no is the animation, of the frame) */
static const struct { Uint8 no, of, type, ctr, dir, box ; Uint16 spr ; } veno_throw[] = {
	/* throwing it */
	{ 6, 0, 0, 4, 0x80, 5, 210 }, { 6, 1, 0, 4, 0x80, 5, 209 }, { 6, 2, 0, 7, 0x80, 100, 418 }, { 6, 3, 0, 4, 0x80, 100, 419 },
	{ 6, 4, 8, 2, 0x80, 106, 424 }, { 6, 5, 8, 2, 0x80, 106, 425 }, { 6, 6, 8, 2, 0x80, 106, 424 }, { 6, 7, 8, 2, 0x80, 106, 425 },
	/* pulling: down to the front, then as the others */
	{ 9, 0, 0x14, 10, 0, 0, 425 }, { 9, 0, 0x14, 7, 0x19, 0, 425 }, { 9, 2, 0x1c, 8, 0x18, 0, 429 }, { 9, 2, 0x1c, 4, 0x1f, 0, 429 },
	{ 9, 3, 0x20, 16, 0x0b, 0, 430 }, { 9, 4, 0x20, 4, 0x0b, 0, 430 }, { 9, 5, 0x24, 6, 0x0c, 0, 431 }, { 9, 6, 0x28, 4, 0x03, 0, 432 },
	{ 9, 7, 0x2c, 16, 0x16, 0, 433 }, { 9, 8, 0x2c, 4, 0x16, 0, 433 }, { 9, 9, 0x0c, 6, 0x18, 0, 421 },
	/* missing */
	{ 8, 0, 0, 2, 0, 106, 424 }, { 8, 1, 0, 2, 0, 106, 425 }, { 8, 2, 0, 2, 0, 106, 424 }, { 8, 3, 0, 2, 0, 106, 425 },
	{ 8, 4, 0, 2, 0, 106, 424 }, { 8, 5, 0, 4, 0, 106, 425 }, { 8, 6, 0, 7, 0, 5, 426 }, { 8, 7, 0, 6, 0, 5, 427 }, { 8, 8, 0, 6, 0, 5, 210 },
} ;
static const Uint8 veno_throw_cnt[3] = { 8, 11, 9 } ;
#define VENO_FRAMES	28	/* theirs */

static Uint8 veno_buff[8][( VENO_FRAMES + VENO_LINE_CNT * 3 ) * 20 + VENO_MOD_CNT * 4] __attribute__(( aligned( 4 ) )) ;
static Uint32 veno_group[8][VENO_MOD_CNT] ;

/* a frame copied from fr, with its own picture, length and boxes */
static Uint8 *veno_put( Uint8 *to, const Uint8 *fr, int type, int ctr, int spr, int box )
{
	memcpy( to, fr, 20 ) ;
	to[1] = type ;
	to[2] = ctr ;
	to[3] = 0 ;
	*( Uint16 * )( to + 4 ) = spr ;
	*( Uint16 * )( to + 18 ) = box ;
	return to + 20 ;
}

/* ends an animation: it goes on from its frame back frames before the end */
static Uint8 *veno_put_end( Uint8 *top, Uint8 *to, int back )
{
	to[3 - 20] = 0x80 ;
	*( Uint32 * )to = ( Uint32 )( to - top ) - back * 20 ;
	return to + 4 ;
}

/*==============================================================*/
/*			Web Throw straight up: his three animations and the	*/
/*			web's. Its pictures are gone from this game, so it	*/
/*			is the straight one's, turned upright (shl0e_03.c),	*/
/*			with the boxes left here for it						*/
/*==============================================================*/
static void veno_throw_set( PLAYER_WORK *pl_w, int no )
{
	Uint8 *top = ( Uint8 * )pl_w->char_adrs ;
	Uint8 *to = veno_buff[no & 7], *fr ;
	Uint32 *group = veno_group[no & 7] ;
	Uint32 *dir = ( Uint32 * )( top + pl_w->char_ofs ) ;
	Uint32 *sp = ( Uint32 * )( top + dir[Char_Special] ) ;
	Uint32 *ef = ( Uint32 * )( top + dir[Char_Effect] ) ;
	int i, n, k = 0 ;

	for( i = 0 ; i < 3 ; i ++ ){
		group[VENO_THROW_SHOT + i] = ( Uint32 )( to - top ) ;
		for( n = 0 ; n < veno_throw_cnt[i] ; n ++, k ++ ){
			to = veno_put( to, top + sp[veno_throw[k].no] + veno_throw[k].of * 20, veno_throw[k].type, veno_throw[k].ctr, veno_throw[k].spr, veno_throw[k].box ) ;
			to[11 - 20] = veno_throw[k].dir ;
		}
		to = veno_put_end( top, to, i ? 1 : 2 ) ;	/* throwing it, he moves on its last two frames while the web is out */
	}
	fr = top + ef[39] ;
	group[VENO_LINE] = ( Uint32 )( to - top ) ;
	for( n = 0 ; n < VENO_LINE_CNT ; n ++ ) to = veno_put( to, fr + n * 20, n, n < 8 ? 1 : 2, *( Uint16 * )( fr + n * 20 + 4 ), 132 + n ) ;
	to = veno_put_end( top, to, 1 ) ;
	for( n = 0 ; n < VENO_LINE_CNT ; n ++ ){
		fr = top + ef[45 + n] ;
		group[VENO_LINE_BALL + n] = ( Uint32 )( to - top ) ;
		for( i = 0 ; i < 2 ; i ++ ) to = veno_put( to, fr + i * 20, n, 4, *( Uint16 * )( fr + i * 20 + 4 ), 132 + n ) ;
		to = veno_put_end( top, to, 2 ) ;
	}
	dir[Char_Veno_Mod] = ( Uint32 )( ( Uint8 * )group - top ) ;
}

/*==============================================================*/
static void veno_set( PLAYER_WORK *pl_w, int no )
{
	unsigned i ;

	veno_throw_set( pl_w, no ) ;	/* with ULTIMATE off too: nothing plays them then */
	if( !mod_ultimate( PL_VENOM ) ) return ;
	pl_w->hit_data_tbl[pl0e_at_fang_m] = pl_w->hit_data_tbl[pl0e_at_fang] ;
	pl_w->hit_data_tbl[pl0e_at_fang_h] = pl_w->hit_data_tbl[pl0e_at_fang] ;
	for( i = 0 ; i < sizeof( veno_val ) / sizeof( veno_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[veno_val[i].no] )[veno_val[i].at] = veno_val[i].val ;
}

/****************************************************************/
/*			Hulk												*/
/*			ULTIMATE: the best of Marvel Super Heroes vs.		*/
/*			Street Fighter and the first Marvel vs. Capcom per	*/
/*			move. His medium specials' rows are still in this	*/
/*			game's data, between the light's and the heavy's;	*/
/*			s_pl0d.c plays them									*/
/****************************************************************/
static const struct { Uint8 no, at, val ; } hulk_val[] = {
	{ 0x00, R_DAMAGE, 9 }, { 0x00, R_POWER, 6 },	/* standing LP; was 6, 8 */
	{ 0x01, R_DAMAGE, 15 },	/* MP; was 10 */
	{ 0x02, R_DAMAGE, 20 }, { 0x02, R_STOP, 10 },	/* HP; was 16, 16 */
	{ 0x04, R_DAMAGE, 14 },	/* MK; was 10 */
	{ 0x05, R_DAMAGE, 22 }, { 0x05, R_METER, 8 },	/* HK; was 16, 1 */
	{ 0x06, R_DAMAGE, 9 },	/* crouching LP; was 6 */
	{ 0x07, R_DAMAGE, 12 }, { 0x07, R_METER, 10 },	/* MP; was 10, 6 */
	{ 0x0a, R_DAMAGE, 13 },	/* MK; was 10 */
	{ 0x0b, R_DAMAGE, 20 },	/* HK; was 16 */
	{ 0x0c, R_DAMAGE, 7 }, { 0x0c, R_STOP, 8 },	/* jumping LP; was 6, 10, 5 */
	{ 0x0d, R_DAMAGE, 12 }, { 0x0d, R_STOP, 8 },	/* MP; was 10, 14, 10 */
	{ 0x0e, R_DAMAGE, 17 }, { 0x0e, R_STOP, 8 },	/* HP; was 16, 10 */
	{ 0x0f, R_STOP, 8 },	/* LK; was 10 */
	{ 0x10, R_DAMAGE, 12 }, { 0x10, R_STOP, 8 },	/* MK; was 10, 10 */
	{ 0x11, R_DAMAGE, 19 }, { 0x11, R_STOP, 8 },	/* HK; was 16, 12 */
	{ 0x1a, R_DAMAGE, 14 },	/* crouching HP's second hit; was 8 */
	{ 0x1c, R_DAMAGE, 14 },	/* the punch launcher's, those games' crouching HP; was 8 */
	{ 0x1d, R_DAMAGE, 22 },	/* the kick launcher, MvC1's standing HK; was 16 */
	{ 0x20, R_DAMAGE, 18 },	/* the punch throw; was 16 */
	{ 0x24, R_DAMAGE, 26 }, { 0x24, R_POWER, 10 },	/* medium Gamma Tornado's throw: MvC1's, in a row not in use */
	{ 0x30, R_DAMAGE, 23 }, { 0x31, R_DAMAGE, 23 }, { 0x32, R_DAMAGE, 23 },	/* Gamma Charge; was 21 */
	{ 0x3d, R_DAMAGE, 12 },	/* Gamma Crush's start; was 8 */
	{ 0x3e, R_DAMAGE, 20 },	/* its rise, if the start missed; was 10 */
	{ 0x4f, R_DAMAGE, 7 },	/* Gamma Wave; was 6 */
	{ 0x51, R_METER, 8 },	/* Gamma Slam; was 6 */
} ;

/* the timings with ULTIMATE on: Marvel Super Heroes vs. Street Fighter's shorter start-ups and recoveries. Air normals and
   the launchers keep this game's. 0 leaves it as it is */
static const struct {
	Uint8	group, no, startup, recovery ;
} hulk_time[] = {
	{ 7, 0, 0, 20 }, { 7, 1, 11, 0 }, { 7, 2, 13, 0 },	/* standing LP, MP, HP; was 31, 12, 14 */
	{ 8, 2, 17, 40 },	/* standing HK; was 18 and 45 */
	{ 9, 0, 6, 0 }, { 9, 1, 10, 37 }, { 9, 2, 0, 40 },	/* crouching LP, MP, HP; was 8, 12 and 40, 47 */
	{ 10, 0, 0, 23 }, { 10, 1, 7, 29 }, { 10, 2, 0, 25 },	/* crouching LK, MK, HK; was 28, 11 and 32, 41 */
	{ Char_Super, 0, 12, 0 },	/* Gamma Crush; was 16 */
} ;

/* the medium specials' animations that are not the light one's: cnt frames of an animation from one of its frames on, with
   that game's lengths */
static const struct { Uint8 mod, group, no, from, cnt, ctr[16] ; } hulk_med[] = {
	{ HULK_CHARGE_END, Char_Special, 2, 0, 4, { 24, 4, 3, 3 } },
	{ HULK_SLAM, Char_Special, 22, 0, 16, { 4, 10, 2, 2, 2, 2, 2, 10, 2, 3, 26, 5, 4, 4, 4, 3 } },
	{ HULK_TORNADO, Char_Special, 24, 0, 5, { 10, 5, 4, 2, 5 } },
	{ HULK_TORNADO_MISS, Char_Special, 26, 0, 4, { 4, 16, 4, 2 } },
	{ HULK_TORNADO_THROW, Char_Catch, 3, 0, 10, { 8, 3, 4, 4, 4, 5, 4, 5, 5, 4 } },	/* the heavy's, with one turn less */
	{ HULK_TORNADO_THROW, Char_Catch, 3, 18, 15, { 3, 3, 3, 4, 3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4 } },
} ;
#define HULK_FRAMES	54	/* theirs */

static Uint8 hulk_buff[8][HULK_FRAMES * 20 + HULK_MOD_CNT * 4] __attribute__(( aligned( 4 ) )) ;
static Uint32 hulk_group[8][HULK_MOD_CNT] ;

/*==============================================================*/
static void hulk_med_put( PLAYER_WORK *pl_w, int no )
{
	Uint8 *top = ( Uint8 * )pl_w->char_adrs ;
	Uint32 *dir = ( Uint32 * )( top + pl_w->char_ofs ) ;
	Uint32 *group = hulk_group[no & 7], *tbl ;
	Uint8 *to = hulk_buff[no & 7] ;
	unsigned i, n ;

	for( i = 0 ; i < sizeof( hulk_med ) / sizeof( hulk_med[0] ) ; i ++ ){
		if( !i || hulk_med[i].mod != hulk_med[i - 1].mod ) group[hulk_med[i].mod] = ( Uint32 )( to - top ) ;
		tbl = ( Uint32 * )( top + dir[hulk_med[i].group] ) ;
		memcpy( to, top + tbl[hulk_med[i].no] + hulk_med[i].from * 20, hulk_med[i].cnt * 20 ) ;
		for( n = 0 ; n < hulk_med[i].cnt ; n ++, to += 20 ) to[2] = hulk_med[i].ctr[n] ;
		if( i + 1 < sizeof( hulk_med ) / sizeof( hulk_med[0] ) && hulk_med[i + 1].mod == hulk_med[i].mod ) continue ;
		*( Uint32 * )to = ( Uint32 )( to - 20 - top ) ;	/* after its last frame, that one again, as his others */
		to += 4 ;
	}
	dir[Char_Hulk_Mod] = ( Uint32 )( ( Uint8 * )group - top ) ;
}

/*==============================================================*/
static void hulk_set( PLAYER_WORK *pl_w, int no )
{
	Uint8 *top = ( Uint8 * )pl_w->char_adrs ;
	Uint32 *dir = ( Uint32 * )( top + pl_w->char_ofs ), *tbl ;
	Uint8 *row ;
	unsigned i ;

	hulk_med_put( pl_w, no ) ;	/* with ULTIMATE off too: nothing plays them then */
	if( !mod_ultimate( PL_HULK ) ) return ;
	for( i = 0 ; i < sizeof( hulk_val ) / sizeof( hulk_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[hulk_val[i].no] )[hulk_val[i].at] = hulk_val[i].val ;
	for( i = 0x33 ; i <= 0x3b ; i ++ ){	/* Gamma Charge's leaps; was 10, 4 */
		row = ( Uint8 * )&pl_w->hit_data_tbl[i] ;
		row[R_DAMAGE] = 12 ;
		row[R_METER] = 8 ;
	}
	for( i = 0x46 ; i <= 0x4e ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[i] )[R_METER] = 8 ;	/* the upward one's turns; was 6 */
	for( i = 0 ; i < sizeof( hulk_time ) / sizeof( hulk_time[0] ) ; i ++ ){
		tbl = ( Uint32 * )( top + dir[hulk_time[i].group] ) ;
		box_retime( pl_w, top + tbl[hulk_time[i].no], hulk_time[i].startup, hulk_time[i].recovery ) ;
	}
}

/****************************************************************/
/*			Captain America										*/
/*			Marvel Super Heroes vs. Street Fighter's and the	*/
/*			first Marvel vs. Capcom's numbers where they are	*/
/*			better, that game's medium specials, and its two	*/
/*			Shield Slashes that this one dropped (s_pl0b.c)		*/
/****************************************************************/
/* rows after this game's: a copy of the heavy one's, with those games' damage, angle and knockback */
static const struct { Uint8 no, from, dmg, vec, pow ; } cap_row[] = {
	{ pl0b_at_stars_m, 0x34, 20, 30, 13 }, { pl0b_at_stars_m + 1, 0x35, 18, 30, 13 }, { pl0b_at_stars_m + 2, 0x36, 15, 29, 13 }, { pl0b_at_stars_m + 3, 0x37, 13, 29, 11 },
	{ pl0b_at_stars_m_no, 0x3c, 16, 30, 13 }, { pl0b_at_stars_m_no + 1, 0x3d, 14, 30, 13 }, { pl0b_at_stars_m_no + 2, 0x3e, 8, 29, 13 }, { pl0b_at_stars_m_no + 3, 0x3f, 6, 29, 11 },
	{ pl0b_at_charge_m, 0x41, 9, 26, 8 }, { pl0b_at_charge_dash_m, 0x43, 20, 30, 12 },
} ;

static const struct { Uint8 no, at, val ; } cap_val[] = {
	{ 0x00, R_DAMAGE, 7 },	/* standing LP; was 5 */
	{ 0x01, R_DAMAGE, 9 }, { 0x01, R_STOP, 10 },	/* MP; was 6, 11 */
	{ 0x02, R_DAMAGE, 15 }, { 0x02, R_STOP, 10 },	/* HP; was 12, 12 */
	{ 0x03, R_DAMAGE, 7 },	/* LK; was 5 */
	{ 0x04, R_DAMAGE, 11 }, { 0x04, R_STOP, 10 },	/* MK; was 8, 11 */
	{ 0x05, R_DAMAGE, 15 }, { 0x05, R_STOP, 10 },	/* HK; was 14, 12 */
	{ 0x06, R_DAMAGE, 5 },	/* crouching LP; was 3 */
	{ 0x07, R_DAMAGE, 8 }, { 0x07, R_STOP, 10 },	/* MP; was 6, 11 */
	{ 0x08, R_DAMAGE, 13 },	/* HP; was 12 */
	{ 0x09, R_DAMAGE, 7 },	/* LK; was 5 */
	{ 0x0a, R_DAMAGE, 11 }, { 0x0a, R_STOP, 10 },	/* MK; was 8, 11 */
	{ 0x0b, R_DAMAGE, 15 }, { 0x0b, R_STOP, 10 },	/* HK; was 14, 12 */
	{ 0x0c, R_DAMAGE, 6 },	/* jumping LP; was 4, 5 */
	{ 0x0d, R_DAMAGE, 8 },	/* MP; was 6 */
	{ 0x0e, R_DAMAGE, 13 }, { 0x0e, R_STOP, 10 },	/* HP; was 12, 12, 12 */
	{ 0x0f, R_DAMAGE, 5 },	/* LK; was 4 */
	{ 0x10, R_DAMAGE, 8 },	/* MK; was 7 */
	{ 0x11, R_DAMAGE, 16 }, { 0x11, R_STOP, 10 },	/* HK; was 13, 12, 12 */
	/* with the shield in hand */
	{ 0x12, R_DAMAGE, 12 }, { 0x12, R_STOP, 10 },	/* standing MP; was 8, 11 */
	{ 0x13, R_DAMAGE, 18 },	/* HP; was 16 */
	{ 0x14, R_DAMAGE, 7 },	/* crouching LP; was 5 */
	{ 0x15, R_DAMAGE, 13 }, { 0x15, R_STOP, 10 },	/* MP; was 8, 11 */
	{ 0x16, R_DAMAGE, 15 },	/* HP; was 14 */
	{ 0x17, R_DAMAGE, 11 },	/* jumping MP; was 7 */
	{ 0x18, R_DAMAGE, 16 }, { 0x18, R_STOP, 10 }, { 0x18, R_GUARD_TIME, 18 },	/* HP; was 13, 12, block stun 14 */
	{ 0x19, R_STOP, 10 },	/* standing MK's second kick; was 11 */
	{ 0x1a, R_DAMAGE, 6 }, { 0x1b, R_DAMAGE, 7 }, { 0x1d, R_DAMAGE, 7 },	/* the light normals pressed again; was 5 */
	{ 0x1e, R_DAMAGE, 15 }, { 0x1e, R_STOP, 10 },	/* down + jumping HK; was 13, 12 */
	{ 0x1f, R_DAMAGE, 16 }, { 0x1f, R_STOP, 10 },	/* up; was 13, 12, 12 */
	{ 0x34, R_STOP, 10 }, { 0x36, R_DAMAGE, 19 }, { 0x37, R_DAMAGE, 15 },	/* heavy Stars & Stripes with the shield; was 11, 16, 14 */
	{ 0x40, R_DAMAGE, 7 }, { 0x41, R_DAMAGE, 13 },	/* Charging Star's start, light and heavy; was 3, 7 */
	{ 0x42, R_STOP, 10 }, { 0x43, R_STOP, 10 }, { pl0b_at_charge_dash_m, R_STOP, 10 },	/* its dash; was 12 */
	{ 0x45, R_DAMAGE, 11 }, { 0x48, R_DAMAGE, 9 }, { 0x49, R_DAMAGE, 9 },	/* Shield Slash, his body: up, and in the air; was 10, 8 */
	{ pl0b_at_shield_air_h, R_DAMAGE, 16 },	/* the shield in the air, down and up; was 12 and unused */
	{ 0x4e, R_DAMAGE, 6 },	/* Final Justice's blows by mashing; was 3 */
	{ 0x50, R_DAMAGE, 6 },	/* Hyper Stars & Stripes, each hit; was 5 */
	{ 0x53, R_DAMAGE, 6 },	/* Hyper Charging Star, later hits; was 5 */
} ;

/* the timings: Marvel Super Heroes vs. Street Fighter's shorter ones. 0 leaves it as it is */
static const struct {
	Uint8	group, no, startup, recovery ;
} cap_time[] = {
	{ 7, 1, 0, 16 }, { 7, 2, 9, 0 }, { 7, 4, 11, 29 },	/* standing MP, HP, HP with the shield; was 19, 10, 14 and 32 */
	{ 7, 3, 0, 7 }, { 8, 3, 6, 6 }, { 10, 3, 0, 8 },	/* standing LP, LK and crouching LK pressed again; was 8, 7 and 12, 11 */
	{ 8, 2, 0, 26 }, { 8, 4, 6, 0 },	/* standing HK, MK's second kick; was 30, 9 */
	{ 9, 2, 0, 16 }, { 9, 4, 0, 17 },	/* crouching HP, MP with the shield; was 22, 21 */
	{ 10, 2, 0, 27 },	/* crouching HK; was 28 */
} ;

/* the light ones' recoveries end in the frame that takes the button again, so that one keeps its length: the frame, and
   its new one */
static const struct { Uint8 group, no, frame, ctr ; } cap_ctr[] = {
	{ 7, 0, 3, 2 },	/* standing LP: 7; was 11 */
	{ 8, 0, 2, 2 },	/* LK: 6; was 10 */
	{ 9, 0, 2, 4 },	/* crouching LP: 10; was 11 */
	{ 10, 0, 3, 2 },	/* LK: 8; was 11 */
} ;

/* the first Marvel vs. Capcom's low Shield Slash and the one up in the air. This game kept their pictures, boxes, the
   shield's places and most of its flight, but not the animations */
static const struct { Uint8 prm, ctr, end, foot, stop, se ; Uint16 spr, hold, box ; } cap_slash[] = {
	{ 0, 3, 0, 0x74, 0x80, 0, 450, 0x171, 4 }, { 0, 4, 0, 0x74, 0x81, 0x16, 451, 0x171, 4 }, { 0, 4, 0, 0x74, 0x80, 0, 452, 0x172, 4 },
	{ 0, 4, 0, 0x74, 0x80, 0, 453, 0x172, 4 }, { 0, 4, 0, 0x74, 0x80, 0, 454, 0x173, 4 }, { 0, 3, 0, 0x74, 0x80, 0, 455, 0x174, 0x31 },
	{ 1, 3, 0, 0x96, 0x80, 0, 456, 0x175, 5 }, { 0, 2, 0, 0x96, 0x80, 0, 457, 0x175, 5 }, { 0, 2, 0, 0x96, 0x80, 0, 458, 0x175, 5 },
	{ 0, 2, 0, 0x96, 0x80, 0, 459, 0x175, 5 }, { 0, 8, 0, 0x96, 0x80, 0, 460, 0x176, 5 }, { 0, 8, 0, 0x96, 0x40, 0, 460, 0x176, 5 },
	{ 0, 6, 0x80, 0x11, 0x40, 0, 65, 0x177, 4 },
	{ 0, 4, 0, 0x20, 0x80, 0, 390, 0x178, 6 }, { 0, 4, 0, 0x20, 0x81, 0x16, 391, 0x178, 6 }, { 0, 2, 0, 0x20, 0x80, 0, 392, 0x179, 6 },
	{ 0, 2, 0, 0x20, 0x80, 0, 393, 0x17a, 6 }, { 0, 2, 0, 0x20, 0x80, 0, 394, 0x17b, 0x32 }, { 1, 2, 0, 0x20, 0x80, 0, 395, 0x17b, 6 },
	{ 0, 2, 0, 0x20, 0x80, 0, 396, 0x17b, 6 }, { 0, 2, 0, 0x20, 0x80, 0, 397, 0x17b, 6 }, { 0, 2, 0, 0x20, 0x80, 0, 398, 0x17b, 6 },
	{ 0, 4, 0, 0x20, 0x80, 0, 399, 0x17b, 6 }, { 0, 8, 0, 0x20, 0x80, 0, 400, 0x17b, 6 }, { 0, 8, 0, 0x20, 0x40, 0, 400, 0x17b, 6 },
	{ 0, 4, 0, 0x20, 0x40, 0, 419, 0x17d, 6 }, { 0, 4, 0x80, 0x20, 0x40, 0, 422, 0x17e, 6 },
} ;
#define CAP_SLASH_FRAMES	( sizeof( cap_slash ) / sizeof( cap_slash[0] ) )

/* the medium specials' animations: the heavy one's frames with that game's lengths */
static const struct { Uint8 from, cnt, ctr[11] ; } cap_med[] = {
	{ 6, 11, { 1, 1, 4, 2, 2, 8, 4, 6, 4, 2, 2 } },		/* Stars & Stripes without the shield */
	{ 10, 11, { 1, 1, 4, 2, 2, 16, 2, 6, 4, 2, 2 } },	/* and with it */
	{ 14, 9, { 3, 4, 3, 4, 18, 4, 22, 6, 2 } },			/* Charging Star */
} ;

static HIT_DATA cap_hit[8][PL0B_ROW_CNT] ;
static Uint8 cap_buff[8][( CAP_SLASH_FRAMES + 11 + 11 + 9 ) * 20 + CAP_MOD_CNT * 4] __attribute__(( aligned( 4 ) )) ;
static Uint32 cap_group[8][CAP_MOD_CNT] ;

/*==============================================================*/
static void cap_set( PLAYER_WORK *pl_w, int no )
{
	Uint8 *top = ( Uint8 * )pl_w->char_adrs ;
	Uint8 *to = cap_buff[no & 7], *fr, *start ;
	Uint32 *group = cap_group[no & 7] ;
	Uint32 *dir = ( Uint32 * )( top + pl_w->char_ofs ) ;
	Uint32 *tbl = ( Uint32 * )( top + dir[Char_Special] ) ;
	Uint32 next ;
	unsigned i, n, size ;

	/* the copies go in with ULTIMATE off too: nothing plays them then */
	start = to ;
	for( i = n = 0 ; i < CAP_SLASH_FRAMES ; i ++ ){
		memcpy( to, top + tbl[0], 20 ) ;
		to[0] = cap_slash[i].prm ;
		to[1] = 0 ;
		to[2] = cap_slash[i].ctr ;
		to[3] = cap_slash[i].end ;
		*( Uint16 * )( to + 4 ) = cap_slash[i].spr ;
		to[9] = cap_slash[i].foot ;
		to[10] = cap_slash[i].stop ;
		to[11] = 0 ;
		to[12] = cap_slash[i].se ;
		*( Uint16 * )( to + 16 ) = cap_slash[i].hold ;
		*( Uint16 * )( to + 18 ) = cap_slash[i].box ;
		to += 20 ;
		if( cap_slash[i].end ){
			group[n ++] = ( Uint32 )( start - top ) ;
			*( Uint32 * )to = ( Uint32 )( start - top ) ;
			start = to += 4 ;
		}
	}
	for( i = 0 ; i < sizeof( cap_med ) / sizeof( cap_med[0] ) ; i ++ ){
		fr = top + tbl[cap_med[i].from] ;
		size = cap_med[i].cnt * 20 ;
		memcpy( to, fr, size + 4 ) ;	/* and the word after the last frame: where it goes on from */
		next = *( Uint32 * )( fr + size ) ;
		if( next >= tbl[cap_med[i].from] && next < tbl[cap_med[i].from] + size ) next += ( Uint32 )( to - fr ) ;	/* in the copy itself */
		*( Uint32 * )( to + size ) = next ;
		for( n = 0 ; n < cap_med[i].cnt ; n ++ ) to[n * 20 + 2] = cap_med[i].ctr[n] ;
		group[CAP_STARS + i] = ( Uint32 )( to - top ) ;
		to += size + 4 ;
	}
	dir[Char_Cap_Mod] = ( Uint32 )( ( Uint8 * )group - top ) ;
	if( !mod_ultimate( PL_CAPTAIN_AMERICA ) ) return ;
	/* the rows, with room after this game's for the medium ones */
	memcpy( cap_hit[no & 7], pl_w->hit_data_tbl, ( pl0b_at_upper + 1 ) * sizeof( HIT_DATA ) ) ;
	pl_w->hit_data_tbl = cap_hit[no & 7] ;
	for( i = 0 ; i < sizeof( cap_row ) / sizeof( cap_row[0] ) ; i ++ ){
		memcpy( &pl_w->hit_data_tbl[cap_row[i].no], &pl_w->hit_data_tbl[cap_row[i].from], sizeof( HIT_DATA ) ) ;
		fr = ( Uint8 * )&pl_w->hit_data_tbl[cap_row[i].no] ;
		fr[R_DAMAGE] = cap_row[i].dmg ;
		fr[R_VECTOR] = cap_row[i].vec ;
		fr[R_POWER] = cap_row[i].pow ;
	}
	for( i = 0 ; i < sizeof( cap_val ) / sizeof( cap_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[cap_val[i].no] )[cap_val[i].at] = cap_val[i].val ;
	for( i = 0 ; i < sizeof( cap_time ) / sizeof( cap_time[0] ) ; i ++ ){
		tbl = ( Uint32 * )( top + dir[cap_time[i].group] ) ;
		box_retime( pl_w, top + tbl[cap_time[i].no], cap_time[i].startup, cap_time[i].recovery ) ;
	}
	for( i = 0 ; i < sizeof( cap_ctr ) / sizeof( cap_ctr[0] ) ; i ++ ){
		tbl = ( Uint32 * )( top + dir[cap_ctr[i].group] ) ;
		( top + tbl[cap_ctr[i].no] )[cap_ctr[i].frame * 20 + 2] = cap_ctr[i].ctr ;
	}
}

/****************************************************************/
/*			War Machine and Iron Man							*/
/*			The same armor twice, from Marvel Super Heroes and	*/
/*			the first Marvel vs. Capcom: War Machine takes only	*/
/*			the stronger damage, Iron Man only the faster		*/
/*			timing												*/
/****************************************************************/
static const struct { Uint8 no, at, val ; } warm_val[] = {
	{ 0x00, R_DAMAGE, 10 },	/* standing LP; was 4 */
	{ 0x01, R_DAMAGE, 12 },	/* standing MP; was 7 */
	{ 0x02, R_DAMAGE, 20 },	/* standing HP; was 13 */
	{ 0x03, R_DAMAGE, 10 },	/* standing LK; was 4 */
	{ 0x04, R_DAMAGE, 12 },	/* standing MK; was 7 */
	{ 0x05, R_DAMAGE, 20 },	/* standing HK; was 13 */
	{ 0x06, R_DAMAGE, 10 },	/* crouching LP; was 4 */
	{ 0x07, R_DAMAGE, 12 },	/* crouching MP; was 7 */
	{ 0x09, R_DAMAGE, 10 },	/* crouching LK; was 4 */
	{ 0x0a, R_DAMAGE, 10 },	/* crouching MK; was 7 */
	{ 0x0b, R_DAMAGE, 12 },	/* crouching HK; was 10 */
	{ 0x0c, R_DAMAGE, 7 },	/* jumping LP; was 4 */
	{ 0x0d, R_DAMAGE, 10 },	/* jumping MP; was 7 */
	{ 0x0e, R_DAMAGE, 18 },	/* jumping HP; was 13 */
	{ 0x0f, R_DAMAGE, 7 },	/* jumping LK; was 4 */
	{ 0x10, R_DAMAGE, 9 },	/* jumping MK; was 7 */
	{ 0x11, R_DAMAGE, 18 },	/* jumping HK; was 13 */
	{ 0x12, R_DAMAGE, 18 },	/* jumping up + HP; was 13 */
	{ 0x13, R_DAMAGE, 18 },	/* jumping down + HP; was 13 */
	{ 0x14, R_DAMAGE, 18 },	/* jumping up + HK; was 13 */
	{ 0x35, R_DAMAGE, 12 },	/* crouching HP's laser; was 6 */
	{ 0x30, R_DAMAGE, 12 },	/* the parts behind it; was 6 */
	{ 0x32, R_DAMAGE, 13 },	/* Smart Bomb; was 9 */
	{ 0x33, R_DAMAGE, 15 },	/* Repulsor Blast, first and last shot; was 12 */
	{ 0x3b, R_DAMAGE, 15 },	/* Repulsor Blast, the others; was 12 */
	{ 0x42, R_DAMAGE, 6 },	/* Proton Cannon's shots; was 3 */
	{ 0x43, R_DAMAGE, 6 },	/* Proton Cannon's shots; was 3 */
	{ 0x44, R_DAMAGE, 5 },	/* a Shoulder Cannon missile, as Unibeam in Marvel Super Heroes; was 4 */
	{ 0x40, R_DAMAGE, 6 },	/* War Destroyer's bombs falling; was 5 */
} ;

/* his damage stays this game's: only the hit stops */
static const struct { Uint8 no, at, val ; } iron_val[] = {
	{ 0x01, R_STOP, 10 },	/* standing MP: Marvel Super Heroes */
	{ 0x04, R_STOP, 10 },	/* standing MK: Marvel Super Heroes */
	{ 0x06, R_STOP, 8 },	/* crouching LP: Marvel Super Heroes */
	{ 0x0b, R_STOP, 10 },	/* crouching HK: Marvel Super Heroes */
	{ 0x0c, R_STOP, 8 },	/* the jumping normals: Marvel Super Heroes */
	{ 0x0d, R_STOP, 8 },
	{ 0x0e, R_STOP, 8 },
	{ 0x0f, R_STOP, 8 },
	{ 0x10, R_STOP, 8 },
	{ 0x11, R_STOP, 8 },
	{ 0x12, R_STOP, 8 },
	{ 0x13, R_STOP, 8 },
	{ 0x14, R_STOP, 8 },
} ;

/* Iron Man's ground normals: start-up and recovery, 0 to leave */
static const struct { Uint8 group, no, startup, recovery ; } iron_time[] = {
	{ 7, 0, 3, 0 }, { 7, 1, 5, 7 },	/* standing LP, MP; was 4, 7 and 9 */
	{ 8, 0, 3, 0 },					/* standing LK; was 4 */
	{ 9, 0, 4, 0 }, { 9, 1, 0, 14 },	/* crouching LP, MP; was 5, 17 */
	{ 10, 0, 3, 0 }, { 10, 2, 7, 25 },	/* crouching LK, HK; was 4, 11 and 36 */
} ;

/* single frames' lengths */
typedef struct { Uint8 no, frame, ctr ; } ARMOR_LEN ;
static const ARMOR_LEN iron_len[] = {
	{ 10, 14, 4 }, { 10, 15, 4 }, { 10, 16, 4 },	/* Smart Bomb on the ground, its end, as in Marvel Super Heroes */
	{ 6, 0, 1 }, { 6, 1, 3 }, { 7, 0, 1 }, { 7, 1, 7 },	/* Repulsor Blast's start, as there: 7 > 4, 11 > 8 */
	{ 4, 0, 3 },	/* light Unibeam in the air: with s_pl33.c's shorter wait, War Machine's 5 frames in the first Marvel vs. Capcom */
} ;

/*==============================================================*/
static Uint8 *armor_frame( PLAYER_WORK *pl_w, int group, int no )
{
	Uint8 *top = ( Uint8 * )pl_w->char_adrs ;
	Uint32 *tbl = ( Uint32 * )( top + pl_w->char_ofs ) ;

	tbl = ( Uint32 * )( top + tbl[group] ) ;
	return top + tbl[no] ;
}

/*==============================================================*/
static void armor_len_set( PLAYER_WORK *pl_w, const ARMOR_LEN *len, unsigned n )
{
	for( ; n ; n --, len ++ ) armor_frame( pl_w, Char_Special, len->no )[len->frame * 20 + 2] = len->ctr ;
}

/*==============================================================*/
static void warm_set( PLAYER_WORK *pl_w )
{
	unsigned i ;

	if( !mod_ultimate( PL_WAR_MACHINE ) ) return ;
	for( i = 0 ; i < sizeof( warm_val ) / sizeof( warm_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[warm_val[i].no] )[warm_val[i].at] = warm_val[i].val ;
	/* the second jab: as the first, with the strongest push */
	memcpy( &pl_w->hit_data_tbl[pl2e_at_stand_lp_2], &pl_w->hit_data_tbl[0x00], 28 ) ;
	pl_w->hit_data_tbl[pl2e_at_stand_lp_2].damage_kind |= 8 ;
}

/*==============================================================*/
static void iron_set( PLAYER_WORK *pl_w )
{
	static const Uint8 kick_mk[19] = { 4, 2, 2, 2, 2, 2, 2, 2, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 } ;
	Uint8 *fr ;
	unsigned i ;

	if( !mod_ultimate( PL_IRON_MAN ) ) return ;
	for( i = 0 ; i < sizeof( iron_val ) / sizeof( iron_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[iron_val[i].no] )[iron_val[i].at] = iron_val[i].val ;
	/* the second light punches: as the first, with the strongest push */
	memcpy( &pl_w->hit_data_tbl[pl33_at_stand_lp_2], &pl_w->hit_data_tbl[0x00], 28 ) ;
	memcpy( &pl_w->hit_data_tbl[pl33_at_crouch_lp_2], &pl_w->hit_data_tbl[0x06], 28 ) ;
	pl_w->hit_data_tbl[pl33_at_stand_lp_2].damage_kind |= 8 ;
	pl_w->hit_data_tbl[pl33_at_crouch_lp_2].damage_kind |= 8 ;
	for( i = 0 ; i < sizeof( iron_time ) / sizeof( iron_time[0] ) ; i ++ ) box_retime( pl_w, armor_frame( pl_w, iron_time[i].group, iron_time[i].no ), iron_time[i].startup, iron_time[i].recovery ) ;
	/* standing MK, whose hit is an object: War Machine's 7 frames to it and 21 after (was 10 and 32) */
	fr = armor_frame( pl_w, Char_Stand_K, 1 ) ;
	fr[1 * 20 + 2] = 3 ;
	for( i = 0 ; i < 19 ; i ++ ) if( i != 1 ) fr[i * 20 + 2] = kick_mk[i] ;
	fr = armor_frame( pl_w, Char_Crouch_P, 2 ) ;	/* crouching HP: War Machine's 55 frames; was 59 */
	fr[10 * 20 + 2] = 4 ;
	fr[14 * 20 + 2] = 4 ;
	armor_len_set( pl_w, iron_len, sizeof( iron_len ) / sizeof( iron_len[0] ) ) ;
	armor_frame( pl_w, Char_Crouch_P, 0 )[3 * 20 + 1] = 1 ;	/* crouching LP can be pressed again on its last frames */
	/* the second low kick has pictures and timing here, but lost its boxes: the first one's */
	fr = armor_frame( pl_w, Char_Extra, 8 ) ;
	*( Uint16 * )( fr + 0 * 20 + 18 ) = 28 ;
	*( Uint16 * )( fr + 1 * 20 + 18 ) = 29 ;
	*( Uint16 * )( fr + 2 * 20 + 18 ) = 5 ;
}

/****************************************************************/
/*			Cyclops												*/
/*			Marvel Super Heroes vs. Street Fighter's and X-Men	*/
/*			vs. Street Fighter's numbers where they are better	*/
/*			(the moves themselves: s_pl06.c)					*/
/****************************************************************/
static const struct { Uint8 no, at, val ; } cyc_val[] = {
	{ 0x00, R_DAMAGE, 5 }, { 0x00, R_POWER, 2 },	/* standing LP; was 4, 6 */
	{ 0x03, R_DAMAGE, 5 },	/* LK; was 4 */
	{ 0x04, R_DAMAGE, 8 },	/* MK; was 7 */
	{ 0x06, R_DAMAGE, 5 },	/* crouching LP; was 4 */
	{ 0x07, R_DAMAGE, 9 },	/* crouching MP; was 7 */
	{ 0x0a, R_DAMAGE, 9 },	/* crouching MK; was 7 */
	{ 0x0b, R_DAMAGE, 14 },	/* crouching HK; was 13 */
	{ 0x1b, R_DAMAGE, 10 },	/* standing HK's second kick; was 7 */
	{ 0x20, R_DAMAGE, 26 },	/* Running Neckbreaker; was 20 */
	{ 0x21, R_DAMAGE, 20 },	/* crouching kick throw; was 16 */
	{ 0x22, R_DAMAGE, 26 },	/* punch throw; was 16 */
	{ 0x23, R_DAMAGE, 26 },	/* aimed beam throw; was 16 */
	{ 0x24, R_DAMAGE, 24 },	/* air throw; was 16 */
	{ 0x25, R_DAMAGE, 24 },	/* kick throw; was 16 */
	{ 0x30, R_DAMAGE, 7 },	/* Gene Splice's hits; was 6 */
	{ 0x31, R_DAMAGE, 12 }, { 0x33, R_DAMAGE, 12 },	/* medium and low Optic Blast; was 10 */
	{ 0x32, R_DAMAGE, 14 },	/* upward; was 10 */
	{ 0x34, R_DAMAGE, 13 },	/* in the air; was 10 */
	{ 0x36, R_DAMAGE, 7 }, { 0x37, R_DAMAGE, 8 },	/* Super Optic Blast; was 6 */
	{ 0x38, R_DAMAGE, 8 }, { 0x39, R_DAMAGE, 8 },	/* Mega Optic Blast; was 5, 6 */
	{ 0x3d, R_DAMAGE, 10 },	/* Rapid Punches, third stage; was 8 */
	{ 0x3f, R_DAMAGE, 14 },	/* Cyclone Kick's first hit; was 6 */
	{ 0x42, R_DAMAGE, 16 },	/* Gene Splice's beam at the top; was 4 */
} ;

/* start-up and recovery, 0 to leave */
static const struct { Uint8 group, no, startup, recovery ; } cyc_time[] = {
	{ 7, 0, 2, 0 }, { 7, 1, 7, 11 }, { 7, 3, 4, 0 },	/* standing LP, MP, the second jab */
	{ 8, 3, 0, 11 },									/* the second light kick */
	{ 9, 0, 2, 6 }, { 9, 1, 5, 0 },						/* crouching LP, MP */
	{ 10, 1, 0, 15 }, { 10, 2, 7, 0 },					/* crouching MK, HK */
	{ 21, 45, 10, 0 },									/* Cyclone Kick */
} ;

/* the frames that take the light button again (cg_type: 1 goes on to the second one, 2 back to the first) */
static const struct { Uint8 group, no, from, to, type ; } cyc_win[] = {
	{ 7, 0, 2, 5, 1 }, { 7, 3, 3, 5, 2 },	/* standing LP and its second */
	{ 8, 3, 5, 7, 2 },						/* LK's second; the first has its own still */
	{ 9, 0, 3, 4, 1 },						/* crouching LP */
} ;

/*==============================================================*/
static void cyc_set( PLAYER_WORK *pl_w )
{
	Uint8 *fr ;
	unsigned i ;
	int n ;

	if( !mod_ultimate( PL_CYCLOPS ) ) return ;
	for( i = 0 ; i < sizeof( cyc_val ) / sizeof( cyc_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[cyc_val[i].no] )[cyc_val[i].at] = cyc_val[i].val ;
	/* the second light punch and kick: the first ones', with X-Men vs. Street Fighter's push */
	memcpy( &pl_w->hit_data_tbl[pl06_at_stand_lp_2], &pl_w->hit_data_tbl[0x00], sizeof( HIT_DATA ) ) ;
	memcpy( &pl_w->hit_data_tbl[pl06_at_stand_lk_2], &pl_w->hit_data_tbl[0x03], sizeof( HIT_DATA ) ) ;
	( ( Uint8 * )&pl_w->hit_data_tbl[pl06_at_stand_lp_2] )[R_POWER] = 7 ;
	( ( Uint8 * )&pl_w->hit_data_tbl[pl06_at_stand_lk_2] )[R_POWER] = 8 ;
	for( i = 0 ; i < sizeof( cyc_time ) / sizeof( cyc_time[0] ) ; i ++ ) box_retime( pl_w, armor_frame( pl_w, cyc_time[i].group, cyc_time[i].no ), cyc_time[i].startup, cyc_time[i].recovery ) ;
	for( i = 0 ; i < sizeof( cyc_win ) / sizeof( cyc_win[0] ) ; i ++ ){
		fr = armor_frame( pl_w, cyc_win[i].group, cyc_win[i].no ) ;
		for( n = cyc_win[i].from ; n <= cyc_win[i].to ; n ++ ) fr[n * 20 + 1] = cyc_win[i].type ;
	}
	/* standing and crouching HP: cancel on every frame, as in both older games */
	for( i = 0 ; i < 2 ; i ++ ){
		fr = armor_frame( pl_w, i ? Char_Crouch_P : Char_Stand_P, 2 ) ;
		for( n = 0 ; n < 100 ; n ++ ){
			fr[n * 20 + 10] &= ~CG_ATCK_NG ;
			if( fr[n * 20 + 3] & END_OF_DATA ) break ;
		}
	}
}

/****************************************************************/
/*			Ken													*/
/*			The older games' medium specials, and the best		*/
/*			damage, hit stop, knockback and timing of his		*/
/*			games before this one (MvC1's Ryu in Ken mode		*/
/*			counts). Supers with the toned-down numbers			*/
/****************************************************************/
/* the mediums' rows, and the air throw's: a copy of one of this game's */
static const struct { Uint8 no, from, dmg, pow, vec ; } ken_row[] = {
	{ pl27_at_hadou_m, 0x30, 14, 8, 24 },
	{ pl27_at_shouryuu_m, 0x37, 16, 8, 30 }, { pl27_at_shouryuu_m + 1, 0x38, 12, 13, 29 },
	{ pl27_at_tatsumaki_m, 0x3b, 7, 5, 29 },
	{ pl27_at_jtatsumaki_m, 0x3e, 19, 8, 28 },
	{ pl27_at_jhadou_m, 0x40, 15, 6, 24 },
	{ pl27_at_air_throw, 0x20, 22, 8, 4 },
} ;

static const struct { Uint8 no, at, val ; } ken_val[] = {
	{ 0x00, R_DAMAGE, 6 },	/* standing LP; was 4 */
	{ 0x01, R_DAMAGE, 10 }, { 0x01, R_STOP, 10 },	/* MP; was 5, 11 */
	{ 0x02, R_DAMAGE, 16 }, { 0x02, R_STOP, 10 },	/* HP; was 13, 12 */
	{ 0x03, R_DAMAGE, 6 },	/* LK; was 4 */
	{ 0x19, R_DAMAGE, 4 },	/* standing MK's second hit; was 3 */
	{ 0x05, R_DAMAGE, 15 },	/* HK; was 13 */
	{ 0x06, R_DAMAGE, 6 },	/* crouching LP; was 4 */
	{ 0x07, R_DAMAGE, 11 }, { 0x07, R_STOP, 10 },	/* MP; was 7, 11 */
	{ 0x08, R_DAMAGE, 14 },	/* HP; was 13 */
	{ 0x09, R_DAMAGE, 6 },	/* LK; was 4 */
	{ 0x0a, R_DAMAGE, 11 },	/* MK; was 7 */
	{ 0x0b, R_DAMAGE, 15 },	/* HK; was 13 */
	{ 0x0c, R_DAMAGE, 5 },	/* jumping LP; was 4 */
	{ 0x14, R_DAMAGE, 5 },	/* LK; was 4 */
	{ 0x15, R_DAMAGE, 8 },	/* MK; was 7 */
	{ 0x10, R_DAMAGE, 9 },	/* MK with the stick up; was 7 */
	{ 0x11, R_DAMAGE, 15 },	/* HK with the stick up; was 13 */
	{ 0x13, R_DAMAGE, 6 },	/* the forward kick's second hit; was 5 */
	{ 0x20, R_DAMAGE, 24 },	/* punch throw; was 16 */
	{ 0x22, R_DAMAGE, 16 },	/* rolling throw, letting go; was 8 */
	{ 0x30, R_DAMAGE, 14 }, { 0x31, R_DAMAGE, 14 }, { 0x31, R_POWER, 8 },	/* Hadouken; was 12, 12, 10 */
	{ 0x40, R_DAMAGE, 15 },	/* in the air; was 12 */
	{ 0x34, R_STOP, 8 },	/* light Shoryuken rising; was 10 */
	{ 0x38, R_DAMAGE, 8 }, { 0x39, R_DAMAGE, 8 },	/* heavy Shoryuken's later hits; was 6 */
	{ 0x50, R_DAMAGE, 16 },	/* Shoryuken in the air; was 14 */
	{ 0x3a, R_DAMAGE, 7 }, { 0x3b, R_DAMAGE, 7 },	/* Tatsumaki; was 3, 4 */
	{ 0x3d, R_DAMAGE, 19 }, { 0x3e, R_DAMAGE, 19 },	/* in the air; was 15, 17 */
	{ 0x4a, R_DAMAGE, 4 }, { 0x4b, R_DAMAGE, 16 }, { 0x4f, R_DAMAGE, 6 },	/* Shoryu Reppa; was 3, 8, 4 */
	{ 0x4c, R_DAMAGE, 10 }, { 0x4d, R_DAMAGE, 4 },	/* Shinryuken; was 4, 3 */
	{ 0x52, R_DAMAGE, 5 },	/* Shippu's opening kicks; was 3 */
} ;

/* the timings: the shortest start-up and recovery of the games before. 0 leaves it as it is */
static const struct {
	Uint8	group, no, startup, recovery ;
} ken_time[] = {
	{ 7, 0, 3, 3 }, { 7, 1, 4, 14 }, { 7, 2, 6, 0 },	/* standing LP, MP, HP */
	{ 8, 0, 3, 6 }, { 8, 2, 11, 21 },	/* standing LK, HK */
	{ 9, 0, 3, 4 }, { 9, 1, 5, 8 }, { 9, 2, 5, 11 },	/* crouching LP, MP, HP */
	{ 10, 0, 0, 4 }, { 10, 1, 6, 8 }, { 10, 2, 7, 26 },	/* crouching LK, MK, HK */
	{ Char_Special, 2, 4, 16 }, { Char_Special, 3, 0, 16 }, { Char_Special, pl27_ch_shouryuu_m, 0, 16 },	/* Shoryuken */
	{ Char_Super, 0, 5, 0 },	/* Shoryu Reppa */
} ;

/* the air Hadouken's frames from the eighth on, which have no attack box: 46 in all for the light (was 52), 48 for the
   heavy (was 56) */
static const struct { Uint8 no, ctr[11] ; } ken_rest[] = {
	{ 14, { 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 4 } },
	{ 15, { 2, 2, 2, 2, 2, 2, 3, 4, 3, 4, 4 } },
	{ pl27_ch_jhadou_m, { 2, 2, 2, 2, 2, 2, 3, 3, 3, 4, 4 } },	/* the medium: 47 */
} ;

/* the medium Shoryuken's lengths (Marvel Super Heroes vs. Street Fighter), on a copy of the light's frames */
static const Uint8 ken_srk_ctr[13] = { 1, 1, 2, 4, 10, 12, 6, 2, 2, 1, 7, 3, 3 } ;

#define KEN_SPECIALS	29	/* Char_Special's animations */
#define KEN_FRAMES		( 15 + 18 + 13 )	/* the mediums' */

static Uint8 ken_buff[8][KEN_FRAMES * 20 + 3 * 4] __attribute__(( aligned( 4 ) )) ;
static Uint32 ken_group[8][KEN_SPECIALS + 3] ;

/* the medium Hadouken, air Hadouken and Shoryuken, built from the light's frames and added after Char_Special's */
static void ken_med_put( PLAYER_WORK *pl_w, int no )
{
	static const struct { Uint8 from, cnt ; } med[3] = { { 0, 15 }, { 14, 18 }, { 2, 13 } } ;
	Uint8 *top = ( Uint8 * )pl_w->char_adrs ;
	Uint32 *dir = ( Uint32 * )( top + pl_w->char_ofs ) ;
	Uint32 *group = ken_group[no & 7], *tbl = ( Uint32 * )( top + dir[Char_Special] ) ;
	Uint8 *to = ken_buff[no & 7] ;
	unsigned i, n ;

	if( tbl == group ) return ;	/* already there */
	for( i = 0 ; i < KEN_SPECIALS ; i ++ ) group[i] = tbl[i] ;
	for( i = 0 ; i < 3 ; i ++ ){
		group[KEN_SPECIALS + i] = ( Uint32 )( to - top ) ;
		memcpy( to, top + tbl[med[i].from], med[i].cnt * 20 ) ;
		if( med[i].from == 0 ) to[14 * 20 + 2] = 3 ;	/* the medium Hadouken ends between the light's 2 and the heavy's 4 */
		if( med[i].from == 2 ){
			for( n = 0 ; n < 13 ; n ++ ) to[n * 20 + 2] = ken_srk_ctr[n] ;
			to[3 * 20] = pl27_at_shouryuu_m ;	/* its two hits' rows */
			to[4 * 20] = pl27_at_shouryuu_m + 1 ;
		}
		to += med[i].cnt * 20 ;
		*( Uint32 * )to = ( Uint32 )( to - 20 - top ) ;	/* after its last frame, that one again */
		to += 4 ;
	}
	dir[Char_Special] = ( Uint32 )( ( Uint8 * )group - top ) ;
}

/*==============================================================*/
static void ken_set( PLAYER_WORK *pl_w, int no )
{
	Uint8 *top = ( Uint8 * )pl_w->char_adrs ;
	Uint32 *dir = ( Uint32 * )( top + pl_w->char_ofs ), *tbl ;
	Uint8 *frame ;
	unsigned i, n ;

	ken_med_put( pl_w, no ) ;	/* with ULTIMATE off too: nothing plays them then */
	if( !mod_ultimate( PL_KEN ) ) return ;
	for( i = 0 ; i < sizeof( ken_row ) / sizeof( ken_row[0] ) ; i ++ ){
		Uint8 *row = ( Uint8 * )&pl_w->hit_data_tbl[ken_row[i].no] ;

		memcpy( row, &pl_w->hit_data_tbl[ken_row[i].from], 28 ) ;
		row[R_DAMAGE] = ken_row[i].dmg ;
		row[R_POWER] = ken_row[i].pow ;
		row[R_VECTOR] = ken_row[i].vec ;
	}
	for( i = 0 ; i < sizeof( ken_val ) / sizeof( ken_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[ken_val[i].no] )[ken_val[i].at] = ken_val[i].val ;
	for( i = 0 ; i < sizeof( ken_rest ) / sizeof( ken_rest[0] ) ; i ++ ){
		tbl = ( Uint32 * )( top + dir[Char_Special] ) ;
		frame = top + tbl[ken_rest[i].no] + 7 * 20 ;
		for( n = 0 ; n < 11 ; n ++ ) frame[n * 20 + 2] = ken_rest[i].ctr[n] ;
	}
	for( i = 0 ; i < sizeof( ken_time ) / sizeof( ken_time[0] ) ; i ++ ){
		tbl = ( Uint32 * )( top + dir[ken_time[i].group] ) ;
		box_retime( pl_w, top + tbl[ken_time[i].no], ken_time[i].startup, ken_time[i].recovery ) ;
	}
}

/****************************************************************/
/*			Akuma												*/
/*			X-Men vs. Street Fighter, Marvel Super Heroes vs.	*/
/*			Street Fighter and Ryu's Akuma mode in the first	*/
/*			Marvel vs. Capcom									*/
/****************************************************************/
static const struct { Uint8 no, at, val ; } aku_val[] = {
	{ 0x00, R_DAMAGE, 6 },	/* standing LP; was 4 */
	{ 0x01, R_DAMAGE, 10 },	/* MP; was 7 */
	{ 0x02, R_DAMAGE, 16 },	/* HP; was 13 */
	{ 0x03, R_DAMAGE, 6 },	/* LK; was 4 */
	{ 0x04, R_DAMAGE, 8 }, { 0x04, R_POWER, 4 }, { 0x04, R_METER, 6 },	/* MK; was 7, 6, 3 */
	{ 0x19, R_DAMAGE, 6 },	/* its second hit; was 4 */
	{ 0x05, R_DAMAGE, 17 },	/* HK; was 13 */
	{ 0x06, R_DAMAGE, 6 },	/* crouching LP; was 4 */
	{ 0x07, R_DAMAGE, 11 }, { 0x07, R_STOP, 10 },	/* MP; was 7, 11 */
	{ 0x08, R_DAMAGE, 14 },	/* HP; was 13 */
	{ 0x09, R_DAMAGE, 6 },	/* LK; was 4 */
	{ 0x0a, R_DAMAGE, 11 },	/* MK; was 7 */
	{ 0x0b, R_DAMAGE, 15 },	/* HK; was 13 */
	{ 0x0c, R_DAMAGE, 5 },	/* jumping LP; was 4 */
	{ 0x16, R_DAMAGE, 5 },	/* LK; was 4, 8 */
	{ 0x17, R_DAMAGE, 9 },	/* MK; was 7 */
	{ 0x10, R_DAMAGE, 9 },	/* MK with the stick up; was 7 */
	{ 0x11, R_DAMAGE, 15 },	/* HK with the stick up; was 13 */
	{ 0x12, R_DAMAGE, 7 },	/* forward + MP's first hit; was 4 */
	{ 0x14, R_DAMAGE, 14 }, { 0x14, R_POWER, 8 },	/* forward + MK; was 13, 10 */
	{ 0x20, R_DAMAGE, 23 },	/* the kick throw; was 16 */
	{ 0x21, R_DAMAGE, 21 },	/* the punch throw; was 16 */
	{ 0x23, R_DAMAGE, 20 },	/* Jigoku Guruma; was 16 */
	{ 0x31, R_POWER, 8 },	/* the heavy Gou Hadouken; was 10 */
	{ 0x40, R_DAMAGE, 15 }, { 0x41, R_DAMAGE, 15 },	/* the air fireball; was 13 */
	{ 0x33, R_DAMAGE, 20 },	/* the light Gou Shoryuken, close; was 19 */
	{ 0x34, R_DAMAGE, 18 }, { 0x34, R_STOP, 8 },	/* rising; was 16, 10 */
	{ 0x35, R_METER, 10 },	/* the heavy one; was 8 */
	{ 0x36, R_DAMAGE, 7 }, { 0x37, R_DAMAGE, 7 },	/* its later hits; was 4 */
	{ 0x3a, R_DAMAGE, 8 }, { 0x3b, R_DAMAGE, 7 },	/* Tatsumaki, light and heavy; was 6, 5 */
	{ 0x3d, R_DAMAGE, 18 }, { 0x3e, R_DAMAGE, 18 },	/* in the air; was 14, 17 */
	{ 0x15, R_DAMAGE, 7 },	/* the dive kick; was 4 */
	{ 0x55, R_DAMAGE, 6 }, { 0x56, R_DAMAGE, 6 },	/* Messatsu Gou Hadou; was 4 */
	{ 0x57, R_DAMAGE, 5 }, { 0x58, R_DAMAGE, 5 },	/* Tenma Gou Zankuu; was 4 */
	{ 0x49, R_DAMAGE, 9 }, { 0x4a, R_DAMAGE, 4 },	/* Messatsu Gou Shoryu's first and middle hits; was 4, 2 */
	{ 0x4f, R_STOP, 10 }, { 0x4b, R_STOP, 10 },	/* its first and last big hits; was 20 */
} ;

/* the medium specials' rows: copies with their own damage, and for the Shoryuken its own knock-back and meter */
static const struct { Uint8 no, from, dmg ; } aku_row[] = {
	{ pl1e_at_shouryuu_m, 0x35, 16 }, { pl1e_at_shouryuu_m2, 0x37, 11 },	/* the heavy one's first and last hits */
	{ pl1e_at_tatsu_m, 0x3a, 8 }, { pl1e_at_jtatsu_m, 0x3d, 18 },
	{ pl1e_at_hadou_m, 0x31, 14 }, { pl1e_at_zankuu_m, 0x40, 15 },
} ;

/* the normals and the Shoryukens: the shortest start-up and recovery of the games before */
static const struct { Uint8 group, no, startup, recovery ; } aku_time[] = {
	{ 7, 0, 3, 0 }, { 8, 0, 3, 0 }, { 8, 2, 9, 0 }, { 9, 0, 3, 0 },	/* standing LP, LK, HK, crouching LP */
	{ Char_Special, 2, 0, 18 }, { Char_Special, 3, 0, 18 },	/* light and heavy Shoryuken */
} ;

/* frames with no attack box, so their lengths are set one by one: from frame "from", 0 from the end */
static const struct { Uint8 group, no, from, ctr[13] ; } aku_ctr[] = {
	{ Char_Special, 0, 0, { 1, 4, 1, 1, 3, 4, 4, 4, 4, 4, 4, 4, 4 } },	/* light Gou Hadouken: the fireball on frame 7, */
	{ Char_Special, 0, 13, { 3, 3 } },									/* 48 in all */
	{ Char_Special, 1, 0, { 1, 4, 1 } },								/* heavy: 47 */
	{ Char_Special, 25, 0, { 6 } },										/* the dive kick, light */
	{ Char_Special, 26, 0, { 10 } },									/* and heavy */
	{ Char_Super, 0, 0, { 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 } },				/* Messatsu Gou Shoryu's start */
	{ Char_Super, 1, 1, { 16 } },										/* Messatsu Gou Hadou starts 5 sooner */
	{ Char_Super, 2, 0, { 3, 3, 3, 3, 3, 3, 3, 7 } },					/* and recovers in 28, not 36 */
} ;

/* the medium specials' animations: one of this game's, with its own lengths. prm is the row a frame changes to */
static const struct { Uint8 from, cnt, ctr[15] ; } aku_med[] = {
	/* Shoryuken: the heavy one's frames. The seventh holds him until he lands, so it must outlast the rise: any shorter and the
	   animation runs out in the air and starts over */
	{ 3, 12, { 1, 4, 4, 6, 4, 4, 12, 2, 1, 2, 1, 1 } },
	{ 0, 15, { 1, 4, 1, 1, 3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 3 } },			/* Gou Hadouken: 49 in all */
	{ 14, 13, { 2, 6, 3, 1, 3, 3, 3, 3, 3, 3, 3, 3, 5 } },				/* in the air: 41 */
	{ 25, 3, { 8, 4, 6 } },												/* the dive kick */
} ;
#define AKU_MED_CNT		4
#define AKU_MED_FRAMES	( 12 + 15 + 13 + 3 )

static HIT_DATA aku_hit[8][PL1E_ROW_CNT] ;
static Uint8 aku_buff[8][AKU_MED_FRAMES * 20 + AKU_MED_CNT * 4] __attribute__(( aligned( 4 ) )) ;
static Uint32 aku_group[8][AKU_MED_CNT] ;

/*==============================================================*/
static void aku_set( PLAYER_WORK *pl_w, int no )
{
	Uint8 *top = ( Uint8 * )pl_w->char_adrs ;
	Uint8 *to = aku_buff[no & 7], *fr, *row ;
	Uint32 *group = aku_group[no & 7] ;
	Uint32 *dir = ( Uint32 * )( top + pl_w->char_ofs ) ;
	Uint32 *tbl = ( Uint32 * )( top + dir[Char_Special] ) ;
	Uint32 next ;
	unsigned i, k, size ;

	/* the copies go in first, from the game's own frames, and with ULTIMATE off too: nothing plays them then */
	for( i = 0 ; i < AKU_MED_CNT ; i ++ ){
		fr = top + tbl[aku_med[i].from] ;
		size = aku_med[i].cnt * 20 ;
		memcpy( to, fr, size + 4 ) ;	/* and the word after the last frame: where it goes on from */
		next = *( Uint32 * )( fr + size ) ;
		if( next >= tbl[aku_med[i].from] && next < tbl[aku_med[i].from] + size ) next += ( Uint32 )( to - fr ) ;	/* in the copy itself */
		*( Uint32 * )( to + size ) = next ;
		for( k = 0 ; k < aku_med[i].cnt ; k ++ ) to[k * 20 + 2] = aku_med[i].ctr[k] ;
		if( i == AKU_SHOURYUU_M ){	/* two hits: the first from the start, the second on frame 6 */
			for( k = 0 ; k < aku_med[i].cnt ; k ++ ) to[k * 20] = k == 2 ? pl1e_at_shouryuu_m2 : 0 ;
		}
		group[i] = ( Uint32 )( to - top ) ;
		to += size + 4 ;
	}
	dir[Char_Aku_Mod] = ( Uint32 )( ( Uint8 * )group - top ) ;
	if( !mod_ultimate( PL_AKUMA ) ) return ;
	/* the rows, with room after this game's for the medium ones */
	memcpy( aku_hit[no & 7], pl_w->hit_data_tbl, pl1e_at_shouryuu_m * sizeof( HIT_DATA ) ) ;
	pl_w->hit_data_tbl = aku_hit[no & 7] ;
	for( i = 0 ; i < sizeof( aku_val ) / sizeof( aku_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[aku_val[i].no] )[aku_val[i].at] = aku_val[i].val ;
	for( i = 0 ; i < sizeof( aku_row ) / sizeof( aku_row[0] ) ; i ++ ){
		memcpy( &pl_w->hit_data_tbl[aku_row[i].no], &pl_w->hit_data_tbl[aku_row[i].from], sizeof( HIT_DATA ) ) ;
		( ( Uint8 * )&pl_w->hit_data_tbl[aku_row[i].no] )[R_DAMAGE] = aku_row[i].dmg ;
	}
	/* the medium Shoryuken's knock-back and meter, from the first Marvel vs. Capcom */
	row = ( Uint8 * )&pl_w->hit_data_tbl[pl1e_at_shouryuu_m] ;
	row[R_POWER] = 8 ;
	row[R_METER] = 10 ;
	row = ( Uint8 * )&pl_w->hit_data_tbl[pl1e_at_shouryuu_m2] ;
	row[R_VECTOR] = 0x1d ;
	row[R_POWER] = 13 ;
	row[R_METER] = 8 ;
	for( i = 0 ; i < sizeof( aku_time ) / sizeof( aku_time[0] ) ; i ++ ){
		tbl = ( Uint32 * )( top + dir[aku_time[i].group] ) ;
		box_retime( pl_w, top + tbl[aku_time[i].no], aku_time[i].startup, aku_time[i].recovery ) ;
	}
	for( i = 0 ; i < sizeof( aku_ctr ) / sizeof( aku_ctr[0] ) ; i ++ ){
		tbl = ( Uint32 * )( top + dir[aku_ctr[i].group] ) ;
		fr = top + tbl[aku_ctr[i].no] + aku_ctr[i].from * 20 ;
		for( k = 0 ; k < 13 && aku_ctr[i].ctr[k] ; k ++ ) fr[k * 20 + 2] = aku_ctr[i].ctr[k] ;
	}
}

/****************************************************************/
/*			Dhalsim												*/
/*			The best damage, knockback and timing of his games	*/
/*			before this one, and their medium Yoga Blast		*/
/****************************************************************/
static const struct { Uint8 no, at, val ; } dhal_val[] = {
	{ 0x00, R_DAMAGE, 4 }, { 0x01, R_DAMAGE, 8 },	/* standing LP, MP; were 3, 6 */
	{ 0x03, R_DAMAGE, 4 }, { 0x04, R_DAMAGE, 8 }, { 0x05, R_DAMAGE, 14 },	/* LK, MK, HK; were 3, 6, 12 */
	{ 0x06, R_DAMAGE, 4 }, { 0x07, R_DAMAGE, 8 }, { 0x08, R_DAMAGE, 13 },	/* crouching punches; were 3, 6, 12 */
	{ 0x09, R_DAMAGE, 4 }, { 0x0a, R_DAMAGE, 7 }, { 0x0b, R_DAMAGE, 13 },	/* crouching kicks; were 3, 6, 12 */
	{ 0x30, R_DAMAGE, 4 }, { 0x33, R_DAMAGE, 4 }, { 0x34, R_DAMAGE, 8 }, { 0x37, R_DAMAGE, 8 },	/* long range; were 3, 3, 6, 6 */
	{ 0x13, R_DAMAGE, 4 },	/* LK drill; was 3 */
	 { 0x31, R_POWER, 4 },
	{ 0x4f, R_DAMAGE, 9 }, { 0x50, R_DAMAGE, 9 },	/* heavy (and medium) Yoga Flame and Blast, per hit; were 7 */
	{ 0x26, R_DAMAGE, 4 }, { 0x20, R_DAMAGE, 16 },	/* the hold throw: each hit and the end; were 3, 10 */
	{ 0x21, R_DAMAGE, 24 }, { 0x23, R_DAMAGE, 16 }, { 0x24, R_DAMAGE, 16 },	/* punch, air and kick throws; were 16, 8, 8 */
} ;

/* the frames' lengths: Yoga Flame's two and the heavy Yoga Blast's, as long as X-Men vs. Street Fighter's */
static const struct { Uint8 no, cnt, ctr[9] ; } dhal_ctr[] = {
	{ 1, 9, { 4, 1, 12, 3, 4, 1, 2, 2, 2 } },	/* 31 (was 35) */
	{ 2, 9, { 4, 1, 14, 3, 4, 1, 1, 1, 2 } },	/* the medium and heavy: 31 (was 45) */
	{ 4, 7, { 2, 8, 4, 4, 1, 3, 3 } },	/* 25 (was 29) */
} ;

#define DHAL_SPECIALS	14	/* Char_Special's animations */
#define DHAL_BLAST_M	7	/* the medium Yoga Blast's frames */

static Uint8 dhal_buff[8][DHAL_BLAST_M * 20 + 4] __attribute__(( aligned( 4 ) )) ;
static Uint32 dhal_group[8][DHAL_SPECIALS + 1] ;

/* the medium Yoga Blast (MvC2 left it out): the same drawings as the others, in X-Men vs. Street Fighter's 17 frames,
   added after Char_Special's */
static void dhal_med_put( PLAYER_WORK *pl_w, int no )
{
	static const Uint8 ctr[DHAL_BLAST_M] = { 2, 2, 4, 4, 1, 2, 2 } ;
	Uint8 *top = ( Uint8 * )pl_w->char_adrs ;
	Uint32 *dir = ( Uint32 * )( top + pl_w->char_ofs ) ;
	Uint32 *group = dhal_group[no & 7], *tbl = ( Uint32 * )( top + dir[Char_Special] ) ;
	Uint8 *to = dhal_buff[no & 7] ;
	int i ;

	if( tbl == group ) return ;	/* already there */
	for( i = 0 ; i < DHAL_SPECIALS ; i ++ ) group[i] = tbl[i] ;
	group[DHAL_SPECIALS] = ( Uint32 )( to - top ) ;
	memcpy( to, top + tbl[4], DHAL_BLAST_M * 20 ) ;	/* the heavy's */
	for( i = 0 ; i < DHAL_BLAST_M ; i ++ ) to[i * 20 + 2] = ctr[i] ;
	to += DHAL_BLAST_M * 20 ;
	*( Uint32 * )to = ( Uint32 )( to - 20 - top ) ;	/* after its last frame, that one again */
	dir[Char_Special] = ( Uint32 )( ( Uint8 * )group - top ) ;
}

/*==============================================================*/
static void dhal_set( PLAYER_WORK *pl_w, int no )
{
	Uint8 *fr ;
	unsigned i ;
	int n ;

	dhal_med_put( pl_w, no ) ;	/* with ULTIMATE off too: nothing plays it then */
	if( !mod_ultimate( PL_DHALSIM ) ) return ;
	for( i = 0 ; i < sizeof( dhal_val ) / sizeof( dhal_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[dhal_val[i].no] )[dhal_val[i].at] = dhal_val[i].val ;
	for( i = 0 ; i < sizeof( dhal_ctr ) / sizeof( dhal_ctr[0] ) ; i ++ ){
		fr = armor_frame( pl_w, Char_Special, dhal_ctr[i].no ) ;
		for( n = 0 ; n < dhal_ctr[i].cnt ; n ++ ) fr[n * 20 + 2] = dhal_ctr[i].ctr[n] ;
	}
	box_retime( pl_w, armor_frame( pl_w, Char_Stand_P, 2 ), 0, 14 ) ;	/* standing HP */
	box_retime( pl_w, armor_frame( pl_w, Char_Crouch_P, 2 ), 0, 12 ) ;	/* crouching HP */
	box_retime( pl_w, armor_frame( pl_w, Char_Stand_K, 3 ), 5, 4 ) ;	/* long-range standing LK */
}

/****************************************************************/
/*			M. Bison											*/
/*			The older games' medium specials, throws and best	*/
/*			numbers, and from Street Fighter Alpha 3 the		*/
/*			Psycho Crusher as a special, and the boss's heavy	*/
/*			punches and Final Psycho Crusher					*/
/****************************************************************/
/* the added rows: a copy of one of this game's; 0 keeps its knockback */
static const struct { Uint8 no, from, dmg, pow, vec ; } bis_row[] = {
	{ pl26_at_shot_m, 0x38, 15, 0, 0 },
	{ pl26_at_knee_m, 0x34, 11, 0, 0 }, { pl26_at_knee_m + 1, 0x35, 11, 0, 0 },
	{ pl26_at_knee_air_m, 0x2b, 11, 0, 0 },
	{ pl26_at_crush, 0x41, 6, 0, 0 }, { pl26_at_crush_last, 0x41, 6, 0, 0 },
	{ pl26_at_final, 0x41, 10, 0, 0 }, { pl26_at_final_last, 0x41, 10, 0, 0 },
} ;

static const struct { Uint8 no, at, val ; } bis_val[] = {
	{ 0x00, R_DAMAGE, 6 },	/* standing LP; was 5 */
	{ 0x01, R_DAMAGE, 9 },	/* MP; was 8 */
	{ 0x02, 3, 0x36 },	/* HP: the psycho fire, as the jumping one has; was 0x30 */
	{ 0x03, R_DAMAGE, 6 },	/* LK; was 5 */
	{ 0x04, R_DAMAGE, 9 }, { 0x04, R_GUARD_TIME, 14 },	/* MK; was 8, 11 */
	{ 0x19, R_DAMAGE, 10 },	/* HK's second hit; was 4 */
	{ 0x06, R_DAMAGE, 6 },	/* crouching LP; was 5 */
	{ 0x07, R_DAMAGE, 9 },	/* MP; was 8 */
	{ 0x0a, R_DAMAGE, 9 },	/* MK; was 8 */
	{ 0x0b, R_DAMAGE, 15 },	/* HK; was 14 */
	{ 0x39, R_DAMAGE, 22 },	/* Head Press; was 12 */
	{ 0x3c, R_DAMAGE, 6 }, { 0x26, R_DAMAGE, 4 },	/* Psycho Field, its ring; was 5, 2 */
	{ 0x20, R_DAMAGE, 24 }, { 0x21, R_DAMAGE, 22 },	/* throws; was 16 */
	{ 0x3d, R_DAMAGE, 6 }, { 0x3f, R_DAMAGE, 4 },	/* Knee Press Nightmare; was 4, 3 */
} ;

/* the timings: the shortest start-up and recovery of the games before. 0 leaves it as it is */
static const struct {
	Uint8	group, no, startup, recovery ;
} bis_time[] = {
	{ 7, 0, 0, 8 }, { 7, 1, 0, 13 },	/* standing LP, MP */
	{ 8, 0, 3, 0 }, { 8, 1, 5, 0 }, { 8, 2, 7, 17 },	/* standing LK, MK, HK */
	{ 9, 0, 2, 0 }, { 9, 1, 4, 0 },	/* crouching LP, MP */
	{ 10, 1, 5, 6 }, { 10, 2, 7, 0 },	/* crouching MK, HK */
} ;

/* boxes that nothing used: the waves', and the big aura's */
#define BIS_BOX		120
#define BIS_FB_STAND	39
#define BIS_FB_JUMP		49
#define BIS_FB_FINAL	51
static const HIT_BOX bis_box[3] = { { -72, 44, -64, 44 }, { -88, 44, -88, 42 }, { -10, 110, -64, 90 } } ;

/* the added animations, each frame a copy of one of his: its group, animation and place, then its length, and its sprite
   and boxes where they change. An animation goes on from its frame `loop` */
#define KEEP	0xff
static const struct { Uint8 group, no, at, ctr ; Uint16 spr ; Uint8 box, last ; } bis_frame[] = {
#define F( g, n, at, ctr )	{ g, n, at, ctr, 0, KEEP, 0 }
#define E( g, n, at, ctr )	{ g, n, at, ctr, 0, KEEP, 1 }
#define C( i )	{ 21, 22, 1, 2, PL26_SPR_CRUSH + i, 53, 0 }
#define G( i )	{ 21, 22, 1, 2, PL26_SPR_FINAL + i, BIS_FB_FINAL, 0 }
	/* pl26_ch_crush_start: 14 frames */
	F( 21, 21, 0, 4 ), F( 21, 21, 1, 4 ), F( 21, 40, 1, 3 ), E( 21, 40, 2, 3 ),
	/* pl26_ch_crush_air */
	F( 21, 24, 0, 8 ), F( 21, 41, 1, 3 ), E( 21, 41, 2, 3 ),
	/* pl26_ch_crush_fly: the first with his shout */
	{ 21, 22, 0, 2, PL26_SPR_CRUSH, 53, 0 }, C( 1 ), C( 2 ), C( 3 ), C( 4 ), C( 5 ), C( 6 ), C( 7 ),
	{ 21, 22, 1, 2, PL26_SPR_CRUSH, 53, 1 },
	/* pl26_ch_crush_end: 25 frames */
	F( 21, 23, 0, 4 ), F( 21, 23, 1, 4 ), F( 21, 23, 2, 10 ), F( 21, 23, 3, 4 ), E( 21, 23, 4, 3 ),
	/* pl26_ch_final_fly */
	{ 21, 22, 0, 2, PL26_SPR_FINAL, BIS_FB_FINAL, 0 }, G( 1 ), G( 2 ), G( 3 ),
	{ 21, 22, 1, 2, PL26_SPR_FINAL, BIS_FB_FINAL, 1 },
	/* pl26_ch_final_start: his walk back */
	F( 0, 3, 0, 6 ), E( 0, 3, 1, 6 ),
	/* the standing HP: hits on the 7th frame (was the 11th), for 6 (was 4) */
	F( 7, 2, 0, 3 ), F( 7, 2, 2, 2 ), F( 7, 2, 3, 1 ),
	{ 7, 2, 4, 2, 0, BIS_FB_STAND, 0 }, { 7, 2, 5, 2, 0, BIS_FB_STAND, 0 }, { 7, 2, 5, 2, 0, BIS_FB_STAND, 0 },
	F( 7, 2, 6, 6 ), F( 7, 2, 7, 4 ), E( 7, 2, 8, 4 ),
#undef F
#undef E
#undef C
#undef G
} ;
#define BIS_FRAMES	( sizeof( bis_frame ) / sizeof( bis_frame[0] ) )
#define BIS_ANIMS	7
static const Uint8 bis_loop[BIS_ANIMS] = { 3, 2, 1, 4, 1, 0, 8 } ;

/* the waves' effect animations: a sprite and its frames */
static const struct { Sint16 spr ; Uint8 ctr, last ; } bis_wave[] = {
	{ -1, 2, 0 }, { PL26_SPR_WAVE_S, 2, 0 }, { PL26_SPR_WAVE_S + 1, 2, 0 }, { PL26_SPR_WAVE_S + 2, 2, 0 },
	{ PL26_SPR_WAVE_S + 3, 3, 0 }, { PL26_SPR_WAVE_S + 4, 3, 0 }, { PL26_SPR_WAVE_S + 5, 2, 0 },
	{ PL26_SPR_WAVE_S + 6, 2, 0 }, { PL26_SPR_WAVE_S + 7, 2, 0 }, { PL26_SPR_WAVE_S + 8, 2, 1 },
	{ -1, 5, 0 }, { PL26_SPR_WAVE_J, 4, 0 }, { PL26_SPR_WAVE_J + 1, 3, 0 }, { PL26_SPR_WAVE_J + 2, 3, 0 },
	{ PL26_SPR_WAVE_J + 3, 2, 0 }, { PL26_SPR_WAVE_J + 4, 2, 0 }, { PL26_SPR_WAVE_J + 5, 2, 0 },
	{ PL26_SPR_WAVE_J + 6, 2, 0 }, { PL26_SPR_WAVE_J + 7, 2, 1 },
} ;
#define BIS_WAVES	( sizeof( bis_wave ) / sizeof( bis_wave[0] ) )

#define BIS_EFFECTS	17	/* group 27's animations */

static Uint32 bis_buff[8][( BIS_FRAMES * 20 + BIS_ANIMS * 4 + BIS_WAVES * 8 + 2 * 4 ) / 4] ;
static Uint32 bis_group[8][pl26_ch_specials] ;
static Uint32 bis_effect[8][BIS_EFFECTS + 2] ;

/* put his added animations after this game's; the last is the new standing HP */
static void bis_put( PLAYER_WORK *pl_w, int no )
{
	Uint8 *top = ( Uint8 * )pl_w->char_adrs, *to = ( Uint8 * )bis_buff[no & 7], *first ;
	Uint32 *dir = ( Uint32 * )( top + pl_w->char_ofs ), *tbl ;
	Uint32 *group = bis_group[no & 7], *effect = bis_effect[no & 7] ;
	unsigned i, n ;

	tbl = ( Uint32 * )( top + dir[Char_Special] ) ;
	if( tbl == group ) return ;	/* already there */
	for( i = 0 ; i < pl26_ch_crush_start ; i ++ ) group[i] = tbl[i] ;
	first = to ;
	for( i = 0, n = 0 ; i < BIS_FRAMES ; i ++ ){
		tbl = ( Uint32 * )( top + dir[bis_frame[i].group] ) ;
		memcpy( to, top + tbl[bis_frame[i].no] + bis_frame[i].at * 20, 20 ) ;
		to[2] = bis_frame[i].ctr ;
		to[3] = ( to[3] & ~END_OF_DATA ) | ( bis_frame[i].last ? END_OF_DATA : 0 ) ;
		if( bis_frame[i].spr ) *( Uint32 * )&to[4] = bis_frame[i].spr ;
		if( bis_frame[i].box != KEEP ) *( Uint16 * )&to[18] = bis_frame[i].box ;
		to += 20 ;
		if( !bis_frame[i].last ) continue ;
		*( Uint32 * )to = ( Uint32 )( first + bis_loop[n] * 20 - top ) ;
		to += 4 ;
		if( n < BIS_ANIMS - 1 ) group[pl26_ch_crush_start + n] = ( Uint32 )( first - top ) ;
		else if( mod_ultimate( PL_BISON ) ){
			tbl = ( Uint32 * )( top + dir[7] ) ;
			tbl[2] = ( Uint32 )( first - top ) ;
		}
		n ++ ;
		first = to ;
	}
	dir[Char_Special] = ( Uint32 )( ( Uint8 * )group - top ) ;
	tbl = ( Uint32 * )( top + dir[27] ) ;
	for( i = 0 ; i < BIS_EFFECTS ; i ++ ) effect[i] = tbl[i] ;
	for( i = 0, n = 0 ; i < BIS_WAVES ; i ++ ){
		to[0] = to[1] = 0 ;
		to[2] = bis_wave[i].ctr ;
		to[3] = bis_wave[i].last ? END_OF_DATA : 0 ;
		*( Sint32 * )&to[4] = bis_wave[i].spr ;
		to += 8 ;
		if( !bis_wave[i].last ) continue ;
		*( Uint32 * )to = ( Uint32 )( to - 8 - top ) ;
		to += 4 ;
		effect[BIS_EFFECTS + n ++] = ( Uint32 )( first - top ) ;
		first = to ;
	}
	dir[27] = ( Uint32 )( ( Uint8 * )effect - top ) ;
}

/*==============================================================*/
extern void *sfa3_sprite( int no, void *spr_adrs ) ;	/* the port's (sfa3_spr.c) */

static void bis_set( PLAYER_WORK *pl_w, int no )
{
	Uint8 *top = ( Uint8 * )pl_w->char_adrs, *frame ;
	Uint32 *dir = ( Uint32 * )( top + pl_w->char_ofs ), *tbl ;
	FRAME_BOX *fb = pl_w->frame_box_tbl ;
	unsigned i ;

	for( i = 0 ; i < 3 ; i ++ ) pl_w->hit_box_tbl[BIS_BOX + i] = bis_box[i] ;
	fb[BIS_FB_STAND] = fb[12] ;
	fb[BIS_FB_STAND].atck_box2 = BIS_BOX ;
	fb[BIS_FB_JUMP] = fb[36] ;
	fb[BIS_FB_JUMP].atck_box2 = BIS_BOX + 1 ;
	fb[BIS_FB_FINAL] = fb[0] ;
	fb[BIS_FB_FINAL].atck_box = BIS_BOX + 2 ;
	fb[BIS_FB_FINAL].body_box0 = fb[53].body_box0 ;	/* he can be struck, in armour */
	bis_put( pl_w, no ) ;	/* with ULTIMATE off too: nothing plays them then */
	if( !mod_ultimate( PL_BISON ) ) return ;
	sfa3_sprite( PL26_SPR_WAVE_S, pl_w->spr_adrs ) ;	/* its drawings are read now, not in the fight */
	for( i = 0 ; i < sizeof( bis_row ) / sizeof( bis_row[0] ) ; i ++ ){
		Uint8 *row = ( Uint8 * )&pl_w->hit_data_tbl[bis_row[i].no] ;

		memcpy( row, &pl_w->hit_data_tbl[bis_row[i].from], 28 ) ;
		row[R_DAMAGE] = bis_row[i].dmg ;
		if( bis_row[i].pow ){
			row[R_POWER] = bis_row[i].pow ;
			row[R_VECTOR] = bis_row[i].vec ;
		}
	}
	for( i = 0 ; i < sizeof( bis_val ) / sizeof( bis_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[bis_val[i].no] )[bis_val[i].at] = bis_val[i].val ;
	for( i = 0 ; i < sizeof( bis_time ) / sizeof( bis_time[0] ) ; i ++ ){
		tbl = ( Uint32 * )( top + dir[bis_time[i].group] ) ;
		box_retime( pl_w, top + tbl[bis_time[i].no], bis_time[i].startup, bis_time[i].recovery ) ;
	}
	tbl = ( Uint32 * )( top + dir[11] ) ;	/* the jumping HP's wave hits, both jumps' */
	for( i = 2 ; i < 6 ; i += 3 ){
		frame = top + tbl[i] + 2 * 20 ;
		if( *( Uint16 * )&frame[18] == 36 ) *( Uint16 * )&frame[18] = BIS_FB_JUMP ;
	}
}


/****************************************************************/
/*			A player's data was loaded							*/
/****************************************************************/
/*==============================================================*/
/*			Dan. The medium Dankuukyaku and Kouryuuken of		*/
/*			Marvel Super Heroes vs. Street Fighter, whose		*/
/*			animations this game overwrote with the heavy's	*/
/*			drawings and lengths, and that game's better		*/
/*			numbers												*/
/*==============================================================*/
static const struct { Uint8 no, at, val ; } dan_val[] = {
	{ 0x20, R_DAMAGE, 22 }, { 0x21, R_DAMAGE, 22 }, { 0x22, R_DAMAGE, 22 },	/* throws: 16 */
	{ 0x30, R_DAMAGE, 14 }, { 0x31, R_DAMAGE, 14 }, { 0x32, R_DAMAGE, 14 },	/* Gadouken: 12 */
	{ 0x37, R_DAMAGE, 20 }, { 0x57, R_DAMAGE, 20 },	/* heavy Kouryuuken and the counter: 18 */
	{ 0x3a, R_DAMAGE, 14 }, { 0x3b, R_DAMAGE, 6 },	/* Dankuukyaku: 10, 5 */
	{ 0x3c, R_DAMAGE, 14 }, { 0x3d, R_DAMAGE, 6 }, { 0x3e, R_DAMAGE, 6 },	/* 10, 5, 1 */
	{ 0x58, R_DAMAGE, 14 }, { 0x59, R_DAMAGE, 6 }, { 0x5a, R_DAMAGE, 6 },	/* the counter's: 10, 5, 1 */
	{ 0x3f, R_DAMAGE, 7 },	/* Shinkuu Gadouken: 6 */
	{ 0x40, R_DAMAGE, 16 }, { 0x40, R_STOP, 10 }, { 0x41, R_STOP, 10 },	/* Kouryuu Rekka: 10; 18, 18 */
	{ 0x42, R_DAMAGE, 5 }, { 0x43, R_DAMAGE, 5 }, { 0x44, R_DAMAGE, 5 }, { 0x45, R_DAMAGE, 5 }, { 0x46, R_DAMAGE, 5 },	/* Hisshou Buraiken: 4 */
	{ 0x47, R_DAMAGE, 5 }, { 0x48, R_DAMAGE, 5 }, { 0x49, R_DAMAGE, 5 }, { 0x4a, R_DAMAGE, 5 },
	{ 0x52, R_DAMAGE, 3 },	/* Premium Sign's pose: 2 */
	/* Hisshou Buraiken in the air: its rush knocked the opponent away with the first hit; it reacts and hurts like the ground rush's */
	{ 0x4d, R_DAMAGE, 5 }, { 0x4e, R_DAMAGE, 14 }, { 0x4d, 1, 0x85 }, { 0x4d, 2, 0x20 }, { 0x4d, 6, 0x0a }, { 0x4d, 8, 0x18 }, { 0x4d, 9, 0x04 }, { 0x4d, 10, 0x70 },
} ;

/* the animations this game made one of are given their own copies: their places in a copy of the table of his
   specials. cnt frames from "from", the last of them its frame "last" */
#define	DAN_SPECIALS	46
static const struct { Uint8 to, from, last, cnt, ctr[9] ; } dan_med_anim[5] = {
	{ 4, 4, 6, 7, { 2, 1, 4, 14, 6, 2, 6 } },	/* medium Kouryuuken (the heavy's 5 is the same data) */
	{ 38, 38, 6, 7, { 2, 1, 4, 14, 6, 2, 6 } },	/* and in its other colour */
	{ 7, 8, 12, 9, { 4, 3, 3, 8, 3, 3, 8, 4, 48 } },	/* medium Dankuukyaku: two of the heavy's three kicks */
	{ 9, 45, 11, 9, { 2, 2, 8, 2, 2, 8, 2, 4, 16 } },	/* and in the air, in a place nothing plays */
	{ 41, 41, 0, 1, { 12 } },	/* its landing: 16 */
} ;
static Uint32 dan_group[8][DAN_SPECIALS] ;	/* a copy for each player work, as the places count from its data */
static Uint8 dan_buff[8][( 7 + 7 + 9 + 9 + 1 ) * 20 + 5 * 4] ;

static void dan_med_put( PLAYER_WORK *pl_w, int no )
{
	Uint8 *top = ( Uint8 * )pl_w->char_adrs ;
	Uint32 *dir = ( Uint32 * )( top + pl_w->char_ofs ) ;
	Uint32 *group = dan_group[no & 7], *tbl = ( Uint32 * )( top + dir[Char_Special] ) ;
	Uint8 *to = dan_buff[no & 7] ;
	int i, n ;

	if( tbl == group ) return ;	/* already there */
	for( i = 0 ; i < DAN_SPECIALS ; i ++ ) group[i] = tbl[i] ;
	for( i = 0 ; i < 5 ; i ++ ){
		int cnt = dan_med_anim[i].cnt ;

		group[dan_med_anim[i].to] = ( Uint32 )( to - top ) ;
		for( n = 0 ; n < cnt ; n ++, to += 20 ){
			memcpy( to, top + tbl[dan_med_anim[i].from] + ( n == cnt - 1 ? dan_med_anim[i].last : n ) * 20, 20 ) ;
			to[2] = dan_med_anim[i].ctr[n] ;
		}
		if( dan_med_anim[i].to == 7 ){ to[-6 * 20 + 11] = 0x3a ; to[-3 * 20 + 11] = 0x3b ; }	/* its two kicks' rows */
		*( Uint32 * )to = ( Uint32 )( to - 20 - top ) ;	/* after its last frame, that one again */
		to += 4 ;
	}
	dir[Char_Special] = ( Uint32 )( ( Uint8 * )group - top ) ;
}

static void dan_set( PLAYER_WORK *pl_w, int no )
{
	Uint8 *top = ( Uint8 * )pl_w->char_adrs ;
	Uint32 *dir = ( Uint32 * )( top + pl_w->char_ofs ), *tbl ;
	unsigned i ;

	if( !mod_ultimate( PL_DAN ) ) return ;
	dan_med_put( pl_w, no ) ;
	for( i = 0 ; i < sizeof( dan_val ) / sizeof( dan_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[dan_val[i].no] )[dan_val[i].at] = dan_val[i].val ;
	tbl = ( Uint32 * )( top + dir[Char_Special] ) ;
	box_retime( pl_w, top + tbl[3], 4, 0 ) ;	/* light Kouryuuken: 5 */
	box_retime( pl_w, top + tbl[37], 4, 0 ) ;
}

/****************************************************************/
/*			Omega Red. The most damage and the least			*/
/*			knockback of Marvel Super Heroes vs. Street			*/
/*			Fighter and MvC2									*/
/****************************************************************/
static const struct { Uint8 no, at, val ; } omega_val[] = {
	{ 0x00, R_DAMAGE, 5 }, { 0x03, R_DAMAGE, 5 }, { 0x04, R_DAMAGE, 8 },	/* standing LP, LK, MK: 4, 4, 7 */
	{ 0x07, R_DAMAGE, 10 }, { 0x08, R_DAMAGE, 6 }, { 0x0a, R_DAMAGE, 8 },	/* crouching MP, HP, MK: 7, 5, 7 */
	{ 0x0c, R_DAMAGE, 4 },	/* jumping LP: 3, 5 */
	{ 0x0e, 14, 0 },	/* jumping HP's meter: its strength's own */
	{ 0x20, R_DAMAGE, 16 }, { 0x21, R_DAMAGE, 16 }, { 0x22, R_DAMAGE, 16 },	/* coil slams: 12 */
	{ 0x23, R_DAMAGE, 16 }, { 0x24, R_DAMAGE, 16 }, { 0x25, R_DAMAGE, 16 }, { 0x2a, R_DAMAGE, 16 },
	{ 0x3a, R_DAMAGE, 18 }, { 0x3b, R_DAMAGE, 20 },	/* Omega Strike diagonal and up: 16 */
	{ 0x32, R_DAMAGE, 6 },	/* Omega Destroyer's coil hits: 5 */
} ;

static void omega_set( PLAYER_WORK *pl_w )
{
	int i ;

	if( !mod_ultimate( PL_OMEGA_RED ) ) return ;
	for( i = 0 ; i < sizeof( omega_val ) / sizeof( omega_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[omega_val[i].no] )[omega_val[i].at] = omega_val[i].val ;
}

/*==============================================================*/
/*			Sakura. The mediums of her specials, which this		*/
/*			game has no animations of (the drawings are the		*/
/*			heavy's, the lengths Marvel Super Heroes vs. Street	*/
/*			Fighter's), that game's higher damage, and Sakura	*/
/*			Otoshi of Street Fighter Alpha 3					*/
/*==============================================================*/
/* a row made from another, then its damage */
static const struct { Uint8 no, from, dmg ; } sak_row[] = {
	{ 0x3f, 0x3e, 4 }, { 0x34, 0x30, 5 }, { 0x35, 0x31, 4 }, { 0x36, 0x32, 4 }, { 0x37, 0x33, 10 },	/* medium Shououken */
	{ 0x45, 0x44, 16 }, { 0x4f, 0x4e, 16 },	/* medium Hadouken, ground and air */
	{ 0x25, 0x3a, 10 },	/* Sakura Otoshi: the reaction of the heavy Shououken's third hit, its own damage */
} ;
static const struct { Uint8 no, at, val ; } sak_val[] = {
	{ 0x02, R_DAMAGE, 14 }, { 0x21, R_DAMAGE, 10 },	/* standing HP: 13; the punch throw: 8 */
	{ 0x3e, R_DAMAGE, 4 }, { 0x40, R_DAMAGE, 4 },	/* Shououken: 1 */
	{ 0x30, R_DAMAGE, 5 }, { 0x31, R_DAMAGE, 4 }, { 0x32, R_DAMAGE, 5 }, { 0x33, R_DAMAGE, 10 },	/* 3, 3, 3, 7 */
	{ 0x38, R_DAMAGE, 5 }, { 0x3a, R_DAMAGE, 5 }, { 0x3b, R_DAMAGE, 12 }, { 0x41, R_DAMAGE, 13 },	/* 4, 4, 7, 10 */
	{ 0x44, R_DAMAGE, 16 }, { 0x46, R_DAMAGE, 16 }, { 0x4e, R_DAMAGE, 16 }, { 0x50, R_DAMAGE, 16 },	/* Hadouken: 14 */
	{ 0x4d, R_DAMAGE, 15 },	/* heavy Shunpukyaku: 10 */
	{ 0x5e, R_DAMAGE, 5 }, { 0x60, R_DAMAGE, 12 },	/* air Shououken: 3, 10 */
	{ 0x49, R_DAMAGE, 5 }, { 0x54, R_DAMAGE, 4 }, { 0x55, R_DAMAGE, 7 }, { 0x56, R_DAMAGE, 7 },	/* the hypers' */
	{ 0x57, R_DAMAGE, 5 }, { 0x58, R_DAMAGE, 5 }, { 0x61, R_DAMAGE, 4 }, { 0x63, R_DAMAGE, 4 },
} ;
/* copies of her specials with other lengths: frames of "from", the first lengths changed. row: for each frame whose
   row is over zero, add this to it */
static const struct { Uint8 to, from, n, ctr[10] ; Sint8 row ; } sak_anim[] = {
	{ SAK_CH_SHOUOU, 1, 1, { 5 }, 0 },
	{ SAK_CH_RISE, 6, 0, { 0 }, 4 },	/* the light's rise, with the medium's rows */
	{ SAK_CH_SHUNPU, 13, 10, { 1, 1, 1, 3, 4, 4, 4, 5, 4, 4 }, -1 },
	{ SAK_CH_JSHUNPU, 26, 2, { 4, 4 }, 1 },
	{ SAK_CH_JHADOU, 22, 1, { 6 }, 0 },
	{ SAK_CH_JSHOUOU, 30, 1, { 14 }, 0 },
	{ SAK_CH_JRISE, 33, 0, { 0 }, 0 },	/* the heavy's rise, less two of its strikes (sak_put) */
	{ SAK_CH_LAND, 10, 1, { 4 }, 0 },
	{ SAK_CH_JLAND, 10, 1, { 7 }, 0 },
} ;
/* Sakura Otoshi's frames: sprite (PL22_SPR_OTOSHI on), length, box: 0 on the ground, 1 in the air, 2 striking */
static const struct { Uint8 to, spr, ctr, box, last ; } sak_oto[] = {
	{ SAK_CH_OTO_START, 0, 2, 0, 0 }, { SAK_CH_OTO_START, 1, 3, 0, 0 }, { SAK_CH_OTO_START, 2, 3, 0, 1 },
	{ SAK_CH_OTO_LEAP, 3, 60, 1, 1 },
	{ SAK_CH_OTO_HAMMER, 2, 2, 1, 0 }, { SAK_CH_OTO_HAMMER, 4, 2, 2, 0 }, { SAK_CH_OTO_HAMMER, 5, 2, 2, 0 }, { SAK_CH_OTO_HAMMER, 6, 4, 2, 0 },
	{ SAK_CH_OTO_HAMMER, 5, 4, 2, 0 }, { SAK_CH_OTO_HAMMER, 7, 3, 1, 0 }, { SAK_CH_OTO_HAMMER, 8, 60, 1, 1 },
	{ SAK_CH_OTO_FALL, 9, 4, 1, 0 }, { SAK_CH_OTO_FALL, 10, 60, 1, 1 },
	{ SAK_CH_OTO_LAND, 11, 6, 0, 0 }, { SAK_CH_OTO_LAND, 0, 5, 0, 1 },
	{ SAK_CH_OTO_MISS, 12, 6, 0, 0 }, { SAK_CH_OTO_MISS, 13, 6, 0, 0 }, { SAK_CH_OTO_MISS, 14, 3, 0, 0 },
	{ SAK_CH_OTO_MISS, 15, 5, 0, 0 }, { SAK_CH_OTO_MISS, 16, 4, 0, 0 }, { SAK_CH_OTO_MISS, 17, 5, 0, 1 },
} ;
#define	SAK_FRAMES	( 9 * 10 + 21 + 7 )	/* at most, with each animation's loop */
static const Uint8 jrise[] = { 0, 0x5e, 0x5e, 0x5f, 0x60, 0 } ;	/* the medium air Shououken's strikes as she rises */
static Uint32 sak_group[8][SAK_CH_CNT] ;	/* a copy for each player work, as the places count from its data */
static Uint8 sak_buff[8][SAK_FRAMES * 20 + 16 * 4] ;

static void sak_put( PLAYER_WORK *pl_w, int no )
{
	Uint8 *top = ( Uint8 * )pl_w->char_adrs ;
	Uint32 *dir = ( Uint32 * )( top + pl_w->char_ofs ) ;
	Uint32 *group = sak_group[no & 7], *tbl = ( Uint32 * )( top + dir[Char_Special] ) ;
	Uint8 *to = sak_buff[no & 7], *fr, *stand, *air, *hit ;
	unsigned i ;
	int n ;

	if( tbl == group ) return ;	/* already there */
	for( i = 0 ; i < SAK_SPECIALS ; i ++ ) group[i] = tbl[i] ;
	for( i = 0 ; i < sizeof( sak_anim ) / sizeof( sak_anim[0] ) ; i ++ ){
		fr = top + tbl[sak_anim[i].from] ;
		group[sak_anim[i].to] = ( Uint32 )( to - top ) ;
		for( n = 0 ; ; n ++, fr += 20 ){
			memcpy( to, fr, 20 ) ;
			if( n < sak_anim[i].n ) to[2] = sak_anim[i].ctr[n] ;
			if( to[11] ) to[11] = ( Uint8 )( to[11] + sak_anim[i].row ) ;
			if( sak_anim[i].to == SAK_CH_JRISE && n < 6 ) to[11] = jrise[n] ;	/* five hits with the first: between three and seven */
			to += 20 ;
			if( fr[3] & END_OF_DATA ) break ;
		}
		*( Uint32 * )to = ( Uint32 )( to - 20 - top ) ;	/* after its last frame, that one again */
		to += 4 ;
	}
	stand = top + tbl[14] ;		/* the Shunpukyaku's landing */
	air = top + tbl[29] ;		/* the air Shououken's start and its first strike */
	hit = air + 2 * 20 ;
	for( i = 0 ; i < sizeof( sak_oto ) / sizeof( sak_oto[0] ) ; i ++ ){
		int box = sak_oto[i].box ;

		if( !i || sak_oto[i - 1].last ) group[sak_oto[i].to] = ( Uint32 )( to - top ) ;
		memcpy( to, box == 2 ? hit : box ? air : stand, 20 ) ;
		to[2] = sak_oto[i].ctr ;
		to[3] = ( to[3] & ~END_OF_DATA ) | ( sak_oto[i].last ? END_OF_DATA : 0 ) ;
		to[11] = 0 ;
		to[12] = 0 ;	/* the frames' own shouts and sounds: sp_otoshi has its own */
		*( Sint32 * )&to[4] = PL22_SPR_OTOSHI + sak_oto[i].spr ;
		to += 20 ;
		if( !sak_oto[i].last ) continue ;
		*( Uint32 * )to = ( Uint32 )( to - 20 - top ) ;
		to += 4 ;
	}
	dir[Char_Special] = ( Uint32 )( ( Uint8 * )group - top ) ;
}

static void sak_set( PLAYER_WORK *pl_w, int no )
{
	unsigned i ;

	sak_put( pl_w, no ) ;	/* with ULTIMATE off too: nothing plays them then */
	if( !mod_ultimate( PL_SAKURA ) ) return ;
	sfa3_sprite( PL22_SPR_OTOSHI, pl_w->spr_adrs ) ;	/* its drawings are read now, not in the fight */
	for( i = 0 ; i < sizeof( sak_row ) / sizeof( sak_row[0] ) ; i ++ ){
		Uint8 *row = ( Uint8 * )&pl_w->hit_data_tbl[sak_row[i].no] ;

		memcpy( row, &pl_w->hit_data_tbl[sak_row[i].from], 28 ) ;
		row[R_DAMAGE] = sak_row[i].dmg ;
	}
	( ( Uint8 * )&pl_w->hit_data_tbl[pl22_at_otoshi] )[R_STOP] = 13 ;	/* the freeze that game gives each strike */
	{	/* reaction 2: no flipping out in the air, so the next strike can be a combo; left alone, they fall and are down */
		Uint8 *row = ( Uint8 * )&pl_w->hit_data_tbl[pl22_at_otoshi] ;

		row[R_TYPE] = ( Uint8 )( ( row[R_TYPE] & ~0x1f ) | 2 ) ;
	}
	for( i = 0 ; i < sizeof( sak_val ) / sizeof( sak_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[sak_val[i].no] )[sak_val[i].at] = sak_val[i].val ;
}

/*==============================================================*/
/*			Shuma-Gorath. The higher damage of Marvel Super		*/
/*			Heroes vs. Street Fighter; his moves are in			*/
/*			s_pl2d.c											*/
/*==============================================================*/
static const struct { Uint8 no, at, val ; } shu_val[] = {
	{ 0x01, R_DAMAGE, 8 },	/* standing MP: 7 */
	{ 0x05, R_DAMAGE, 6 },	/* standing HK, each hit: 4 */
	{ 0x07, R_DAMAGE, 6 }, { 0x07, R_GUARD_TIME, 14 },	/* crouching MP, first hit: 3; block stun 11 */
	{ 0x0a, R_DAMAGE, 9 },	/* crouching MK: 7 */
	{ 0x12, R_DAMAGE, 10 },	/* the dive: 7 */
	{ 0x31, R_DAMAGE, 7 },	/* Mystic Stare's stuck eye: 5 */
	{ 0x35, R_DAMAGE, 7 }, { 0x36, R_DAMAGE, 7 }, { 0x37, R_DAMAGE, 7 },	/* Mystic Smash's last picture: 4 */
	{ 0x23, R_DAMAGE, 14 },	/* Devitalization's slam: 12 */
	{ 0x38, R_DAMAGE, 11 },	/* and its last hit: 8 */
} ;

static void shu_set( PLAYER_WORK *pl_w )
{
	unsigned i ;

	if( !mod_ultimate( PL_SHUMA_GORATH ) ) return ;
	for( i = 0 ; i < sizeof( shu_val ) / sizeof( shu_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[shu_val[i].no] )[shu_val[i].at] = shu_val[i].val ;
}

void mod_moves_set( PLAYER_WORK *pl_w, int no )
{
	if( pl_w->load_type == PL_SAKURA ) sak_set( pl_w, no ) ;
	if( pl_w->load_type == PL_AKUMA ) aku_set( pl_w, no ) ;
	if( pl_w->load_type == PL_CHUN_LI ) chun_set( pl_w, no ) ;
	if( pl_w->load_type == PL_WOLVERINE ) wolv_set( pl_w, no ) ;
	if( pl_w->load_type == PL_BONE_WOLVERINE ) bone_set( pl_w ) ;
	if( pl_w->load_type == PL_GAMBIT ) gamb_set( pl_w, no ) ;
	if( pl_w->load_type == PL_RYU ) ryu_set( pl_w, no ) ;
	if( pl_w->load_type == PL_ZANGIEF ) zan_set( pl_w ) ;
	if( pl_w->load_type == PL_MORRIGAN ) mori_set( pl_w, no ) ;
	if( pl_w->load_type == PL_CAPTAIN_COMMANDO ) comm_set( pl_w ) ;
	if( pl_w->load_type == PL_ROLL ) roll_set( pl_w ) ;
	if( pl_w->load_type == PL_MEGAMAN ) rock_set( pl_w ) ;
	if( pl_w->load_type == PL_STRIDER ) stri_set( pl_w ) ;
	if( pl_w->load_type == PL_JIN ) jin_set( pl_w ) ;
	if( pl_w->load_type == PL_SPIDERMAN ) spi_set( pl_w, no ) ;
	if( pl_w->load_type == PL_VENOM ) veno_set( pl_w, no ) ;
	if( pl_w->load_type == PL_WAR_MACHINE ) warm_set( pl_w ) ;
	if( pl_w->load_type == PL_IRON_MAN ) iron_set( pl_w ) ;
	if( pl_w->load_type == PL_HULK ) hulk_set( pl_w, no ) ;
	if( pl_w->load_type == PL_CAPTAIN_AMERICA ) cap_set( pl_w, no ) ;
	if( pl_w->load_type == PL_KEN ) ken_set( pl_w, no ) ;
	if( pl_w->load_type == PL_CYCLOPS ) cyc_set( pl_w ) ;
	if( pl_w->load_type == PL_DHALSIM ) dhal_set( pl_w, no ) ;
	if( pl_w->load_type == PL_BISON ) bis_set( pl_w, no ) ;
	if( pl_w->load_type == PL_DAN ) dan_set( pl_w, no ) ;
	if( pl_w->load_type == PL_OMEGA_RED ) omega_set( pl_w ) ;
	if( pl_w->load_type == PL_SHUMA_GORATH ) shu_set( pl_w ) ;
}
