/* Mediums mod: moves that the game has, but with something of theirs left out. A character's animations and attack rows
   come from the player's own disc or ROM, so what's missing is put in after they are loaded (mod_moves_set).

   Chun-Li's Shichisei Ranka, her air hyper in Marvel vs. Capcom: this game still has its routines (s_pl1b.c), its
   effects (shl1b_00.c), its boxes and every picture, but its animations are a stand-in, the attack row of its dash is
   empty and nothing looks for its command. The timings and the row are as that game has them.

   The medium versions of her specials: that game has three strengths of each, and this one keeps two. Their timings and
   attack rows are that game's; her pictures are the light's and heavy's. s_pl1b.c plays them (chun_med).

   The damage and knockback of all her attacks but the launcher, and her commands (s_pl1b.c). */
#include "pl2b_def.h"
#include "player.h"
#include "pl_data.h"
#include "pl2c_def.h"
#include "pl1b_def.h"
#include "pl21_def.h"
#include "pl02_def.h"
#include "pl1e_def.h"
#include "pl1c_def.h"
#include "pl03_def.h"
#include "pl04_def.h"
#include "pl2e_def.h"
#include "pl33_def.h"
#include "pl0e_def.h"
#include "pl0b_def.h"
#include "pl06_def.h"
#include "pl0c_def.h"
#include "pl0d_def.h"
#include "pl37_def.h"
#include "pl27_def.h"
#include "pl34_def.h"
#include "pl22_def.h"
#include "pl35_def.h"
#include "pl26_def.h"
#include "hit_equ.h"
#include "char_tbl.h"
#include "vs_sys.h"
#include "work.h"
#include "pl_char.h"
#include "pl_sub.h"
#include "pl_act.h"
#include "mod_sfa3.h"
#include "pl25_def.h"
#include "pl29_def.h"
#include "pl32_def.h"
#include "pl36_def.h"
#include "pl24_def.h"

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

extern int mod_ultimate( int type ) ;
extern int mod_switch( int side, int which ) ;	/* the port's (nl_am.c): F1's ULTIMATE */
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
	{ pl1e_at_dive, 0x15, 7 },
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

/* the Demon Flip (Hyakki Shuu) of Street Fighter Alpha 3 and its follow-ups. This game kept every drawing: these are that
   game's poses, in lengths for this one. Type 1 holds him: on the ground before the leap, or marks the end of a throw.
   to is the frame the last one goes on to */
#define UP		0x80	/* an attack, */
#define DOWN	0x40	/* and its recovery */
static const struct { Uint8 ctr, type ; Uint16 spr ; Uint8 atck, box, grip, end, to, se ; } aku_flip[] = {
	/* the flip from the ground: 2 frames, then in the air */
	{ 1, 1, 103, UP, 3 }, { 1, 1, 91, UP, 3 }, { 2, 0, 0x8000, UP, 3 }, { 2, 0, 102, UP, 3 },
	{ 2, 0, 125, UP, 3 }, { 2, 0, 126, UP, 3 }, { 2, 0, 127, UP, 3 }, { 2, 0, 124, UP, 3, 0, 1, 4 },
	/* in the air */
	{ 2, 0, 102, UP, 3 }, { 2, 0, 125, UP, 3 }, { 2, 0, 126, UP, 3 }, { 2, 0, 127, UP, 3 }, { 2, 0, 124, UP, 3, 0, 1, 1 },
	/* Gou Zan, the slide: 8, 11 or 13 frames by the flip's strength */
#define SLIDE( n )	{ 2, 0, 187, UP, 6 }, { n, 0, 188, UP, 28 }, { 4, 0, 187, DOWN, 6 }, { 4, 0, 185, DOWN, 6 }, { 8, 0, 79, DOWN, 2, 0, 1, 4 }
	SLIDE( 8 ), SLIDE( 11 ), SLIDE( 13 ),
#undef SLIDE
	/* Gou Shou, the palm */
	{ 6, 0, 195, UP, 7, 0, 0, 0, 4 }, { 10, 0, 257, UP, AKU_FB_PALM }, { 2, 0, 193, DOWN, 7, 0, 1, 2 },
	{ 1, 0, 103, DOWN, 2 }, { 3, 0, 104, DOWN, 2 }, { 8, 0, 79, DOWN, 2, 0, 1, 2 },
	/* Gou Sen, the kick: his dive kick, boxes too, but quicker to start, and with the drawing it had before this game */
	{ 3, 1, 208, UP, 7, 0, 0, 0, 3 }, { 3, 1, 209, UP, 7 }, { 6, 0, PL1E_SPR_DIVE, UP, 46, 0, 1, 2 },
	{ 12, 0, 79, DOWN, 2, 0, 1, 0 },
	/* Gou Sai: a handstand on the opponent's head, over, and down with it */
	{ 12, 0, 123, UP, 0, 0x20, 0, 0, 4 }, { 5, 0, 99, UP, 0, 0x21 }, { 5, 0, 100, UP, 0, 0x22 }, { 4, 0, 91, UP, 0, 0x23 },
	{ 4, 0, 92, UP, 0, 0x23, 1, 4 },
	{ 3, 0, 177, UP, 0, 0x24 }, { 4, 0, 177, UP, 0, 0x25 }, { 12, 1, 177, UP, 0 }, { 3, 0, 103, UP, 0, 0, 1, 3 },
	/* Gou Tsui: the air throw's spin, up and faster, then down head first */
	{ 5, 0, 189, UP, 0, 0x12, 0, 0, 3 }, { 5, 0, 212, UP, 0, 0x02 }, { 6, 0, 217, UP, 0, 0x0d }, { 5, 0, 218, UP, 0, 0x0e }, { 4, 0, 219, UP, 0, 0x0f },
	{ 3, 0, 220, UP, 0, 0x10 }, { 2, 0, 217, UP, 0, 0x0d }, { 2, 0, 218, UP, 0, 0x0e }, { 2, 0, 219, UP, 0, 0x0f }, { 2, 0, 220, UP, 0, 0x10, 1, 6 },
	{ 4, 0, 121, UP, 0, 0x11, 1, 0 },
	{ 5, 0, 121, UP, 0, 0x11 }, { 5, 1, 122, UP, 0, 0, 1, 1 },
	{ 6, 0, 100, UP, 0 }, { 6, 0, 101, UP, 0 }, { 4, 0, 96, UP, 0, 0, 1, 2 },
} ;
#undef UP
#undef DOWN
#define AKU_FLIP_FRAMES	( sizeof( aku_flip ) / sizeof( aku_flip[0] ) )
#define AKU_FLIP_CNT	( AKU_FLIP_HOP_K - AKU_FLIP + 1 )

/* its attack boxes and how far it grabs (the kick throw farther, as in Alpha 3) */
static const HIT_BOX aku_box[3] = {
	{ -46, 27, -46, 18 },	/* the palm */
	{ -10, 20, -22, 34 },	/* the punch throw */
	{ -18, 32, -26, 40 },	/* the kick throw */
} ;
/* its rows, one for each strength: the sweep's, the jumping HP's and the dive kick's, with Alpha 3's damage */
static const struct { Uint8 no, from, dmg, kind ; } aku_flip_row[] = {
	{ pl1e_at_flip_slide, 0x0b, 16, 0x14 }, { pl1e_at_flip_slide + 1, 0x0b, 17, 0x14 }, { pl1e_at_flip_slide + 2, 0x0b, 18, 0x14 },	/* low */
	{ pl1e_at_flip_palm, 0x0e, 16, 0x12 }, { pl1e_at_flip_palm + 1, 0x0e, 17, 0x12 }, { pl1e_at_flip_palm + 2, 0x0e, 18, 0x12 },	/* high */
	{ pl1e_at_flip_kick, 0x15, 7, 0x12 }, { pl1e_at_flip_kick + 1, 0x15, 7, 0x12 }, { pl1e_at_flip_kick + 2, 0x15, 7, 0x12 },	/* a hit, and several */
	{ pl1e_at_flip_throw_p, 0x23, 20, 0 }, { pl1e_at_flip_throw_k, 0x23, 19, 0 },
} ;
/* the Demon Flip's punch throw as Street Fighter Alpha 3 holds the opponent: the handstand on the head, behind the neck, head
   to head, upside down in front of him, and on the ground. The places are that game's, moved for each size by what this
   game's own throws move those poses by, and by the head's height in the first */
#define AKU_GRIPS	6
static const Uint8 aku_grip_no[AKU_GRIPS] = { 0, 13, 15, 17, 17, 12 } ;
static const Sint16 aku_grip[0x3b][AKU_GRIPS][2] = {
	{ { 0, -68 }, { 19, -51 }, { 75, -8 }, { -9, 38 }, { -24, -4 }, { -24, -1 } },	/* 00 */
	{ { 14, -94 }, { 10, -51 }, { 75, -8 }, { -9, 20 }, { -24, -17 }, { -24, -10 } },
	{ { 9, -87 }, { 19, -43 }, { 75, -8 }, { -9, 38 }, { -24, 9 }, { -23, 1 } },
	{ { -14, -71 }, { 20, -27 }, { 75, 20 }, { -9, 48 }, { -24, 2 }, { -24, 6 } },
	{ { 33, -93 }, { 1, -60 }, { 74, 1 }, { -2, 38 }, { -17, 0 }, { -24, -2 } },
	{ { -5, -64 }, { 19, -35 }, { 73, -4 }, { -10, 28 }, { -25, -14 }, { -24, 13 } },
	{ { 10, -80 }, { 19, -38 }, { 67, -7 }, { -22, 20 }, { -38, -20 }, { -26, 12 } },
	{ { 16, -64 }, { 19, -40 }, { 63, 1 }, { -10, 36 }, { -25, -7 }, { -24, 3 } },
	{ { 18, -72 }, { 23, -50 }, { 75, -8 }, { -8, 28 }, { -23, -10 }, { -24, 12 } },	/* 08 */
	{ { -12, -68 }, { 20, -43 }, { 75, -6 }, { -4, 20 }, { -19, -25 }, { -20, 10 } },
	{ { 2, -79 }, { 19, -51 }, { 66, -14 }, { -22, 16 }, { -38, -19 }, { -28, -3 } },
	{ { 5, -80 }, { 19, -59 }, { 81, -2 }, { -9, 37 }, { -24, -3 }, { -16, 14 } },
	{ { 7, -54 }, { 23, -50 }, { 64, -2 }, { -25, 30 }, { -40, -17 }, { -24, 2 } },
	{ { -42, -91 }, { 19, -65 }, { 89, -18 }, { -12, 0 }, { -26, -24 }, { -24, 14 } },
	{ { -29, -85 }, { 19, -86 }, { 79, -31 }, { -16, -4 }, { -31, -31 }, { -24, 2 } },
	{ { -3, -98 }, { 19, -67 }, { 60, -25 }, { -14, 2 }, { -30, -36 }, { -26, 11 } },
	{ { 14, -83 }, { 19, -51 }, { 88, 3 }, { 0, 38 }, { -15, 4 }, { -17, 2 } },	/* 10 */
	{ { 0, -69 }, { 19, -45 }, { 73, 6 }, { -9, 38 }, { -24, -4 }, { -20, 6 } },
	{ { -6, -72 }, { 19, -38 }, { 75, -8 }, { -12, 20 }, { -26, -24 }, { -7, 5 } },
	{ { 0, -85 }, { 21, -46 }, { 75, -10 }, { -10, 29 }, { -25, 0 }, { -24, 17 } },
	{ { -1, -57 }, { 19, -42 }, { 74, -2 }, { -7, 27 }, { -22, -17 }, { -14, 8 } },
	{ { 3, -92 }, { 19, -51 }, { 75, -8 }, { -9, 27 }, { -24, 4 }, { -24, 5 } },
	{ { -1, -61 }, { 19, -42 }, { 75, -10 }, { -7, 42 }, { -22, 3 }, { -20, -1 } },
	{ { 5, -96 }, { 19, -55 }, { 68, -20 }, { -9, 29 }, { -24, -10 }, { -22, 0 } },
	{ { 0, -68 }, { 19, -51 }, { 75, -8 }, { -9, 38 }, { -24, -4 }, { -24, -1 } },	/* 18 */
	{ { 0, -68 }, { 19, -51 }, { 75, -8 }, { -9, 38 }, { -24, -4 }, { -24, -1 } },
	{ { 0, -68 }, { 19, -51 }, { 75, -8 }, { -9, 38 }, { -24, -4 }, { -24, -1 } },
	{ { 5, -60 }, { 21, -27 }, { 75, 21 }, { -9, 52 }, { -24, 8 }, { -11, 1 } },
	{ { -9, -48 }, { 20, -22 }, { 60, 19 }, { -19, 35 }, { -34, -15 }, { -24, -2 } },
	{ { -15, -40 }, { 19, -11 }, { 59, 27 }, { -9, 44 }, { -24, -3 }, { -24, 0 } },
	{ { 2, -76 }, { 19, -51 }, { 75, -8 }, { -9, 38 }, { -24, -2 }, { -24, -1 } },
	{ { 14, -61 }, { 20, -38 }, { 61, 14 }, { -11, 41 }, { -26, 4 }, { -24, 2 } },
	{ { -10, -67 }, { 24, -35 }, { 77, 26 }, { -8, 38 }, { -23, 7 }, { -24, 2 } },	/* 20 */
	{ { 2, -76 }, { 17, -52 }, { 74, -8 }, { -9, 38 }, { -24, 1 }, { -24, 1 } },
	{ { 4, -68 }, { 20, -36 }, { 74, 8 }, { -22, 38 }, { -38, 2 }, { -18, 2 } },
	{ { 0, -68 }, { 19, -51 }, { 75, -8 }, { -9, 38 }, { -24, -1 }, { -24, -1 } },
	{ { 5, -69 }, { 19, -46 }, { 74, 3 }, { -8, 36 }, { -23, -7 }, { -43, 3 } },
	{ { -3, -75 }, { 19, -51 }, { 64, -7 }, { -9, 38 }, { -24, 0 }, { -24, 2 } },
	{ { -13, -76 }, { 19, -46 }, { 75, -9 }, { -9, 33 }, { -24, -5 }, { -24, 7 } },
	{ { -1, -68 }, { 19, -51 }, { 75, -8 }, { -9, 38 }, { -24, -4 }, { -24, -1 } },
	{ { 16, -74 }, { 19, -50 }, { 75, -2 }, { -9, 34 }, { -24, -13 }, { -24, 9 } },	/* 28 */
	{ { -10, -106 }, { 12, -60 }, { 99, -8 }, { -9, 45 }, { -24, 23 }, { 0, 8 } },
	{ { -8, -97 }, { 18, -49 }, { 58, -10 }, { -18, 5 }, { -33, -34 }, { -24, 8 } },
	{ { 23, -108 }, { 11, -71 }, { 60, -28 }, { -13, 1 }, { -28, -35 }, { -21, 15 } },
	{ { -2, -90 }, { 19, -60 }, { 77, -6 }, { -9, 38 }, { -24, -3 }, { -25, 13 } },
	{ { -10, -78 }, { 19, -51 }, { 75, -7 }, { -9, 38 }, { -24, 6 }, { -31, 12 } },
	{ { 11, -74 }, { 19, -41 }, { 75, -1 }, { -9, 38 }, { -24, 5 }, { -26, 12 } },
	{ { 12, -84 }, { 27, -66 }, { 69, -12 }, { -9, 19 }, { -24, -17 }, { -24, 2 } },
	{ { 31, -81 }, { 20, -51 }, { 75, -8 }, { -10, 26 }, { -25, -15 }, { -24, 5 } },	/* 30 */
	{ { 11, -75 }, { 19, -43 }, { 67, -2 }, { -12, 22 }, { -27, -20 }, { -24, 10 } },
	{ { 10, -89 }, { 19, -66 }, { 75, -18 }, { -9, 14 }, { -24, -23 }, { -24, -5 } },
	{ { 2, -75 }, { 19, -42 }, { 75, -1 }, { -9, 38 }, { -24, 5 }, { -24, 11 } },
	{ { -3, -130 }, { 23, -62 }, { 75, -17 }, { -6, 18 }, { -22, -11 }, { -20, 19 } },
	{ { 70, -92 }, { 19, -79 }, { 84, -39 }, { -9, 11 }, { -24, -14 }, { -24, 2 } },
	{ { 28, -111 }, { 19, -68 }, { 75, -23 }, { -9, 28 }, { -24, -4 }, { -36, 0 } },
	{ { -1, -62 }, { 19, -51 }, { 71, -6 }, { -9, 35 }, { -24, -14 }, { -24, 23 } },
	{ { 1, -76 }, { 21, -41 }, { 73, 4 }, { -9, 31 }, { -24, -10 }, { -24, -2 } },	/* 38 */
	{ { 16, -64 }, { 19, -39 }, { 63, 3 }, { -13, 35 }, { -28, -7 }, { -24, 3 } },
	{ { -14, -10 }, { 22, 11 }, { 58, 39 }, { -9, 56 }, { -24, -2 }, { -24, 6 } },
} ;

extern void *sfa3_sprite( int no, void *spr_adrs ) ;	/* the port's (sfa3_spr.c) */
static HIT_DATA aku_hit[8][PL1E_ROW_CNT] ;
static FRAME_BOX aku_fb[8][AKU_FB_CNT + 3] ;
static Uint8 aku_flip_buff[8][AKU_FLIP_FRAMES * 20 + AKU_FLIP_CNT * 4] __attribute__(( aligned( 4 ) )) ;
static Uint8 aku_buff[8][AKU_MED_FRAMES * 20 + AKU_MED_CNT * 4] __attribute__(( aligned( 4 ) )) ;
extern void *memset( void *s, int c, unsigned long n ) ;
static Uint32 aku_group[8][AKU_MED_CNT + AKU_FLIP_CNT] ;

/*==============================================================*/
/*			The Demon Flip's animations and holds				*/
/*==============================================================*/
static void aku_flip_set( PLAYER_WORK *pl_w, int no )
{
	Uint8 *top = ( Uint8 * )pl_w->char_adrs, *to = aku_flip_buff[no & 7], *first = to ;
	Uint32 *group = &aku_group[no & 7][AKU_FLIP] ;
	CATCH_POS *pos ;
	unsigned i, k, n ;

	for( i = 0, n = 0 ; i < AKU_FLIP_FRAMES ; i ++ ){
		if( aku_flip[i].ctr ){
			memset( to, 0, 20 ) ;
			to[1] = aku_flip[i].type ;
			to[2] = aku_flip[i].ctr ;
			to[3] = aku_flip[i].end ? END_OF_DATA : 0 ;
			*( Uint32 * )&to[4] = aku_flip[i].spr ;
			to[8] = 0x80 ;
			to[10] = aku_flip[i].atck ;
			to[12] = aku_flip[i].se ;
			to[16] = aku_flip[i].grip ;
			to[18] = aku_flip[i].box ;
			to += 20 ;
		}
		if( !aku_flip[i].end ) continue ;
		*( Uint32 * )to = ( Uint32 )( first + aku_flip[i].to * 20 - top ) ;
		to += 4 ;
		group[n ++] = ( Uint32 )( first - top ) ;
		first = to ;
	}
	for( i = 0 ; i < 0x3b ; i ++ ){
		for( k = 0 ; k < AKU_GRIPS ; k ++ ){
			pos = &pl_w->catch_pos_tbl[i][AKU_GRIP_FLIP + k] ;
			pos->x = aku_grip[i][k][0] ;
			pos->y = aku_grip[i][k][1] ;
			pos->no = aku_grip_no[k] ;
			pos->dir = 1 ;
			pos->prio = k ? -1 : 1 ;	/* in front of him once off the head */
			pos->rot = 0 ;
		}
	}
	for( i = 0 ; i < 3 ; i ++ ) pl_w->hit_box_tbl[AKU_BOX_FLIP + i] = aku_box[i] ;
}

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
	FRAME_BOX *fb ;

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
	aku_flip_set( pl_w, no ) ;
	dir[Char_Aku_Mod] = ( Uint32 )( ( Uint8 * )group - top ) ;
	if( !mod_ultimate( PL_AKUMA ) ) return ;
	/* the frame boxes, with room for the Demon Flip's: the jumping HP's body with its own attack box */
	fb = aku_fb[no & 7] ;
	memcpy( fb, pl_w->frame_box_tbl, AKU_FB_CNT * sizeof( FRAME_BOX ) ) ;
	pl_w->frame_box_tbl = fb ;
	fb[AKU_FB_PALM] = fb[36] ;
	fb[AKU_FB_PALM].atck_box = AKU_BOX_FLIP ;
	fb[AKU_FB_GRAB_P] = fb[AKU_FB_GRAB_K] = fb[3] ;
	fb[AKU_FB_GRAB_P].atck_box2 = ( Sint16 )( 0x8000 | ( AKU_BOX_FLIP + 1 ) ) ;
	fb[AKU_FB_GRAB_K].atck_box2 = ( Sint16 )( 0x8000 | ( AKU_BOX_FLIP + 2 ) ) ;
	/* the rows, with room after this game's for the medium ones */
	memcpy( aku_hit[no & 7], pl_w->hit_data_tbl, pl1e_at_shouryuu_m * sizeof( HIT_DATA ) ) ;
	pl_w->hit_data_tbl = aku_hit[no & 7] ;
	for( i = 0 ; i < sizeof( aku_val ) / sizeof( aku_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[aku_val[i].no] )[aku_val[i].at] = aku_val[i].val ;
	for( i = 0 ; i < sizeof( aku_row ) / sizeof( aku_row[0] ) ; i ++ ){
		memcpy( &pl_w->hit_data_tbl[aku_row[i].no], &pl_w->hit_data_tbl[aku_row[i].from], sizeof( HIT_DATA ) ) ;
		( ( Uint8 * )&pl_w->hit_data_tbl[aku_row[i].no] )[R_DAMAGE] = aku_row[i].dmg ;
	}
	for( i = 0 ; i < sizeof( aku_flip_row ) / sizeof( aku_flip_row[0] ) ; i ++ ){	/* the Demon Flip's */
		memcpy( &pl_w->hit_data_tbl[aku_flip_row[i].no], &pl_w->hit_data_tbl[aku_flip_row[i].from], sizeof( HIT_DATA ) ) ;
		pl_w->hit_data_tbl[aku_flip_row[i].no].damage = aku_flip_row[i].dmg ;
		if( aku_flip_row[i].kind ) pl_w->hit_data_tbl[aku_flip_row[i].no].atck_kind = aku_flip_row[i].kind ;
		else {	/* a throw: on ahead, where that one goes behind him, and down, with no getting out of it: he is slow to be ready */
			pl_w->hit_data_tbl[aku_flip_row[i].no].vector = 28 ;
			pl_w->hit_data_tbl[aku_flip_row[i].no].damage_type = 21 ;
		}
		if( aku_flip_row[i].no >= pl1e_at_flip_palm && aku_flip_row[i].no < pl1e_at_flip_kick ){	/* as Sakura Otoshi's third: away and down */
			pl_w->hit_data_tbl[aku_flip_row[i].no].damage_type = ( pl_w->hit_data_tbl[aku_flip_row[i].no].damage_type & ~DM_NO_MASK ) | 2 ;
			pl_w->hit_data_tbl[aku_flip_row[i].no].hit_stop = 13 ;
		}
		if( aku_flip_row[i].no >= pl1e_at_flip_kick && aku_flip_row[i].no < pl1e_at_flip_throw_p ){	/* a heavy hit, so he is ready first */
			pl_w->hit_data_tbl[aku_flip_row[i].no].damage_kind = ( pl_w->hit_data_tbl[aku_flip_row[i].no].damage_kind & ~K_LV_MASK ) | 0x30 ;
			pl_w->hit_data_tbl[aku_flip_row[i].no].sandbag_time = 40 ;
		}
	}
	sfa3_sprite( PL1E_SPR_DIVE, pl_w->spr_adrs ) ;	/* its drawing is read now, not in the fight */
	/* the medium Shoryuken's knock-back and meter, from the first Marvel vs. Capcom */
	/* the dive as a normal: no chip damage, and a medium kick's meter */
	row = ( Uint8 * )&pl_w->hit_data_tbl[pl1e_at_dive] ;
	row[R_KIND] &= ( Uint8 )~A_SPECIAL ;
	row[R_METER] = 6 ;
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
	{ pl26_at_final, 0x41, 10, 0, 0 }, { pl26_at_final_last, 0x41, 10, 12, 29 },	/* the last: high and away */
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


/*==============================================================*/
/*			Ryu's Seichuu Nidan Tsuki, Ken's step kick and		*/
/*			Chun-Li's Kouhou Kaiten Kyaku and Spinning Bird		*/
/*			Kick, of Street Fighter Alpha 3. The lengths, the	*/
/*			hits are that game's (the elbow and the step kick	*/
/*			go twice as far forward); the	*/
/*			drawings are read from its ROM (sfa3_spr.c), and	*/
/*			the boxes are that game's, frame for frame			*/
/*==============================================================*/
#define SFA_HB		200		/* free places in each one's hit_box_tbl, one for each box */
#define SFA_FB		170		/* at most, the character's own frame_box_tbl and the sets after it */
#define SFA_FRAMES	48
#define SFA_REC		0x80	/* in the box set: a frame after the attack */

typedef struct { Uint8 atk, head, torso, legs ; } SFA_BOXES ;	/* places in the boxes, from 1; 0: none */
typedef struct { Uint8 spr, ctr, dx, mark, box ; } SFA_F ;	/* dx: the game's dots of that game, a frame, forward */
typedef struct { Uint8 group, to, cnt, loop ; const SFA_F *f ; } SFA_ANIM ;

enum {	/* the drawings, from PL_SPR_SFA on (sfa3_spr.c's order) */
	S_ELBOW = 0, S_STEP = 8, S_FLIP = 21, S_SBK = 33, S_SPIN = 40, S_SBK_END = 48, S_KNEE = 56,
	S_ZAN = 63, S_DHAL = 77
} ;

static const HIT_BOX charlie_pool[] = {
	{ -22, 29, -87, 10 },
	{ -10, 23, -65, 22 },
	{ -7, 37, -22, 22 },
	{ -20, 18, -90, 10 },
	{ -24, 40, -64, 23 },
	{ -5, 26, 0, 44 },
	{ -44, 19, -57, 5 },
	{ -4, 11, -87, 10 },
	{ 0, 24, -60, 27 },
	{ 0, 30, -22, 22 },
} ;
static const SFA_BOXES charlie_boxes[] = {	/* attack, head, body, legs */
	{ 0, 1, 2, 3 },
	{ 0, 4, 5, 6 },
	{ 7, 4, 5, 6 },
	{ 0, 4, 2, 6 },
	{ 0, 8, 9, 10 },
} ;
static const SFA_F charlie_knee[] = {	/* Knee Bazooka, Alpha 3's X-ISM */
	{ 0, 3, 0, 0, 0 }, { 1, 2, 0, SFA_STEP, 0 }, { 2, 2, 0, SFA_STEP, 1 }, { 2, 7, 0, SFA_LEAP, 2 },
	{ 3, 9, 0, 0, 1 | SFA_REC }, { 4, 40, 0, 0, 3 | SFA_REC },
} ;
static const SFA_F charlie_knee_land[] = { { 5, 7, 0, 0, 4 | SFA_REC }, { 6, 4, 0, 0, 4 | SFA_REC } } ;
static const SFA_ANIM charlie_sfa[] = { { 20, CH21_EXT_KNEE, 6, 5, charlie_knee }, { 20, CH21_EXT_KNEE_LAND, 2, 1, charlie_knee_land } } ;

/* Zangief's, of Alpha 3's: forward and HP the headbutt, down-back and MK or HK the Dynamite and Russian Kicks, and in
   the air up and HP the headbutt, down and MK the knee drop */
static const HIT_BOX zan_pool[] = {
	{ -26, 18, -91, 13 }, { -13, 35, -63, 29 }, { -6, 35, -23, 29 },	/* 1: standing */
	{ -23, 18, -65, 10 }, { -9, 37, -45, 22 }, { -13, 42, -15, 19 },	/* 4: crouching */
	{ -14, 44, -74, 43 }, { -25, 55, -74, 28 }, { -64, 28, -73, 7 },	/* 7: the headbutt's */
	{ -22, 69, -7, 14 }, { -74, 36, -6, 6 }, { 4, 34, -58, 21 }, { -3, 50, -29, 11 }, { -74, 36, -8, 8 },	/* 10: the kicks' */
	{ -57, 33, -73, 7 },	/* 15: the air headbutt's hit */
	{ -59, 16, -72, 12 }, { -54, 15, -42, 7 }, { -43, 32, -53, 13 },	/* 16: the knee's */
} ;
static const SFA_BOXES zan_boxes[] = {	/* attack, head, body, legs */
	{ 0, 1, 2, 3 }, { 0, 4, 5, 6 }, { 0, 7, 0, 0 }, { 0, 8, 0, 0 }, { 9, 8, 0, 0 },
	{ 0, 4, 5, 10 }, { 11, 12, 13, 10 }, { 14, 12, 13, 10 }, { 15, 8, 0, 0 }, { 0, 7, 16, 0 }, { 17, 7, 18, 0 },
} ;
#define Z( n )	( S_ZAN - S_ELBOW + ( n ) )
static const SFA_F zan_hb[] = {
	{ Z( 0 ), 4, 0, 0, 1 }, { Z( 1 ), 2, 0, 0, 0 }, { Z( 2 ), 3, 0, SFA_LEAP, 2 }, { Z( 3 ), 6, 0, 0, 2 },
	{ Z( 4 ), 8, 0, 0, 4 }, { Z( 5 ), 6, 0, 0, 2 | SFA_REC }, { Z( 6 ), 1, 0, 0, 2 | SFA_REC },
} ;
static const SFA_F zan_hb_land[] = { { Z( 0 ), 2, 0, 0, 1 | SFA_REC }, { Z( 1 ), 1, 0, 0, 0 | SFA_REC } } ;
static const SFA_F zan_ahb[] = {
	{ Z( 2 ), 2, 0, 0, 2 }, { Z( 3 ), 2, 0, 0, 2 }, { Z( 4 ), 2, 0, 0, 3 }, { Z( 4 ), 4, 0, 0, 8 },
	{ Z( 5 ), 6, 0, 0, 2 | SFA_REC }, { Z( 6 ), 1, 0, 0, 2 | SFA_REC },
} ;
static const SFA_F zan_knee[] = { { Z( 6 ), 2, 0, 0, 2 }, { Z( 11 ), 2, 0, 0, 2 }, { Z( 12 ), 3, 0, 0, 9 }, { Z( 13 ), 32, 0, 0, 10 } } ;
#undef Z
static const SFA_ANIM zan_sfa[] = {
	{ 20, ZAN_CH_HB, 7, 6, zan_hb }, { 20, ZAN_CH_HB_LAND, 2, 1, zan_hb_land },
	{ 20, ZAN_CH_AHB, 6, 5, zan_ahb }, { 20, ZAN_CH_KNEE, 4, 3, zan_knee },
} ;

/* Dhalsim's, of Alpha 3's: Yoga Shock (back and LP held) and Yoga Stream */
static const HIT_BOX dhal_pool[] = {
	{ -19, 11, -82, 13 }, { 0, 23, -66, 23 }, { -4, 26, -22, 23 },	/* 1: standing */
	{ -12, 13, -59, 10 }, { -1, 22, -43, 16 }, { -4, 24, -15, 16 },	/* 4: crouching */
	{ -52, 28, -46, 18 },	/* 7: the shock's hit */
	{ -3, 18, -99, 11 }, { 13, 26, -66, 23 },	/* 8: breathing in */
	{ -24, 45, -43, 16 }, { -21, 47, -15, 16 },	/* 10: down low */
	{ -77, 57, -5, 5 }, { -93, 73, -5, 5 }, { -109, 89, -5, 5 },	/* 12: the fire */
} ;
static const SFA_BOXES dhal_boxes[] = {	/* attack, head, body, legs */
	{ 0, 1, 2, 3 }, { 0, 4, 5, 6 }, { 7, 1, 2, 3 }, { 0, 8, 9, 3 }, { 0, 0, 10, 11 },
	{ 12, 0, 10, 11 }, { 13, 0, 10, 11 }, { 14, 0, 10, 11 },
} ;
#define D( n )	( S_DHAL - S_ELBOW + ( n ) )
#define FIRE( n )	D( 13 + ( n ) )
static const SFA_F dhal_charge[] = { { D( 0 ), 4, 0, 0, 0 } } ;
static const SFA_F dhal_shock[] = {
	{ D( 0 ), 8, 0, 0, 0 }, { D( 1 ), 3, 0, 0, 0 }, { D( 2 ), 5, 0, 0, 2 }, { D( 2 ), 8, 0, 0, 0 | SFA_REC },
	{ D( 3 ), 6, 0, 0, 0 | SFA_REC }, { D( 1 ), 4, 0, 0, 0 | SFA_REC },
} ;
static const SFA_F dhal_stream[] = {
	{ D( 4 ), 3, 0, 0, 1 }, { D( 5 ), 3, 0, 0, 1 }, { D( 6 ), 3, 0, 0, 1 }, { D( 7 ), 3, 0, 0, 0 },
	{ D( 8 ), 14, 0, SFA_LEAP, 0 }, { D( 9 ), 2, 0, 0, 3 }, { D( 10 ), 4, 0, 0, 4 }, { D( 11 ), 4, 0, 0, 4 },
	/* the fire: 23 hits, as long as Yoga Inferno's */
	{ FIRE( 0 ), 3, 0, SFA_HIT, 5 }, { FIRE( 1 ), 3, 0, SFA_HIT, 6 }, { FIRE( 2 ), 3, 0, SFA_HIT, 7 }, { FIRE( 3 ), 3, 0, SFA_HIT, 7 },
	{ FIRE( 4 ), 3, 0, SFA_HIT, 7 }, { FIRE( 5 ), 3, 0, SFA_HIT, 7 }, { FIRE( 6 ), 3, 0, SFA_HIT, 7 }, { FIRE( 7 ), 3, 0, SFA_HIT, 7 },
	{ FIRE( 2 ), 3, 0, SFA_HIT, 7 }, { FIRE( 3 ), 3, 0, SFA_HIT, 7 }, { FIRE( 4 ), 3, 0, SFA_HIT, 7 }, { FIRE( 5 ), 3, 0, SFA_HIT, 7 },
	{ FIRE( 6 ), 3, 0, SFA_HIT, 7 }, { FIRE( 7 ), 3, 0, SFA_HIT, 7 }, { FIRE( 2 ), 3, 0, SFA_HIT, 7 }, { FIRE( 3 ), 3, 0, SFA_HIT, 7 },
	{ FIRE( 4 ), 3, 0, SFA_HIT, 7 }, { FIRE( 5 ), 3, 0, SFA_HIT, 7 }, { FIRE( 6 ), 3, 0, SFA_HIT, 7 }, { FIRE( 7 ), 3, 0, SFA_HIT, 7 },
	{ FIRE( 2 ), 3, 0, SFA_HIT, 7 }, { FIRE( 3 ), 3, 0, SFA_HIT, 7 }, { FIRE( 8 ), 3, 0, SFA_HIT, 7 }, { FIRE( 3 ), 3, 0, 0, 7 },
	{ D( 11 ), 16, 0, 0, 4 | SFA_REC }, { D( 12 ), 4, 0, 0, 0 | SFA_REC },
} ;
#undef D
#undef FIRE
static const SFA_ANIM dhal_sfa[] = {
	{ 20, DHAL_CH_CHARGE, 1, 0, dhal_charge }, { 20, DHAL_CH_SHOCK, 6, 5, dhal_shock }, { 20, DHAL_CH_STREAM, 34, 33, dhal_stream },
} ;

static const HIT_BOX ryu_pool[] = {
	{ -6, 9, -83, 8 },
	{ 1, 22, -56, 24 },
	{ 3, 24, -16, 16 },
	{ -14, 41, -16, 16 },
	{ -15, 19, -52, 6 },
	{ -17, 12, -70, 9 },
	{ -10, 23, -52, 19 },
	{ -43, 19, -52, 6 },
	{ -20, 33, -52, 19 },
} ;
static const SFA_BOXES ryu_boxes[] = {	/* attack, head, body, legs */
	{ 0, 1, 2, 3 },
	{ 0, 1, 2, 4 },
	{ 5, 6, 7, 4 },
	{ 8, 6, 9, 4 },
	{ 0, 6, 9, 4 },
} ;
static const SFA_F ryu_elbow[] = {
	{ 0, 4, 0, 0, 0 }, { 1, 4, 0, 0, 0 }, { 2, 4, 0, 0, 1 }, { 3, 2, 14, 0, 2 }, { 4, 4, 4, SFA_HIT, 3 },
	{ 4, 4, 6, 0, 4 | SFA_REC }, { 5, 4, 0, 0, 4 | SFA_REC }, { 6, 3, 0, 0, 4 | SFA_REC }, { 7, 3, 0, 0, 4 | SFA_REC },
} ;
static const SFA_ANIM ryu_sfa[] = { { 20, RYU_CH_ELBOW, 9, 8, ryu_elbow } } ;

static const HIT_BOX ken_pool[] = {
	{ -26, 24, -83, 8 },
	{ -22, 29, -57, 27 },
	{ -11, 37, -15, 15 },
	{ -75, 41, -59, 6 },
	{ -25, 27, -77, 8 },
	{ -41, 53, -50, 20 },
	{ -28, 21, -15, 15 },
	{ -5, 9, -83, 8 },
	{ 3, 22, -54, 26 },
	{ 1, 25, -15, 15 },
} ;
static const SFA_BOXES ken_boxes[] = {	/* attack, head, body, legs */
	{ 0, 1, 2, 3 },
	{ 4, 5, 6, 7 },
	{ 0, 5, 6, 7 },
	{ 0, 8, 9, 10 },
} ;
static const SFA_F ken_step[] = {
	{ 0, 6, 6, 0, 0 }, { 1, 5, 4, 0, 0 }, { 2, 4, 4, 0, 0 }, { 3, 7, 0, 0, 0 }, { 4, 1, 16, 0, 0 },
	{ 5, 2, 16, 0, 1 }, { 5, 2, 0, 0, 2 | SFA_REC }, { 6, 2, 0, 0, 2 | SFA_REC }, { 7, 2, 0, 0, 2 | SFA_REC },
	{ 8, 3, 0, 0, 2 | SFA_REC }, { 9, 3, 0, 0, 2 | SFA_REC }, { 10, 2, 0, 0, 0 | SFA_REC }, { 11, 2, 0, 0, 3 | SFA_REC },
	{ 12, 3, 0, 0, 3 | SFA_REC },
} ;
static const SFA_ANIM ken_sfa[] = { { 20, KEN_CH_STEP, 14, 13, ken_step } } ;

static const HIT_BOX chun_pool[] = {
	{ 0, 29, -64, 31 },
	{ -47, 30, -57, 6 },
	{ -42, 19, -69, 20 },
	{ -55, 6, -108, 17 },
	{ -32, 22, -105, 16 },
	{ -2, 9, -74, 6 },
	{ 2, 22, -48, 20 },
	{ 0, 24, -14, 14 },
	{ 1, 24, -12, 13 },
	{ -6, 33, -78, 16 },
	{ 0, 63, -70, 15 },
	{ 0, 75, -68, 13 },
	{ -8, 9, -58, 6 },
	{ 1, 20, -38, 14 },
	{ -4, 25, -12, 12 },
} ;
static const SFA_BOXES chun_boxes[] = {	/* attack, head, body, legs */
	{ 0, 1, 0, 0 },
	{ 2, 1, 3, 0 },
	{ 0, 1, 3, 0 },
	{ 4, 1, 3, 5 },
	{ 0, 6, 7, 8 },
	{ 0, 0, 0, 0 },
	{ 0, 9, 0, 0 },
	{ 10, 9, 0, 0 },
	{ 0, 1, 11, 0 },
	{ 12, 1, 11, 0 },
	{ 0, 13, 14, 15 },
} ;
static const SFA_F chun_flip[] = {
	{ 0, 2, 0, 0, 0 }, { 1, 2, 0, 0, 0 }, { 2, 5, 0, 0, 1 }, { 3, 3, 0, SFA_HIT, 2 }, { 4, 3, 0, 0, 3 },
	{ 5, 3, 0, 0, 0 | SFA_REC }, { 6, 6, 0, SFA_LEAP, 0 | SFA_REC }, { 7, 8, 0, 0, 0 | SFA_REC },
	{ 8, 4, 0, 0, 0 | SFA_REC }, { 9, 4, 0, 0, 0 | SFA_REC },
} ;
static const SFA_F chun_flip_land[] = { { 10, 3, 0, 0, 4 | SFA_REC }, { 11, 5, 0, 0, 4 | SFA_REC } } ;
static const SFA_F chun_sbk_start[] = {
	{ S_SBK - S_FLIP + 0, 2, 0, 0, 5 }, { S_SBK - S_FLIP + 1, 3, 0, 0, 5 }, { S_SBK - S_FLIP + 2, 3, 0, 0, 5 },
	{ S_SBK - S_FLIP + 3, 2, 0, 0, 6 }, { S_SBK - S_FLIP + 4, 2, 0, 0, 6 }, { S_SBK - S_FLIP + 5, 3, 0, 0, 6 },
	{ S_SBK - S_FLIP + 6, 4, 0, 0, 7 },
} ;
#define SPIN( n )	( S_SPIN - S_FLIP + ( n ) )
static const SFA_F chun_sbk_spin[] = {
	{ SPIN( 0 ), 2, 0, SFA_HIT, 8 }, { SPIN( 1 ), 2, 0, 0, 0 }, { SPIN( 2 ), 2, 0, 0, 8 }, { SPIN( 3 ), 2, 0, 0, 9 },
	{ SPIN( 4 ), 2, 0, 0, 8 }, { SPIN( 5 ), 2, 0, 0, 0 }, { SPIN( 6 ), 2, 0, 0, 8 }, { SPIN( 7 ), 2, 0, SFA_TURN_END, 9 },
} ;
#define END( n )	( S_SBK_END - S_FLIP + ( n ) )
static const SFA_F chun_sbk_end[] = {
	{ END( 0 ), 2, 0, 0, 4 | SFA_REC }, { END( 1 ), 3, 0, 0, 10 | SFA_REC }, { END( 2 ), 2, 0, 0, 10 | SFA_REC },
	{ END( 3 ), 2, 0, 0, 10 | SFA_REC }, { END( 4 ), 2, 0, 0, 4 | SFA_REC }, { END( 5 ), 3, 0, 0, 4 | SFA_REC },
	{ END( 6 ), 2, 0, 0, 4 | SFA_REC }, { END( 7 ), 2, 0, 0, 4 | SFA_REC },
} ;
static const SFA_F chun_sbk_jstart[] = {
	{ S_SBK - S_FLIP + 0, 3, 0, 0, 4 }, { S_SBK - S_FLIP + 1, 2, 0, 0, 4 }, { S_SBK - S_FLIP + 2, 3, 0, 0, 4 },
} ;
#undef SPIN
#undef END
static const SFA_ANIM chun_sfa[] = {
	{ 20, CHUN_CH_FLIP, 10, 8, chun_flip }, { 20, CHUN_CH_FLIP_LAND, 2, 1, chun_flip_land },
	{ Char_Special, CHUN_CH_SBK_START, 7, 6, chun_sbk_start }, { Char_Special, CHUN_CH_SBK_SPIN, 8, 0, chun_sbk_spin },
	{ Char_Special, CHUN_CH_SBK_END, 8, 7, chun_sbk_end }, { Char_Special, CHUN_CH_SBK_JSTART, 3, 2, chun_sbk_jstart },
} ;

/* mediums mod: Felicia's Hissing Charge (her specials 30 and 31), head ride (32) and Toy Touch (33), with Vampire
   Savior's drawings (sfa3_spr.c's VSV_TOP) and lengths, and Toy Touch's attack box */
#define VSV_TOP		0x7500
static const HIT_BOX fel_pool[] = {
	{ -3, 22, -55, 14 },	/* her crouch's */
	{ 7, 40, -20, 23 },
	{ -96, 34, -12, 12 },	/* Toy Touch's: her reaching paw on that game's drawing */
} ;
static const SFA_BOXES fel_boxes[] = { { 0, 1, 2, 0 }, { 3, 1, 2, 0 } } ;
static const SFA_F fel_charge[] = { { 0, 3, 0, 0, 0 }, { 1, 2, 0, 0, 0 }, { 2, 3, 0, 0, 0 } } ;
static const SFA_F fel_charge_end[] = { { 1, 3, 0, 0, 0 }, { 2, 3, 0, 0, 0 }, { 3, 4, 0, 0, 0 } } ;
static const SFA_F fel_sit[] = { { 4, 4, 0, 0, 0 }, { 5, 4, 0, 0, 0 }, { 6, 5, 0, 0, 0 }, { 7, 5, 0, 0, 0 }, { 8, 5, 0, 0, 0 } } ;
static const SFA_F fel_toy[] = {
	{ 9, 2, 0, 0, 0 }, { 10, 4, 0, 0, 0 }, { 11, 2, 0, 0, 0 }, { 12, 3, 0, 0, 1 }, { 13, 2, 0, 0, 0 | SFA_REC },
	{ 14, 4, 0, 0, 0 | SFA_REC }, { 15, 8, 0, 0, 0 | SFA_REC }, { 16, 2, 0, 0, 0 | SFA_REC }, { 17, 3, 0, 0, 0 | SFA_REC },
} ;
static const SFA_ANIM fel_sfa[] = {
	{ Char_Special, 30, 3, 1, fel_charge }, { Char_Special, 31, 3, 2, fel_charge_end },
	{ Char_Special, 32, 5, 1, fel_sit }, { Char_Special, 33, 9, 8, fel_toy },
} ;

/* the sounds its frames ask for (cg_se): this game's attack shout on the kicks and the elbow, and on each turn of the
   spin the sound of Ryu's Tatsumaki's */
static Uint8 sfa_se( const SFA_ANIM *a, int k )
{
	if( a->f == fel_charge || a->f == fel_charge_end || a->f == fel_sit || a->f == fel_toy ) return 0 ;
	if( a->group == Char_Special ) return a->to == CHUN_CH_SBK_SPIN && !k ? 0x96 : 0 ;
	if( a->f == ryu_elbow ) return k == 3 ? 3 : 0 ;
	if( a->f == ken_step ) return k == 5 ? 3 : 0 ;
	return a->f == chun_flip && k == 2 ? 3 : 0 ;
}

static FRAME_BOX sfa_fb[8][SFA_FB] ;
static Uint32 sfa_group[8][2][40] ;
static Uint8 sfa_buff[8][SFA_FRAMES * 20 + 8 * 4] __attribute__(( aligned( 4 ) )) ;

/* spr: the first of the character's drawings in sfa3_spr.c; fbs and c20, c21: how many its frame boxes and groups have */
static void sfa_put( PLAYER_WORK *pl_w, int no, const SFA_ANIM *anim, int anims, const SFA_BOXES *box, int boxes, const HIT_BOX *pool, int pooled,
	int spr, int fbs, int c20, int c21 )
{
	Uint8 *top = ( Uint8 * )pl_w->char_adrs, *to = sfa_buff[no & 7], *tmpl ;
	Uint32 *dir = ( Uint32 * )( top + pl_w->char_ofs ), *tbl ;
	FRAME_BOX *fb = sfa_fb[no & 7] ;
	int i, k, g ;

	if( pl_w->frame_box_tbl != fb ){	/* its frame boxes and the new ones, in a copy */
		memcpy( fb, pl_w->frame_box_tbl, fbs * sizeof( FRAME_BOX ) ) ;
		for( i = 0 ; i < pooled ; i ++ ) pl_w->hit_box_tbl[SFA_HB + i] = pool[i] ;
		for( i = 0 ; i < boxes ; i ++ ){
			const SFA_BOXES *b = &box[i] ;
			FRAME_BOX *f = &fb[fbs + i] ;

			*f = fb[0] ;	/* for the box a throw catches */
			f->catch_box = fb[pl_w->load_type == PL_CHUN_LI ? 57 : 5].catch_box ;
			f->atck_box = b->atk ? SFA_HB - 1 + b->atk : 0 ;
			f->atck_box2 = 0 ;
			f->body_box0 = b->head ? SFA_HB - 1 + b->head : 0 ;
			f->body_box1 = b->torso ? SFA_HB - 1 + b->torso : 0 ;
			f->body_box2 = b->legs ? SFA_HB - 1 + b->legs : 0 ;
			f->body_box3 = 0 ;
			f->unk_0e = 0 ;
		}
		pl_w->frame_box_tbl = fb ;
	}
	tbl = ( Uint32 * )( top + dir[20] ) ;
	if( tbl == sfa_group[no & 7][0] ) return ;	/* already there */
	tmpl = top + ( ( Uint32 * )( top + dir[7] ) )[2] ;	/* standing HP's frames, for what these leave alone */
	for( g = 0 ; g < 2 ; g ++ ){
		int group = g ? Char_Special : 20, count = g ? c21 : c20 ;

		if( !count ) continue ;
		tbl = ( Uint32 * )( top + dir[group] ) ;
		for( i = 0 ; i < count ; i ++ ) sfa_group[no & 7][g][i] = tbl[i] ;
	}
	for( i = 0 ; i < anims ; i ++ ){
		const SFA_ANIM *a = &anim[i] ;
		Uint8 *first = to ;

		sfa_group[no & 7][a->group == Char_Special][a->to] = ( Uint32 )( to - top ) ;
		for( k = 0 ; k < a->cnt ; k ++, to += 20 ){
			memcpy( to, tmpl + ( a->f[k].box & SFA_REC ? 3 * 20 : 0 ), 20 ) ;
			to[0] = a->f[k].dx ;
			to[1] = a->f[k].mark ;
			to[2] = a->f[k].ctr ;
			to[3] = k == a->cnt - 1 ? END_OF_DATA : 0 ;
			*( Sint32 * )&to[4] = spr + a->f[k].spr ;
			to[11] = to[12] = to[14] = to[15] = 0 ;
			to[12] = sfa_se( a, k ) ;
			*( Uint16 * )&to[18] = ( Uint16 )( fbs + ( a->f[k].box & ~SFA_REC ) ) ;
		}
		*( Uint32 * )to = ( Uint32 )( first + a->loop * 20 - top ) ;
		to += 4 ;
	}
	dir[20] = ( Uint32 )( ( Uint8 * )sfa_group[no & 7][0] - top ) ;
	if( c21 ) dir[Char_Special] = ( Uint32 )( ( Uint8 * )sfa_group[no & 7][1] - top ) ;
}

/* a new row: a copy of another with its own damage */
static void sfa_row( PLAYER_WORK *pl_w, int to, int from, int dmg )
{
	Uint8 *row = ( Uint8 * )&pl_w->hit_data_tbl[to] ;

	memcpy( row, &pl_w->hit_data_tbl[from], 28 ) ;
	row[R_DAMAGE] = ( Uint8 )dmg ;
}

#ifndef SBK_ON_TYPE
#define SBK_ON_TYPE	0x80
#define SBK_ON_VEC	0
#define SBK_ON_POW	2
#endif
/* Spinning Bird Kick's row: Ryu's Tatsumaki's on the ground, for the air too */
static const Uint8 sbk_row[28] = {
	16, 0x81, 0x10, 0x30, 0, 10, 0x1e, 0, 0x1c, 10, 0x80, 3, 0x0c, 0x0c, 0, 0x5a, 0, 0, 0, 1, 0, 0, 0, 0x1e, 0, 6, 0, 0
} ;

extern void *sfa3_sprite( int no, void *spr_adrs ) ;	/* the port's (sfa3_spr.c) */

/*==============================================================*/
/* the elbow and the step kick, under way: the second hit, and the steps forward */
void mod_sfa_move( PLAYER_WORK *pl_w )
{
	Float spd ;

	if( pl_char_move( pl_w ) < 0 ){
		pl_stand_ret( pl_w ) ;
		return ;
	}
	if( pl_w->cg_type == SFA_HIT ){
		pl_w->cg_type = 0 ;
		pl_w->atck_no ++ ;
		HIT_RESET( pl_w ) ;
	}
	spd = DOT_X( ( Float )( Uint8 )pl_w->cg_prm ) ;
	pl_w->pos.x += pl_w->pl_dir ? spd : -spd ;
}

/*==============================================================*/
static void fel_sfa_set( PLAYER_WORK *pl_w, int no )
{
	if( !mod_ultimate( PL_FELICIA ) ) return ;
	sfa_put( pl_w, no, fel_sfa, sizeof( fel_sfa ) / sizeof( fel_sfa[0] ), fel_boxes, 2, fel_pool, 3, VSV_TOP, 120, 8, 30 ) ;
	sfa3_sprite( VSV_TOP, pl_w->spr_adrs ) ;
}

static void zan_sfa_set( PLAYER_WORK *pl_w, int no )
{
	Uint8 *jhp = ( Uint8 * )&pl_w->hit_data_tbl[ATCK_JUMP_HP], *jmk = ( Uint8 * )&pl_w->hit_data_tbl[ATCK_JUMP_MK] ;
	Uint8 *drop = ( Uint8 * )&pl_w->hit_data_tbl[0x16] ;

	sfa_put( pl_w, no, zan_sfa, sizeof( zan_sfa ) / sizeof( zan_sfa[0] ), zan_boxes, sizeof( zan_boxes ) / sizeof( zan_boxes[0] ), zan_pool, sizeof( zan_pool ) / sizeof( zan_pool[0] ), PL_SPR_SFA + S_ELBOW, 150, 5, 0 ) ;
	if( !mod_ultimate( PL_ZANGIEF ) ) return ;
	sfa3_sprite( PL_SPR_SFA + S_ZAN, pl_w->spr_adrs ) ;
	/* each hits as this game's move most like it does */
	sfa_row( pl_w, pl01_at_headbutt, ATCK_STAND_HP, ( ( Uint8 * )&pl_w->hit_data_tbl[ATCK_STAND_HP] )[R_DAMAGE] ) ;
	sfa_row( pl_w, pl01_at_air_hb, 0x13, jhp[R_DAMAGE] ) ;	/* its own air headbutt, as hard as jumping HP */
	sfa_row( pl_w, pl01_at_knee_mk, 0x16, jmk[R_DAMAGE] > drop[R_DAMAGE] ? jmk[R_DAMAGE] : drop[R_DAMAGE] ) ;
}

static void dhal_sfa_set( PLAYER_WORK *pl_w, int no )
{
	Uint8 *f, *row ;
	int k ;

	sfa_put( pl_w, no, dhal_sfa, sizeof( dhal_sfa ) / sizeof( dhal_sfa[0] ), dhal_boxes, sizeof( dhal_boxes ) / sizeof( dhal_boxes[0] ), dhal_pool, sizeof( dhal_pool ) / sizeof( dhal_pool[0] ), PL_SPR_SFA + S_ELBOW, 150, 19, 0 ) ;
	if( !mod_ultimate( PL_DHALSIM ) ) return ;
	sfa3_sprite( PL_SPR_SFA + S_DHAL, pl_w->spr_adrs ) ;
	/* Yoga Inferno starts with Yoga Tempest's drawings, in its own time */
	f = armor_frame( pl_w, Char_Super, 0 ) ;
	for( k = 0 ; k < 5 ; k ++ ) *( Sint32 * )&f[k * 20 + 4] = PL_SPR_SFA + S_DHAL + ( k ? 8 : 7 ) ;
	sfa_row( pl_w, pl25_at_shock, pl25_at_far_mp, 12 ) ;
	row = ( Uint8 * )&pl_w->hit_data_tbl[pl25_at_shock] ;
	row[R_KIND] = ( Uint8 )( ( row[R_KIND] & ~A_LO ) | A_HI ) ;	/* an overhead */
	/* Yoga Stream: fire that hits as often and for as much as Inferno's, low and without lifting them off it; the last
	   one a sweep */
	for( k = 0 ; k < 2 ; k ++ ){
		const Uint8 *fire = ( const Uint8 * )&pl_w->hit_data_tbl[pl25_at_inferno_1] ;
		int to = k ? pl25_at_stream_last : pl25_at_stream ;

		sfa_row( pl_w, to, k ? ATCK_CROUCH_HK : ATCK_CROUCH_MP, 3 ) ;	/* each hit 1 less than at first: it is a low */
		row = ( Uint8 * )&pl_w->hit_data_tbl[to] ;
		row[R_KIND] = ( Uint8 )( ( fire[R_KIND] & ~A_HI ) | A_LO ) ;	/* low */
		row[3] = fire[3] ;	/* the burn */
		row[R_STOP] = 1 ;	/* he doesn't stand still on each hit, as with Inferno's flames */
		row[R_METER] = 0 ;
	}
}

static void ryu_sfa_set( PLAYER_WORK *pl_w, int no )
{
	sfa_put( pl_w, no, ryu_sfa, 1, ryu_boxes, sizeof( ryu_boxes ) / sizeof( ryu_boxes[0] ), ryu_pool, sizeof( ryu_pool ) / sizeof( ryu_pool[0] ), PL_SPR_SFA + S_ELBOW, 140, 13, 0 ) ;
	if( !mod_ultimate( PL_RYU ) ) return ;
	sfa3_sprite( PL_SPR_SFA + S_ELBOW, pl_w->spr_adrs ) ;
	sfa_row( pl_w, pl00_at_elbow, ATCK_STAND_MP, 10 ) ;
	sfa_row( pl_w, pl00_at_elbow + 1, ATCK_STAND_MP, 6 ) ;
}

static void ken_sfa_set( PLAYER_WORK *pl_w, int no )
{
	sfa_put( pl_w, no, ken_sfa, 1, ken_boxes, sizeof( ken_boxes ) / sizeof( ken_boxes[0] ), ken_pool, sizeof( ken_pool ) / sizeof( ken_pool[0] ), PL_SPR_SFA + S_STEP, 108, 10, 0 ) ;
	if( !mod_ultimate( PL_KEN ) ) return ;
	sfa3_sprite( PL_SPR_SFA + S_STEP, pl_w->spr_adrs ) ;
	sfa_row( pl_w, pl27_at_step_kick, ATCK_STAND_HP, 17 ) ;
}

static void chun_sfa_set( PLAYER_WORK *pl_w, int no )
{
	int i ;

	sfa_put( pl_w, no, chun_sfa, sizeof( chun_sfa ) / sizeof( chun_sfa[0] ), chun_boxes, sizeof( chun_boxes ) / sizeof( chun_boxes[0] ), chun_pool, sizeof( chun_pool ) / sizeof( chun_pool[0] ), PL_SPR_SFA + S_FLIP, 120, 15, 30 ) ;
	if( !mod_ultimate( PL_CHUN_LI ) ) return ;
	sfa3_sprite( PL_SPR_SFA + S_FLIP, pl_w->spr_adrs ) ;
	sfa_row( pl_w, pl1b_at_flip, ATCK_STAND_MK, 9 ) ;
	sfa_row( pl_w, pl1b_at_flip + 1, ATCK_CROUCH_HK, 5 ) ;
	( ( Uint8 * )&pl_w->hit_data_tbl[pl1b_at_flip + 1] )[R_KIND] &= ( Uint8 )~A_LO ;
	memcpy( &pl_w->hit_data_tbl[pl1b_at_sbk], sbk_row, 28 ) ;
	memcpy( &pl_w->hit_data_tbl[pl1b_at_jsbk], sbk_row, 28 ) ;
	( ( Uint8 * )&pl_w->hit_data_tbl[pl1b_at_jsbk] )[18] = 0x84 ;	/* hit_flag, as Ryu's: the last air hit ends an air combo */
	for( i = 0 ; i < 2 ; i ++ ){	/* the hits before the last: no knock-down yet */
		Uint8 *row = ( Uint8 * )&pl_w->hit_data_tbl[i ? pl1b_at_jsbk_on : pl1b_at_sbk_on] ;

		memcpy( row, sbk_row, 28 ) ;
		row[R_TYPE] = SBK_ON_TYPE ;
		row[R_VECTOR] = SBK_ON_VEC ;
		row[R_POWER] = SBK_ON_POW ;
	}
}

/****************************************************************/
/*			Charlie. The faster lengths and higher damage of	*/
/*			X-Men vs. Street Fighter's, the medium specials,	*/
/*			Alpha 3's Knee Bazooka (its drawings, from its ROM,	*/
/*			and its boxes) and Shadow's Final Mission of Marvel	*/
/*			Super Heroes vs. Street Fighter, out of drawings	*/
/*			this game has; his moves are in s_pl21.c			*/
/****************************************************************/
static const struct { Uint8 no, at, val ; } chl_val[] = {
	{ 0x37, R_DAMAGE, 10 }, { 0x37, R_POWER, 2 },	/* Somersault Justice's rush: 4, 5 */
	{ 0x38, R_DAMAGE, 10 },	/* and the rest: 8 */
	{ 0x39, R_DAMAGE, 7 },	/* Crossfire Blitz's dash: 1 */
} ;
static const struct {
	Uint8	group, no, startup, recovery ;
} chl_time[] = {
	{ Char_Stand_P, 0, 3, 0 }, { Char_Stand_P, 1, 5, 0 }, { Char_Stand_P, 2, 7, 0 },
	{ Char_Stand_K, 0, 0, 10 }, { Char_Stand_K, 1, 7, 0 }, { Char_Stand_K, 2, 8, 18 },
	{ Char_Crouch_P, 0, 3, 4 }, { Char_Crouch_P, 1, 0, 9 }, { Char_Crouch_P, 2, 7, 14 },
	{ Char_Crouch_K, 0, 3, 5 }, { Char_Crouch_K, 1, 5, 14 }, { Char_Crouch_K, 2, 7, 0 },
} ;
/* Knee Bazooka's hit record: the one Guile's knee has in this game */
static const Uint8 chl_knee[28] = {
	0x0d, 0x00, 0x00, 0xb0, 0x04, 0x0a, 0x10, 0x00, 0x1a, 0x08, 0x60, 0x00, 0x08, 0x0a, 0x00, 0x14, 0x13, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0x01, 0x13 } ;
/* Final Mission's own lunge, out of his frames: the ones Shadow's has, the lunge's start cut shorter. dx: dots of that game a frame, forward; mark 1: the freeze starts */
static const struct { Uint8 group, no, frame, ctr, dx, mark, end ; } chl_fm_f[] = {
	{ 2, 0, 0, 3, 0, 0, 0 }, { 2, 0, 0, 6, 0, 1, 0 }, { 2, 0, 2, 4, 18, 0, 0 },	/* faster than that game's start-up */
	{ Char_Crouch_P, 2, 0, 4, 4, 0, 0 }, { Char_Crouch_P, 2, 1, 2, 0, 0, 0 }, { Char_Crouch_P, 2, 2, 6, 0, 0, 0 },
	{ Char_Crouch_P, 2, 3, 6, 0, 0, 0 }, { Char_Crouch_P, 2, 4, 4, 0, 0, 0 }, { Char_Crouch_P, 2, 5, 6, 0, 0, 0 },
	{ Char_Crouch_P, 2, 6, 4, 0, 0, 1 },
} ;
#define CHL_FM		( sizeof( chl_fm_f ) / sizeof( chl_fm_f[0] ) )
static Uint8 chl_fm_buff[8][CHL_FM * 20 + 2 * 4] __attribute__(( aligned( 4 ) )) ;

static void chl_fm_put( PLAYER_WORK *pl_w, int no )
{
	Uint8 *top = ( Uint8 * )pl_w->char_adrs, *to = chl_fm_buff[no & 7], *first = to ;
	Uint32 *dir = ( Uint32 * )( top + pl_w->char_ofs ), *group = sfa_group[no & 7][0] ;
	int i, anim = CH21_EXT_FM ;

	if( ( Uint32 * )( top + dir[20] ) != group ) return ;	/* it follows Knee Bazooka's */
	for( i = 0 ; i < ( int )CHL_FM ; i ++, to += 20 ){
		Uint32 *tbl = ( Uint32 * )( top + dir[chl_fm_f[i].group] ) ;

		memcpy( to, top + tbl[chl_fm_f[i].no] + chl_fm_f[i].frame * 20, 20 ) ;
		to[0] = chl_fm_f[i].dx ;
		to[1] = chl_fm_f[i].mark ;
		to[2] = chl_fm_f[i].ctr ;
		to[3] = chl_fm_f[i].end ? END_OF_DATA : 0 ;
		if( chl_fm_f[i].end ){
			*( Uint32 * )( to + 20 ) = ( Uint32 )( to - top ) ;
			group[anim ++] = ( Uint32 )( first - top ) ;
			to += 4 ;
			first = to + 20 ;
		}
	}
}

static void chl_set( PLAYER_WORK *pl_w, int no )
{
	Uint8 *top = ( Uint8 * )pl_w->char_adrs ;
	Uint32 *dir = ( Uint32 * )( top + pl_w->char_ofs ), *tbl ;
	unsigned i ;

	sfa_put( pl_w, no, charlie_sfa, 2, charlie_boxes, sizeof( charlie_boxes ) / sizeof( charlie_boxes[0] ), charlie_pool, sizeof( charlie_pool ) / sizeof( charlie_pool[0] ), PL_SPR_SFA + S_KNEE, 104, 10, 0 ) ;
	if( !mod_ultimate( PL_CHARLIE ) ) return ;
	sfa3_sprite( PL_SPR_SFA + S_KNEE, pl_w->spr_adrs ) ;
	for( i = 0 ; i < sizeof( chl_time ) / sizeof( chl_time[0] ) ; i ++ ){
		tbl = ( Uint32 * )( top + dir[chl_time[i].group] ) ;
		box_retime( pl_w, top + tbl[chl_time[i].no], chl_time[i].startup, chl_time[i].recovery ) ;
	}
	for( i = 0 ; i < sizeof( chl_val ) / sizeof( chl_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[chl_val[i].no] )[chl_val[i].at] = chl_val[i].val ;
	/* medium Somersault Shell and Moonsault Slash: the heavy's record with the damage halfway */
	chl_fm_put( pl_w, no ) ;
	sfa_row( pl_w, pl21_at_mission, ATCK_CROUCH_HP, 12 ) ;	/* Final Mission: the lunge, each spark and the blast, 63 shown in all, as in that game */
	sfa_row( pl_w, pl21_at_mission_end, pl21_at_throw_k, 42 ) ;
	( ( Uint8 * )&pl_w->hit_data_tbl[pl21_at_mission_end] )[0x12] |= NO_SCALE ;	/* the sparks before it mustn't shrink it */
	sfa_row( pl_w, pl21_at_mission_spark, pl21_at_throw_k_hit, 2 ) ;
	sfa_row( pl_w, pl21_at_smr_med, 0x35, 14 ) ;	/* light 18, heavy 10 */
	sfa_row( pl_w, pl21_at_moonsault_med, 72, 19 ) ;	/* light 18, heavy 20 */
	memcpy( &pl_w->hit_data_tbl[pl21_at_knee], chl_knee, 28 ) ;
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

/*==============================================================*/
/*			Blackheart. The higher damage of Marvel Super		*/
/*			Heroes vs. Street Fighter, the medium Dark			*/
/*			Thunder's drawings, straight ahead, and the row of	*/
/*			Mephisto's grab; his moves are in s_pl35.c			*/
/*==============================================================*/
static const struct { Uint8 no, at, val ; } blk_val[] = {
	{ 0x02, R_DAMAGE, 15 }, { pl35_at_fiend_hp, R_DAMAGE, 4 },	/* standing HP: 2, each fiend 3 */
	{ 0x04, R_DAMAGE, 10 },	/* standing MK: 9 */
	{ 0x05, R_DAMAGE, 10 },	/* standing HK: 4 */
	{ 0x07, R_DAMAGE, 10 },	/* crouching MP: 9 */
	{ 0x08, R_DAMAGE, 13 }, { pl35_at_fiend_chp, R_DAMAGE, 4 },	/* crouching HP: 4, each fiend 3 */
	{ pl35_at_fiend_chk, R_DAMAGE, 15 },	/* crouching HK's fiend: 4 */
	{ pl35_at_fiend_jhp, R_DAMAGE, 4 },	/* jumping HP's fiends: 3 */
	{ pl35_at_inferno_counter, R_DAMAGE, 12 }, { pl35_at_inferno, R_DAMAGE, 12 }, { pl35_at_inferno_assist, R_DAMAGE, 12 },	/* 10 */
} ;

/* the grab's end: that game's row, 40 there, in this game's form */
static const Uint8 blk_grab[28] = { 70, 2, 0x60, 0x02, 0, 8, 0, 15, 0x19, 4, 0x80, 0, 0x0c, 0x0d } ;

static Uint32 blk_buff[8][( 18 * 20 + 8 ) / 4] ;	/* the medium Dark Thunder's animations */

static void blk_set( PLAYER_WORK *pl_w, int no )
{
	Uint8 *top = ( Uint8 * )pl_w->char_adrs ;
	Uint32 *tbl ;
	Uint8 *fr = ( Uint8 * )blk_buff[no & 7] ;
	unsigned i ;

	if( !mod_ultimate( PL_BLACKHEART ) ) return ;
	/* the animations 4 and 7 are the medium's, but in this game they are the heavy's 5 and 8, the same data. They get a
	   copy of it with their own drawings, which are left over here. The bolt's far
	   part ends with 7 at every strength: that is only right with these, as this game's is the heavy's */
	tbl = ( Uint32 * )( top + pl_w->char_ofs ) ;
	tbl = ( Uint32 * )( top + tbl[Char_Special] ) ;

	memcpy( fr, top + tbl[5], 14 * 20 + 4 ) ;	/* and the word after the last frame: where it goes on from */
	memcpy( fr + 14 * 20 + 4, top + tbl[8], 4 * 20 + 4 ) ;
	for( i = 0 ; i < 14 ; i ++ ){
		*( Sint32 * )&fr[i * 20 + 4] = 807 + i ;
		fr[i * 20 + 18] = i < 2 ? 64 : i < 4 ? 70 : i < 6 ? 71 : 72 ;	/* the boxes */
	}
	if( *( Uint32 * )&fr[14 * 20] >= tbl[5] && *( Uint32 * )&fr[14 * 20] < tbl[5] + 14 * 20 ) *( Uint32 * )&fr[14 * 20] += ( Uint32 )( fr - ( top + tbl[5] ) ) ;	/* in the copy itself */
	tbl[4] = ( Uint32 )( fr - top ) ;
	fr += 14 * 20 + 4 ;
	for( i = 0 ; i < 4 ; i ++ ) *( Sint32 * )&fr[i * 20 + 4] = 821 + i ;
	*( Uint32 * )&fr[4 * 20] = ( Uint32 )( fr + 3 * 20 - top ) ;	/* it goes on from the heavy's first drawing, which showed at the end */
	tbl[7] = ( Uint32 )( fr - top ) ;
	sfa3_sprite( PL35_SPR_HEAD, pl_w->spr_adrs ) ;	/* the drawings of the grab are read now, not in the fight */
	memcpy( &pl_w->hit_data_tbl[pl35_at_mephisto], blk_grab, 28 ) ;
	for( i = 0 ; i < sizeof( blk_val ) / sizeof( blk_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[blk_val[i].no] )[blk_val[i].at] = blk_val[i].val ;
}

/*==============================================================*/
/*			Storm. The numbers of X-Men vs. Street Fighter		*/
/*			where they are better; her moves are in s_pl2a.c	*/
/*==============================================================*/
static const struct { Uint8 no, at, val ; } sto_val[] = {
	{ 0x02, R_STOP, 10 }, { 0x05, R_STOP, 10 },	/* standing HP and HK; was 12 */
	{ 0x0e, R_STOP, 10 }, { 0x11, R_STOP, 10 },	/* jumping HP and HK; was 11, 12 */
	{ 0x30, R_DAMAGE, 6 }, { 0x31, R_DAMAGE, 7 }, { 0x32, R_DAMAGE, 8 },	/* Typhoon: 5, 6, 7 */
	{ 0x5b, R_DAMAGE, 6 },	/* Double Typhoon: 5 */
} ;

static const struct { Uint8 group, no, startup, recovery ; } sto_time[] = {
	{ 7, 1, 6, 9 },		/* standing MP */
	{ 8, 1, 0, 7 },		/* standing MK */
	{ 9, 0, 3, 5 }, { 9, 1, 5, 0 },		/* crouching LP, MP */
	{ 10, 0, 3, 4 }, { 10, 1, 6, 0 }, { 10, 2, 0, 8 },	/* crouching LK, MK, HK */
} ;

static void sto_set( PLAYER_WORK *pl_w )
{
	Uint8 *top = ( Uint8 * )pl_w->char_adrs ;
	Uint32 *dir = ( Uint32 * )( top + pl_w->char_ofs ), *tbl ;
	unsigned i ;

	if( !mod_ultimate( PL_STORM ) ) return ;
	for( i = 0 ; i < sizeof( sto_val ) / sizeof( sto_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[sto_val[i].no] )[sto_val[i].at] = sto_val[i].val ;
	for( i = 0 ; i < sizeof( sto_time ) / sizeof( sto_time[0] ) ; i ++ ){
		tbl = ( Uint32 * )( top + dir[sto_time[i].group] ) ;
		box_retime( pl_w, top + tbl[sto_time[i].no], sto_time[i].startup, sto_time[i].recovery ) ;
	}
}

/*==============================================================*/
/*			Sabretooth. The numbers of X-Men vs. Street			*/
/*			Fighter where they are better, and its quicker		*/
/*			ground normals. Air normals and the launcher keep	*/
/*			this game's knockback								*/
/*==============================================================*/
static const struct { Uint8 no, at, val ; } sab_val[] = {
	{ 0x00, R_DAMAGE, 5 }, { 0x19, R_DAMAGE, 5 },	/* standing LP, both hits: 3, 2 */
	{ 0x01, R_DAMAGE, 10 },	/* standing MP: 7 */
	{ 0x1a, R_DAMAGE, 7 },	/* standing HP's second hit: 4 */
	{ 0x03, R_DAMAGE, 5 }, { 0x04, R_DAMAGE, 10 }, { 0x05, R_DAMAGE, 14 },	/* standing LK, MK, HK: 4, 7, 13 */
	{ 0x06, R_DAMAGE, 5 }, { 0x07, R_DAMAGE, 10 }, { 0x08, R_DAMAGE, 14 }, { 0x0a, R_DAMAGE, 8 },	/* crouching LP, MP, HP, MK: 4, 7, 12, 7 */
	{ 0x12, R_DAMAGE, 14 },	/* the launcher: 13 */
	{ 0x01, R_STOP, 10 }, { 0x02, R_STOP, 10 }, { 0x04, R_STOP, 10 }, { 0x05, R_STOP, 10 }, { 0x07, R_STOP, 10 },
	{ 0x08, R_STOP, 10 }, { 0x0a, R_STOP, 10 }, { 0x0b, R_STOP, 10 }, { 0x0e, R_STOP, 10 }, { 0x11, R_STOP, 10 }, { 0x1a, R_STOP, 10 },	/* 11, 12 */
	{ 0x02, R_GUARD_TIME, 18 }, { 0x0e, R_GUARD_TIME, 18 },	/* the HPs' block stun */
	{ 0x03, R_POWER, 2 }, { 0x04, R_POWER, 3 }, { 0x05, R_POWER, 4 },	/* standing kicks' knockback: 4, 4, 8 */
	{ 0x20, R_DAMAGE, 15 }, { 0x21, R_DAMAGE, 24 },	/* ground throw's toss (24 with the three slams) and air throw: 7, 16 */
	{ 0x30, R_DAMAGE, 20 }, { 0x31, R_DAMAGE, 20 },	/* Berserker Claw: 16, 18 */
	{ 0x34, R_DAMAGE, 28 },	/* Wild Fang's catch: 15 */
	{ 0x35, R_DAMAGE, 12 }, { 0x36, R_DAMAGE, 12 }, { 0x37, R_DAMAGE, 12 },	/* Berserker Claw X's rushes: 8 */
	{ 0x41, R_DAMAGE, 20 },	/* Weapon X Rush's last blow: 15 */
} ;

static const struct { Uint8 group, no, startup, recovery ; } sab_time[] = {
	{ 8, 1, 7, 16 }, { 8, 2, 8, 22 },	/* standing MK, HK */
	{ 9, 1, 8, 0 }, { 9, 2, 7, 0 },		/* crouching MP, HP */
	{ 10, 0, 0, 10 }, { 10, 1, 7, 17 },	/* crouching LK, MK */
} ;

static void sab_set( PLAYER_WORK *pl_w )
{
	Uint8 *row ;
	unsigned i ;

	if( !mod_ultimate( PL_SABRETOOTH ) ) return ;
	for( i = 0 ; i < sizeof( sab_val ) / sizeof( sab_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[sab_val[i].no] )[sab_val[i].at] = sab_val[i].val ;
	/* the medium Berserker Claw's row: the light's, its hit stop and push between the light's and heavy's */
	row = ( Uint8 * )&pl_w->hit_data_tbl[pl2b_at_berserk_m] ;
	memcpy( row, &pl_w->hit_data_tbl[0x30], 28 ) ;
	row[R_STOP] = 13 ;
	row[R_POWER] = 9 ;
	for( i = 0 ; i < sizeof( sab_time ) / sizeof( sab_time[0] ) ; i ++ ) box_retime( pl_w, armor_frame( pl_w, sab_time[i].group, sab_time[i].no ), sab_time[i].startup, sab_time[i].recovery ) ;
}

/*==============================================================*/
/*			Magneto. The numbers of X-Men vs. Street Fighter	*/
/*			where they are better; his moves are in s_pl2c.c	*/
/*==============================================================*/
static const struct { Uint8 no, at, val ; } mag_val[] = {
	{ 0x01, R_DAMAGE, 11 }, { 0x07, R_DAMAGE, 11 },	/* standing and crouching MP (and MP's small shot): 7 */
	{ 0x04, R_DAMAGE, 11 }, { 0x0a, R_DAMAGE, 11 },	/* standing and crouching MK: 7 */
	{ 0x02, R_DAMAGE, 14 }, { 0x08, R_DAMAGE, 14 },	/* standing and crouching HP: 13 */
	{ 0x05, R_DAMAGE, 10 }, { pl2c_at_stand_hk_2, R_DAMAGE, 8 },	/* standing HK, each hit: 9, 4 */
	{ 0x22, R_DAMAGE, 24 }, { 0x23, R_DAMAGE, 22 }, { 0x24, R_DAMAGE, 24 },	/* the kick throw, by the stick: 16 */
	{ pl2c_at_grav_free, R_DAMAGE, 10 },	/* Hyper Grav's release: 8 */
	{ 0x3c, R_DAMAGE, 18 },	/* the Forcefield's strike: 16 */
	{ 0x30, R_DAMAGE, 18 }, { 0x31, R_DAMAGE, 20 }, { 0x32, R_DAMAGE, 22 },	/* EM Disruptor: 14, 16, 18 */
	{ 0x36, R_DAMAGE, 16 }, { 0x37, R_DAMAGE, 17 }, { 0x38, R_DAMAGE, 18 },	/* Magnetic Blast: 14 each */
	{ pl2c_at_shock, R_DAMAGE, 9 },	/* Magnetic Shockwave: 7 */
	{ pl2c_at_tempest, R_DAMAGE, 6 },	/* Magnetic Tempest's every fourth spark: 3, the others 6 */
} ;

static const struct { Uint8 group, no, startup, recovery ; } mag_time[] = {
	{ 8, 1, 0, 14 },		/* standing MK */
	{ 10, 1, 0, 15 },		/* crouching MK */
} ;

static void mag_set( PLAYER_WORK *pl_w )
{
	Uint8 *top = ( Uint8 * )pl_w->char_adrs ;
	Uint32 *dir = ( Uint32 * )( top + pl_w->char_ofs ), *tbl ;
	unsigned i ;

	if( !mod_ultimate( PL_MAGNETO ) ) return ;
	for( i = 0 ; i < sizeof( mag_val ) / sizeof( mag_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[mag_val[i].no] )[mag_val[i].at] = mag_val[i].val ;
	for( i = 0 ; i < sizeof( mag_time ) / sizeof( mag_time[0] ) ; i ++ ){
		tbl = ( Uint32 * )( top + dir[mag_time[i].group] ) ;
		box_retime( pl_w, top + tbl[mag_time[i].no], mag_time[i].startup, mag_time[i].recovery ) ;
	}
}

/*==============================================================*/
/*			Juggernaut. X-Men vs. Street Fighter's numbers where	*/
/*			they are better, its command grab, and its medium		*/
/*			specials, which this game still has most of. His moves	*/
/*			are in s_pl29.c										*/
/*==============================================================*/
static const struct { Uint8 no, at, val ; } jug_val[] = {
	{ 0x00, R_DAMAGE, 10 }, { 0x03, R_DAMAGE, 10 }, { 0x06, R_DAMAGE, 10 },	/* light punches and standing LK: 7 */
	{ 0x09, R_DAMAGE, 8 },	/* crouching LK: 7 */
	{ 0x01, R_DAMAGE, 12 }, { 0x04, R_DAMAGE, 12 },	/* standing MP and MK: 10 */
	{ 0x02, R_DAMAGE, 18 }, { 0x05, R_DAMAGE, 18 },	/* standing HP and HK: 17 */
	{ pl29_at_crouch_mp_2, R_DAMAGE, 7 },	/* 3 */
	{ pl29_at_throw_k, R_DAMAGE, 20 },	/* 16 */
	{ pl29_at_throw_p_hit, R_DAMAGE, 7 },	/* 3, twice */
	{ pl29_at_air_throw, R_DAMAGE, 18 },	/* 16 */
	{ pl29_at_quake, R_DAMAGE, 12 }, { 0x37, R_DAMAGE, 5 },	/* Earthquake Punch 8, its heavy rocks 4 */
} ;

#define JUG_FB		160		/* frame boxes, his and the two added */
#define JUG_GRAB_BOX	223		/* a free box of hit_box_tbl */
static Uint32 jug_group[8][7] ;
static Uint8 jug_buff[8][( 3 + 3 + 16 ) * 20 + 5 * 4] __attribute__(( aligned( 4 ) )) ;
static FRAME_BOX jug_fb[8][JUG_FB] ;

/* a frame as fr, with another drawing, length and box */
#define JUG_GRUNT	4			/* cg_se: one of his attack voices */
#define JUG_SWING	( 0x80 + SE_SWING_H )

static Uint8 *jug_frame( Uint8 *to, const Uint8 *fr, int ctr, int spr, int box )
{
	memcpy( to, fr, 20 ) ;
	to[0] = to[1] = 0 ;
	to[2] = ( Uint8 )ctr ;
	to[3] = 0 ;
	to[12] = 0 ;	/* no sound asked for (cg_se) */
	*( Sint32 * )( to + 4 ) = spr ;
	*( Uint16 * )( to + 16 ) = 0 ;
	*( Uint16 * )( to + 18 ) = ( Uint16 )box ;
	return to + 20 ;
}

static Uint8 *jug_end( Uint8 *to, const Uint8 *top, const Uint8 *back )
{
	to[-20 + 3] = 0x80 ;
	*( Uint32 * )to = ( Uint32 )( back - top ) ;
	return to + 4 ;
}

/* where he holds each character through the grab. Those who weren't in the older game have no places for it here:
   each takes those of the one whose place in his throws is nearest */
static void jug_grips( PLAYER_WORK *pl_w )
{
	static const Uint8 need[] = { 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x1e, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4a, 0x4b, 0x4c, 0x4d, 0x4e, 0x4f } ;
	CATCH_POS *a, *b ;
	int v, d, best, far, dx, dy ;
	unsigned i ;

	for( v = 0 ; v < 59 ; v ++ ){
		for( i = 0 ; i < sizeof( need ) ; i ++ ){
			a = &pl_w->catch_pos_tbl[v][need[i]] ;
			if( a->x || a->y || a->no ) continue ;
			best = -1 ;
			far = 0x7fffffff ;
			for( d = 0 ; d < 59 ; d ++ ){
				b = &pl_w->catch_pos_tbl[d][need[i]] ;
				if( d == v || !( b->x || b->y || b->no ) || !pl_w->catch_pos_tbl[d][0x47].x || !pl_w->catch_pos_tbl[d][0x1b].x ) continue ;
				dx = pl_w->catch_pos_tbl[d][0x44].x - pl_w->catch_pos_tbl[v][0x44].x ;
				dy = pl_w->catch_pos_tbl[d][0x44].y - pl_w->catch_pos_tbl[v][0x44].y ;
				if( dx * dx + dy * dy < far ){
					far = dx * dx + dy * dy ;
					best = d ;
				}
			}
			if( best >= 0 ) *a = pl_w->catch_pos_tbl[best][need[i]] ;
		}
	}
}

static void jug_set( PLAYER_WORK *pl_w, int no )
{
	Uint8 *top = ( Uint8 * )pl_w->char_adrs ;
	Uint8 *to = jug_buff[no & 7], *start, *fr, *tmpl ;
	Uint32 *group = jug_group[no & 7] ;
	Uint32 *dir = ( Uint32 * )( top + pl_w->char_ofs ) ;
	Uint32 *cat = ( Uint32 * )( top + dir[Char_Catch] ) ;
	Uint32 *sp = ( Uint32 * )( top + dir[Char_Special] ) ;
	static const Uint8 quake_m[7] = { 3, 10, 2, 3, 4, 2, 2 }, punch_m[5] = { 1, 8, 2, 1, 7 } ;
	static const int crack[3] = { 246, PL29_SPR_CRACK_M, PL29_SPR_CRACK_W } ;
	HIT_BOX grab = { -18, 49, -59, 61 } ;	/* that game's */
	FRAME_BOX *fb ;
	Uint8 *row ;
	int i, stand, boxes ;

	if( !mod_ultimate( PL_JUGGERNAUT ) ) return ;

	/* the frame boxes, with the grab's throw box, and crouching HP's last body with its attack box kept out */
	boxes = ( int )( ( FRAME_BOX * )pl_w->hit_box_tbl - pl_w->frame_box_tbl ) ;
	if( boxes <= 0 || boxes > JUG_FB - 2 ) return ;
	stand = *( Uint16 * )( top + ( ( Uint32 * )( top + dir[Char_Stand] ) )[0] + 18 ) ;
	fr = top + ( ( Uint32 * )( top + dir[Char_Crouch_P] ) )[2] ;
	fb = jug_fb[no & 7] ;
	memcpy( fb, pl_w->frame_box_tbl, boxes * sizeof( FRAME_BOX ) ) ;
	fb[boxes] = fb[stand] ;
	fb[boxes].atck_box = 0 ;
	fb[boxes].atck_box2 = ( Sint16 )( 0x8000 | JUG_GRAB_BOX ) ;
	fb[boxes + 1] = fb[*( Uint16 * )( fr + 6 * 20 + 18 )] ;
	fb[boxes + 1].atck_box = fb[*( Uint16 * )( fr + 5 * 20 + 18 )].atck_box ;
	pl_w->hit_box_tbl[JUG_GRAB_BOX] = grab ;
	pl_w->frame_box_tbl = fb ;
	*( Uint16 * )( fr + 6 * 20 + 18 ) = ( Uint16 )( boxes + 1 ) ;

	/* Char_Catch with the grab's miss and the cracks after the throws */
	memcpy( group, cat, 3 * 4 ) ;
	tmpl = top + cat[0] ;
	start = to ;
	to = jug_frame( to, tmpl, 2, PL29_SPR_HAND, stand ) ;
	to = jug_frame( to, tmpl, 12, PL29_SPR_HAND, boxes ) ;
	to[-20 + 1] = 1 ;	/* cg_type: the hand can catch */
	to[-40 + 12] = JUG_GRUNT ;
	to[-20 + 12] = JUG_SWING ;
	to = jug_frame( to, tmpl, 8, 209, stand ) ;
	to = jug_end( to, top, start ) ;
	group[pl29_ch_grab_miss] = ( Uint32 )( start - top ) ;
	for( i = 0 ; i < 3 ; i ++ ){
		start = to ;
		to = jug_frame( to, tmpl, 96, crack[i], 0 ) ;
		to = jug_end( to, top, start ) ;
		group[pl29_ch_crack + i] = ( Uint32 )( start - top ) ;
	}
	dir[Char_Catch] = ( Uint32 )( ( Uint8 * )group - top ) ;

	/* the hit, as that game plays it: the victim is up in his fist from the first frame. The drawing of its laugh
	   is in place of this game's 21 */
	{
		const Uint8 *hit = top + sp[pl29_ch_grab_hit] ;

		start = to ;
		memcpy( to, hit, 38 * 20 ) ;
		to[12] = 23 ;	/* the laugh, this game's voice 23 */
		/* swings as he turns, lifts his fists, leaps and swings up; a grunt with the last */
		to[12 * 20 + 12] = to[18 * 20 + 12] = to[25 * 20 + 12] = to[27 * 20 + 12] = to[32 * 20 + 12] = JUG_SWING ;
		to[34 * 20 + 12] = JUG_GRUNT ;
		for( i = 0 ; i < 12 ; i ++ )
			if( *( Sint32 * )( to + i * 20 + 4 ) == 21 ) *( Sint32 * )( to + i * 20 + 4 ) = 218 ;
		to = jug_end( to + 38 * 20, top, start ) ;
		sp[pl29_ch_grab_hit] = ( Uint32 )( start - top ) ;
	}

	/* the medium Earthquake and the start of the medium Punch: animations nothing plays, at that game's lengths; its
	   end is the heavy's, cut to that game's 57 frames */
	for( i = 0 ; i < 7 ; i ++ ) ( top + sp[1] )[i * 20 + 2] = quake_m[i] ;
	for( i = 0 ; i < 5 ; i ++ ) ( top + sp[6] )[i * 20 + 2] = punch_m[i] ;
	start = to ;
	fr = top + sp[10] ;
	memcpy( to, fr, 13 * 20 ) ;
	to += 13 * 20 ;
	memcpy( to, fr + 15 * 20, 3 * 20 ) ;
	to[2] = 8 ;
	to[20 + 2] = 6 ;
	to[40 + 2] = 4 ;
	to += 3 * 20 ;
	to = jug_end( to, top, start ) ;
	sp[9] = ( Uint32 )( start - top ) ;

	/* throws: that game's lengths */
	( top + cat[0] )[6 * 20 + 2] = 8 ;	/* 38 */
	( top + cat[1] )[10 * 20 + 2] = 3 ;	/* 22 */

	jug_grips( pl_w ) ;

	for( i = 0 ; i < ( int )( sizeof( jug_val ) / sizeof( jug_val[0] ) ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[jug_val[i].no] )[jug_val[i].at] = jug_val[i].val ;
	/* that game's hit stop on his normals */
	for( i = 0 ; i <= pl29_at_crouch_mp_2 ; i ++ ){
		row = ( Uint8 * )&pl_w->hit_data_tbl[i] ;
		if( ( i < 0x13 || i == pl29_at_crouch_mp_2 ) && row[R_STOP] > 10 ) row[R_STOP] = 10 ;
	}
	/* the medium rows: the rocks do 4, and the punch is the heavy's doing 24 */
	sfa_row( pl_w, 0x36, 0x35, 4 ) ;
	sfa_row( pl_w, pl29_at_punch_m, 0x32, 24 ) ;
	sfa3_sprite( PL29_SPR_HAND, pl_w->spr_adrs ) ;	/* the grab's drawings are read now, not in the fight */
}

/*==============================================================*/
/*			Cammy. X-Men vs. Street Fighter's numbers where		*/
/*			they are better and its medium specials' rows,		*/
/*			which this game left empty. Her moves are in		*/
/*			s_pl24.c											*/
/*==============================================================*/
static const struct { Uint8 no, at, val ; } cam_val[] = {
	{ 0x20, R_DAMAGE, 22 }, { 0x21, R_DAMAGE, 22 }, { 0x22, R_DAMAGE, 22 },	/* throws: 16 to 18 */
	{ 0x23, R_DAMAGE, 22 }, { 0x24, R_DAMAGE, 22 }, { 0x25, R_DAMAGE, 22 },
	{ 0x32, R_DAMAGE, 22 },	/* HK Cannon Spike: 20 */
	{ 0x33, R_DAMAGE, 16 }, { 0x35, R_DAMAGE, 20 },	/* Spiral Arrow: 14, 16 */
	{ 0x36, R_DAMAGE, 10 }, { 0x38, R_DAMAGE, 12 },	/* Axle Spin Knuckle: 7, 8 */
	{ 0x39, R_DAMAGE, 8 }, { 0x3b, R_DAMAGE, 10 },	/* and its second hit */
	{ 0x3d, R_DAMAGE, 16 }, { 0x3f, R_DAMAGE, 18 },	/* Hooligan's slide: 12, 14 */
	{ 0x43, R_DAMAGE, 16 }, { 0x45, R_DAMAGE, 20 },	/* Cannon Drill: 14, 16 */
	{ 0x47, R_DAMAGE, 22 }, { 0x49, R_DAMAGE, 22 },	/* Cannon Strike: 14, 16 */
	{ 0x40, R_DAMAGE, 8 }, { 0x41, R_DAMAGE, 7 },	/* Spin Drive Smasher: 4, 6 */
} ;

static const struct { Uint8 group, no, startup, recovery ; } cam_time[] = {
	{ Char_Stand_K, 0, 3, 4 },		/* standing LK */
	{ Char_Stand_K, 2, 7, 25 },		/* standing HK */
	{ Char_Crouch_P, 0, 3, 4 },		/* crouching punches */
	{ Char_Crouch_P, 1, 5, 8 },
	{ Char_Crouch_P, 2, 0, 20 },
	{ Char_Crouch_K, 0, 3, 4 },		/* crouching kicks */
	{ Char_Crouch_K, 1, 5, 8 },
	{ Char_Crouch_K, 2, 8, 0 },
} ;

static void cam_set( PLAYER_WORK *pl_w )
{
	unsigned i ;

	if( !mod_ultimate( PL_CAMMY ) ) return ;
	for( i = 0 ; i < sizeof( cam_val ) / sizeof( cam_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[cam_val[i].no] )[cam_val[i].at] = cam_val[i].val ;
	for( i = 0 ; i < sizeof( cam_time ) / sizeof( cam_time[0] ) ; i ++ ) box_retime( pl_w, armor_frame( pl_w, cam_time[i].group, cam_time[i].no ), cam_time[i].startup, cam_time[i].recovery ) ;
	/* the medium rows: the heavy's with the medium's damage */
	sfa_row( pl_w, 0x31, 0x32, 20 ) ;	/* Cannon Spike */
	sfa_row( pl_w, 0x34, 0x35, 18 ) ;	/* Spiral Arrow */
	sfa_row( pl_w, 0x37, 0x38, 11 ) ;	/* Axle Spin Knuckle, both hits */
	sfa_row( pl_w, 0x3a, 0x3b, 9 ) ;
	sfa_row( pl_w, 0x3e, 0x3f, 17 ) ;	/* Hooligan's slide */
	sfa_row( pl_w, 0x44, 0x45, 18 ) ;	/* Cannon Drill */
	sfa_row( pl_w, 0x48, 0x49, 22 ) ;	/* Cannon Strike */
	sfa_row( pl_w, 0x27, pl24_at_revenge_spike, 15 ) ;	/* Cannon Revenge's spike */
}

/*==============================================================*/
/*			Psylocke. Marvel Super Heroes' start-up where it	*/
/*			is quicker and its damage on specials and supers;	*/
/*			normals keep this game's damage. Her moves are in	*/
/*			s_pl08.c											*/
/*==============================================================*/
static const struct { Uint8 no, at, val ; } psy_val[] = {
	{ 0x3b, R_DAMAGE, 16 }, { 0x3c, R_DAMAGE, 16 }, { 0x3d, R_DAMAGE, 16 }, { 0x3e, R_DAMAGE, 16 }, { 0x3f, R_DAMAGE, 16 },	/* Psy-Blast: 14 */
	{ 0x40, R_DAMAGE, 10 }, { 0x42, R_DAMAGE, 10 }, { 0x44, R_DAMAGE, 10 }, { 0x45, R_DAMAGE, 10 },	/* Psy-Blade: 7 */
	{ 0x32, R_DAMAGE, 7 }, { 0x33, R_DAMAGE, 7 }, { 0x34, R_DAMAGE, 7 }, { 0x35, R_DAMAGE, 7 },	/* Psy-Thrust: 5 */
	{ 0x36, R_DAMAGE, 7 }, { 0x37, R_DAMAGE, 7 }, { 0x38, R_DAMAGE, 7 }, { 0x39, R_DAMAGE, 7 },
	{ 0x30, R_DAMAGE, 7 }, { 0x58, R_DAMAGE, 7 },	/* Kocho-Gakure's blades: 4 */
	{ 0x4e, R_DAMAGE, 6 },	/* Psy-Maelstrom's repeated hits: 2 */
} ;

static const struct { Uint8 group, no, startup, recovery ; } psy_time[] = {
	{ 7, 0, 3, 0 },		/* standing LP */
	{ 8, 0, 2, 0 }, { 8, 1, 4, 0 }, { 8, 2, 6, 0 },	/* standing LK, MK, HK */
	{ 9, 0, 3, 0 }, { 9, 1, 5, 0 },		/* crouching LP, MP */
} ;

static void psy_set( PLAYER_WORK *pl_w )
{
	Uint8 *top = ( Uint8 * )pl_w->char_adrs ;
	Uint32 *dir = ( Uint32 * )( top + pl_w->char_ofs ), *tbl ;
	unsigned i ;

	if( !mod_ultimate( PL_PSYLOCKE ) ) return ;
	for( i = 0 ; i < sizeof( psy_val ) / sizeof( psy_val[0] ) ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[psy_val[i].no] )[psy_val[i].at] = psy_val[i].val ;
	for( i = 0 ; i < sizeof( psy_time ) / sizeof( psy_time[0] ) ; i ++ ){
		tbl = ( Uint32 * )( top + dir[psy_time[i].group] ) ;
		box_retime( pl_w, top + tbl[psy_time[i].no], psy_time[i].startup, psy_time[i].recovery ) ;
	}
}

/*==============================================================*/
/*			Doctor Doom. Marvel Super Heroes's quicker ground	*/
/*			normals, by frames to the first hit and after the	*/
/*			last. Damage stays this game's; his MP and MK		*/
/*			throws are in s_pl0f.c								*/
/*==============================================================*/
static const struct { Uint8 group, no, startup, recovery ; } doom_time[] = {
	{ 7, 0, 3, 0 }, { 7, 1, 5, 0 }, { 7, 2, 7, 20 },		/* standing LP, MP, HP */
	{ 8, 0, 0, 8 }, { 8, 1, 5, 20 }, { 8, 2, 11, 0 },		/* standing LK, MK, HK */
	{ 9, 0, 3, 6 }, { 9, 1, 3, 6 }, { 9, 2, 0, 22 },		/* crouching LP, MP, HP */
	{ 10, 0, 3, 9 }, { 10, 1, 3, 9 }, { 10, 2, 7, 0 },		/* crouching LK, MK, HK */
	{ Char_Special, 3, 15, 42 },		/* Photon Shot on the ground */
} ;

static void doom_set( PLAYER_WORK *pl_w )
{
	unsigned i ;

	if( !mod_ultimate( PL_DOOM ) ) return ;
	for( i = 0 ; i < sizeof( doom_time ) / sizeof( doom_time[0] ) ; i ++ ) box_retime( pl_w, armor_frame( pl_w, doom_time[i].group, doom_time[i].no ), doom_time[i].startup, doom_time[i].recovery ) ;
}

/*==============================================================*/
/*			Thanos. The three heavy normals and the Time Gem's	*/
/*			ring of Marvel Super Heroes that this game left		*/
/*			out, with that game's lengths and boxes (its		*/
/*			drawings are sfa3_spr.c's), and its quicker ground	*/
/*			normals. The moves are in s_pl36.c and shl36_05.c	*/
/*==============================================================*/
#define THA_FB	200		/* at most, his own frame_box_tbl and the sets after it */
#define THA_HB	200		/* free places in his hit_box_tbl */
#define THA_CNT	15		/* the animations Char_Special has here */
#define THA_FRAMES	120
#define THA_END	0x40	/* atck: past the last frame that can hit */

/* that game's boxes: x, width, y, height */
static const HIT_BOX tha_pool[] = {
	{ -15, 49, -111, 16 }, { -18, 57, -70, 35 }, { -8, 45, -19, 20 },		/* 1 the rock pillar's body */
	{ -40, 47, -106, 16 }, { -48, 63, -66, 27 }, { -21, 61, -20, 20 },		/* 4 leaning into it */
	{ -81, 45, -50, 50 }, { -52, 50, -132, 24 },							/* 7 the pillar */
	{ -16, 61, -48, 53 }, { -33, 48, -97, 25 },								/* 9 the wave of rock's body */
	{ -54, 30, -45, 50 }, { -121, 17, -48, 56 }, { -149, 16, -51, 53 },		/* 11 the wave, as it goes out */
	{ -211, 20, -48, 55 }, { -251, 20, -34, 40 },
	{ 9, 15, -144, 15 }, { 9, 23, -101, 35 }, { 10, 24, -39, 31 },			/* 16 the wave of fire's body */
	{ -28, 43, -93, 17 }, { -28, 44, -59, 26 }, { -25, 48, -14, 20 },		/* 19 */
	{ 0, 26, 6, 21 }, { -9, 23, -28, 29 }, { -43, 32, -59, 61 },			/* 22 the boulder, a flame, the ring */
} ;

/* the frames' boxes, from the pool: the attack's and three of the body's */
enum { TB_NONE, TB_PIL, TB_PIL_A1, TB_PIL_A2, TB_PIL_LEAN, TB_WAVE, TB_WAVE_BACK, TB_WAVE_A1, TB_WAVE_A2, TB_WAVE_A3, TB_WAVE_A4, TB_WAVE_A5,
	TB_FIRE_UP, TB_FIRE_DOWN, TB_ROCK, TB_FLAME, TB_RING, TB_ALL } ;
static const Uint8 tha_boxes[TB_ALL][4] = {
	{ 0, 0, 0, 0 },
	{ 0, 1, 2, 3 }, { 7, 1, 2, 3 }, { 8, 1, 2, 3 }, { 0, 4, 5, 6 },
	{ 0, 9, 0, 0 }, { 0, 10, 9, 0 }, { 11, 10, 9, 0 }, { 12, 10, 9, 0 }, { 13, 10, 9, 0 }, { 14, 10, 9, 0 }, { 15, 10, 9, 0 },
	{ 0, 16, 17, 18 }, { 0, 19, 20, 21 },
	{ 22, 22, 0, 0 }, { 23, 0, 0, 0 }, { 24, 24, 0, 0 },
} ;

typedef struct {
	Uint8 spr, ctr, box, atck, prm, type, se ;
} THA_FRAME ;

#define THA_GRUNT	5
#define THA_SWING	( 0x80 + SE_SWING_H )
/* each frame: drawing (from the animation's first), length, boxes, attack flag, cg_prm, cg_type, sound */
static const THA_FRAME tha_pillar[] = {
	{ 0, 10, TB_PIL, ATK, 0, 0, THA_SWING }, { 1, 4, TB_PIL, ATK, PL36_ROCK_SE }, { 2, 4, TB_PIL_A1, ATK }, { 3, 5, TB_PIL_A2, ATK }, { 4, 4, TB_PIL_A2, ATK },
	{ 5, 3, TB_PIL, ATK }, { 6, 5, TB_PIL_LEAN, ATK, 0, PL36_ROCK_SHOT, THA_GRUNT }, { 7, 5, TB_PIL_LEAN, ATK }, { 6, 5, TB_PIL_LEAN, ATK }, { 7, 5, TB_PIL_LEAN, ATK },
	{ 6, 5, TB_PIL_LEAN, ATK }, { 7, 5, TB_PIL_LEAN, ATK }, { 8, 5, TB_PIL, ATK },
} ;
static const THA_FRAME tha_wave[] = {
	{ 0, 10, TB_WAVE, ATK, 0, 0, THA_SWING }, { 1, 2, TB_WAVE, ATK }, { 2, 6, TB_WAVE_A1, ATK, PL36_ROCK_SE, 0, THA_GRUNT }, { 3, 6, TB_WAVE_A2, ATK, 0, PL36_ROCK_HIT },
	{ 4, 6, TB_WAVE_A3, ATK, 0, PL36_ROCK_HIT }, { 5, 4, TB_WAVE_A4, ATK, 0, PL36_ROCK_HIT }, { 6, 2, TB_WAVE_BACK, ATK },
	{ 7, 6, TB_WAVE_A5, ATK, 0, PL36_ROCK_HIT }, { 8, 3, TB_WAVE_BACK, THA_END }, { 9, 3, TB_WAVE_BACK, THA_END }, { 10, 3, TB_WAVE, THA_END },
	{ 11, 3, TB_WAVE, THA_END }, { 12, 3, TB_WAVE, THA_END }, { 13, 2, TB_WAVE, THA_END }, { 14, 4, TB_WAVE, THA_END },
} ;
static const THA_FRAME tha_fire[] = {
	{ 0, 2, TB_FIRE_UP, ATK, 0, 0, THA_SWING }, { 1, 10, TB_FIRE_UP, ATK }, { 2, 3, TB_FIRE_DOWN, ATK, 0, PL36_ROCK_SHOT, THA_GRUNT }, { 3, 3, TB_FIRE_DOWN, ATK },
	{ 4, 3, TB_FIRE_DOWN, THA_END }, { 3, 3, TB_FIRE_DOWN, THA_END }, { 4, 3, TB_FIRE_DOWN, THA_END }, { 3, 2, TB_FIRE_DOWN, THA_END }, { 4, 8, TB_FIRE_DOWN, THA_END },
	{ 5, 2, TB_FIRE_DOWN, THA_END },
} ;
static const THA_FRAME tha_boulder[] = {
	{ 0, 4, TB_ROCK, ATK }, { 1, 4, TB_ROCK, ATK }, { 2, 4, TB_ROCK, ATK }, { 3, 4, TB_ROCK, ATK }, { 4, 4, TB_ROCK, ATK }, { 5, 4, TB_ROCK, ATK }, { 6, 4, TB_ROCK, ATK }, { 7, 4, TB_ROCK, ATK },
} ;
static const THA_FRAME tha_flame[] = {
	{ 0, 1, TB_NONE, ATK }, { 1, 1, TB_NONE, ATK }, { 2, 3, TB_FLAME, ATK, PL36_ROCK_SE }, { 3, 8, TB_NONE, ATK, 0, PL36_ROCK_SHOT }, { 4, 6, TB_NONE, ATK }, { 5, 4, TB_NONE, ATK },
} ;
static const THA_FRAME tha_ring[] = {
	{ 0, 2, TB_NONE, ATK }, { 1, 2, TB_RING, ATK }, { 2, 2, TB_RING, ATK }, { 3, 2, TB_RING, ATK }, { 4, 2, TB_RING, ATK }, { 5, 2, TB_RING, ATK }, { 6, 2, TB_RING, ATK },
	{ 7, 2, TB_RING, ATK }, { 8, 2, TB_RING, ATK }, { 9, 2, TB_RING, ATK }, { 10, 2, TB_RING, ATK }, { 11, 2, TB_RING, ATK }, { 12, 2, TB_RING, ATK }, { 13, 2, TB_RING, ATK },
} ;
static const THA_FRAME tha_ring_far[] = {
	{ 0, 2, TB_NONE, ATK }, { 1, 2, TB_NONE, ATK }, { 2, 2, TB_NONE, ATK }, { 3, 2, TB_NONE, ATK }, { 4, 2, TB_NONE, ATK }, { 5, 2, TB_NONE, ATK }, { 6, 2, TB_NONE, ATK },
	{ 7, 2, TB_NONE, ATK }, { 8, 2, TB_NONE, ATK },
} ;
static const THA_FRAME tha_ring_end[] = { { 14, 4, TB_NONE, ATK }, { 15, 4, TB_NONE, ATK } } ;

/* in the order of PL36_CH_ROCK on; loop: the frame it goes on from after the last */
#define THA( f, spr, loop )	{ f, sizeof( f ) / sizeof( f[0] ), loop, spr }
static const struct { const THA_FRAME *f ; Uint8 cnt, loop ; Uint16 spr ; } tha_anim[] = {
	THA( tha_pillar, PL36_SPR_PILLAR, 12 ), THA( tha_wave, PL36_SPR_WAVE, 14 ), THA( tha_fire, PL36_SPR_FIRE, 9 ),
	THA( tha_boulder, PL36_SPR_BOULDER, 0 ), THA( tha_flame, PL36_SPR_FLAME, 5 ),
	THA( tha_ring, PL36_SPR_RING, 8 ), THA( tha_ring_far, PL36_SPR_RING, 8 ), THA( tha_ring_end, PL36_SPR_RING, 1 ),
} ;
#define THA_ANIMS	( ( int )( sizeof( tha_anim ) / sizeof( tha_anim[0] ) ) )

/* that game's rows, in this game's form; they are special moves here, so they do chip damage */
static const struct { Uint8 no, row[28] ; } tha_rows[] = {
	{ pl36_at_pillar, { 16, 0x00, 0x10, 0x20, 1, 10, 0x10, 0, 0x1a, 10, 0x80, 2, 0x0c, 0x0b, 0, 50, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0 } },
	{ pl36_at_rock_wave, { 7, 0x80, 0x10, 0xb0, 1, 6, 0x10, 0, 28, 8, 0x80, 2, 0x0c, 0x07, 8, 50, 0, 0, 0, 1, 0, 0, 0, 0, 0, 1, 0, 0 } },
	{ pl36_at_flame, { 10, 0x80, 0x10, 0xa2, 1, 10, 0x10, 0, 24, 12, 0x70, 2, 0x0c, 0x0b, 0, 50, 0, 0, 0, 1, 0, 0, 0, 0, 0, 4, 0, 0 } },
} ;

static const struct { Uint8 group, no, startup, recovery ; } tha_time[] = {
	{ Char_Stand_P, 1, 9, 0 },		/* standing MP: 11 */
	{ Char_Stand_P, 2, 15, 0 },		/* standing HP: 18 */
	{ Char_Stand_K, 0, 0, 10 },		/* standing LK's recovery: 12 */
	{ Char_Crouch_P, 0, 0, 8 },		/* crouching LP's: 15 */
	{ Char_Crouch_P, 1, 7, 0 },		/* crouching MP: 8 */
	{ Char_Crouch_K, 0, 0, 8 },		/* crouching LK's: 12 */
	{ Char_Crouch_K, 1, 0, 16 },	/* crouching MK's: 17 */
} ;

static FRAME_BOX tha_fb[8][THA_FB] ;
static Uint32 tha_group[8][THA_CNT + 8] ;
static Uint8 tha_buff[8][THA_FRAMES * 20 + 8 * 4] __attribute__(( aligned( 4 ) )) ;

static void tha_set( PLAYER_WORK *pl_w, int no )
{
	Uint8 *top = ( Uint8 * )pl_w->char_adrs, *to = tha_buff[no & 7], *tmpl, *first ;
	Uint32 *dir = ( Uint32 * )( top + pl_w->char_ofs ), *tbl = ( Uint32 * )( top + dir[Char_Special] ), *group = tha_group[no & 7] ;
	FRAME_BOX *fb = tha_fb[no & 7], *f ;
	int i, k, boxes ;

	if( !mod_ultimate( PL_THANOS ) ) return ;
	boxes = ( int )( ( FRAME_BOX * )pl_w->hit_box_tbl - pl_w->frame_box_tbl ) ;
	if( boxes <= 0 || boxes > THA_FB - TB_ALL ) return ;

	for( i = 0 ; i < ( int )( sizeof( tha_time ) / sizeof( tha_time[0] ) ) ; i ++ ) box_retime( pl_w, armor_frame( pl_w, tha_time[i].group, tha_time[i].no ), tha_time[i].startup, tha_time[i].recovery ) ;

	tmpl = top + tbl[0] ;	/* Titan Crush's first frame, for what the new ones leave alone */
	memcpy( fb, pl_w->frame_box_tbl, boxes * sizeof( FRAME_BOX ) ) ;
	for( i = 0 ; i < ( int )( sizeof( tha_pool ) / sizeof( tha_pool[0] ) ) ; i ++ ) pl_w->hit_box_tbl[THA_HB + i] = tha_pool[i] ;
	for( i = 0 ; i < TB_ALL ; i ++ ){
		const Uint8 *b = tha_boxes[i] ;

		f = &fb[boxes + i] ;
		*f = fb[*( Uint16 * )( tmpl + 18 )] ;
		if( !b[2] ) f->catch_box = 0 ;
		if( i == TB_WAVE ) f->catch_box = fb[*( Uint16 * )( tmpl + 18 )].catch_box ;
		f->atck_box = b[0] ? THA_HB - 1 + b[0] : 0 ;
		f->atck_box2 = 0 ;
		f->body_box0 = b[1] ? THA_HB - 1 + b[1] : 0 ;
		f->body_box1 = b[2] ? THA_HB - 1 + b[2] : 0 ;
		f->body_box2 = b[3] ? THA_HB - 1 + b[3] : 0 ;
		f->body_box3 = 0 ;
	}
	pl_w->frame_box_tbl = fb ;

	memcpy( group, tbl, THA_CNT * 4 ) ;
	for( i = 0 ; i < THA_ANIMS ; i ++ ){
		first = to ;
		group[THA_CNT + i] = ( Uint32 )( first - top ) ;
		for( k = 0 ; k < tha_anim[i].cnt ; k ++, to += 20 ){
			const THA_FRAME *t = &tha_anim[i].f[k] ;

			memcpy( to, tmpl, 20 ) ;
			to[0] = t->prm ;
			to[1] = t->type ;
			to[2] = t->ctr ;
			to[3] = k == tha_anim[i].cnt - 1 ? END_OF_DATA : 0 ;
			*( Sint32 * )( to + 4 ) = tha_anim[i].spr + t->spr ;
			to[10] = t->atck ;
			to[11] = to[14] = to[15] = 0 ;
			to[12] = t->se ;
			*( Uint16 * )( to + 18 ) = ( Uint16 )( boxes + t->box ) ;
		}
		*( Uint32 * )to = ( Uint32 )( first + tha_anim[i].loop * 20 - top ) ;
		to += 4 ;
	}
	dir[Char_Special] = ( Uint32 )( ( Uint8 * )group - top ) ;

	for( i = 0 ; i < ( int )( sizeof( tha_rows ) / sizeof( tha_rows[0] ) ) ; i ++ ) memcpy( &pl_w->hit_data_tbl[tha_rows[i].no], tha_rows[i].row, 28 ) ;
	( ( Uint8 * )&pl_w->hit_data_tbl[pl36_at_boulder] )[2] = 0x10 ;	/* a special move's */
	( ( Uint8 * )&pl_w->hit_data_tbl[pl36_at_boulder] )[19] = 1 ;
	sfa3_sprite( PL36_SPR_PILLAR, pl_w->spr_adrs ) ;	/* the drawings are read now, not in the fight */
}

/*==============================================================*/
/*			Colossus. X-Men: Children of the Atom's forward +	*/
/*			HP, the toss and lift of its Body Hold, and its		*/
/*			ground normals' timing where it is quicker. His		*/
/*			moves are in s_pl32.c								*/
/*==============================================================*/
static const struct { Uint8 group, no, startup, recovery ; } col_time[] = {
	{ Char_Stand_P, 1, 9, 12 }, { Char_Stand_P, 2, 0, 15 },		/* standing MP 10 / 17, HP 13 / 25 */
	{ Char_Stand_K, 1, 0, 15 }, { Char_Stand_K, 2, 0, 18 },		/* standing MK 6 / 20, HK 12 / 23 */
	{ Char_Crouch_P, 1, 0, 12 }, { Char_Crouch_P, 2, 0, 20 },	/* crouching MP 6 / 16, HP 13 / 23 */
	{ Char_Crouch_K, 1, 6, 15 }, { Char_Crouch_K, 2, 0, 18 },	/* crouching MK 10 / 21, HK 8 / 24 */
} ;

/* forward + HP, as there: 16 frames, 3 that hit, 37 */
static const struct { Uint8 ctr, box ; Uint16 spr ; } col_fwd[] = {
	{ 5, 0, 378 }, { 4, 0, 379 }, { 3, 0, 380 }, { 2, 1, 381 }, { 1, 1, 382 }, { 1, 1, 383 },
	{ 3, 3, 384 },	/* hits */
	{ 3, 2, 385 }, { 3, 2, 386 }, { 3, 2, 385 }, { 3, 2, 384 }, { 3, 1, 383 }, { 4, 1, 390 }, { 5, 1, 391 }, { 6, 1, 392 }, { 7, 1, 393 },
} ;

/* and its boxes there: the body's, three to a pose, then the attack's; in free boxes of hit_box_tbl */
#define COL_BOX		193
static const HIT_BOX col_box[] = {
	{ 48, 13, -100, 9 }, { 43, 29, -66, 32 }, { 16, 44, -15, 21 },
	{ -29, 15, -109, 11 }, { -21, 29, -78, 29 }, { -11, 49, -25, 29 },
	{ -82, 13, -90, 11 }, { -66, 28, -64, 24 }, { -46, 40, -19, 24 },
	{ -89, 33, -62, 24 },
} ;

/* where he has the lifted opponent: how far from the place this game has them on his shoulder (the grip COL_GRIP_FROM),
   each in its own. By that game's places, with the opponent's middle in his hands */
#define COL_GRIP_FROM	0x18
#define COL_GRIP		0x1b		/* free grips, as many as below */
#define COL_LIFT		14			/* frames of the small ones' lift */
#define COL_LIFT_BIG	23			/* and the big ones' */
static const Sint8 col_grip[][2] = {
	/* small: the lift, then the toss: round behind him and over */
	{ -41, -36 }, { -37, -47 }, { -39, -43 }, { -41, -33 }, { -40, -14 }, { -37, -2 }, { -35, 16 }, { -31, 26 }, { -28, 31 }, { -26, 32 }, { -29, 38 }, { -17, 47 }, { 2, 95 }, { 4, 88 },
	{ 12, 74 }, { 32, 54 }, { 77, 9 }, { 87, 4 }, { 87, 4 }, { 27, 64 }, { -18, 79 }, { -88, 49 },
	/* big */
	{ -42, -36 }, { -39, -46 }, { -40, -40 }, { -40, -36 }, { -42, -37 }, { -41, -35 }, { -43, -14 }, { -44, -2 }, { -40, 0 }, { -42, -2 }, { -41, 12 }, { -37, 9 },
	{ -38, 25 }, { -34, 25 }, { -37, 29 }, { -33, 27 }, { -32, 32 }, { -34, 30 }, { -33, 39 }, { -33, 37 }, { -16, 45 }, { 5, 93 }, { 2, 89 },
	{ 15, 34 }, { 57, 24 }, { 82, -6 }, { -103, 64 },
} ;

#define COL_FB		200		/* frame boxes, his and the five added */
static Uint32 col_group[8][4 + pl32_ch_catch_cnt] ;
static Uint8 col_buff[8][( 16 + 3 + 3 * 32 + 3 * 36 ) * 20 + 8 * 4] __attribute__(( aligned( 4 ) )) ;
static FRAME_BOX col_fb[8][COL_FB] ;

/* frames as they are, holding the opponent by one grip after another; to, the first grip */
static Uint8 *col_copy( Uint8 *to, const Uint8 *fr, int cnt, int grip )
{
	int i ;

	memcpy( to, fr, cnt * 20 ) ;
	for( i = 0 ; i < cnt ; i ++, to += 20 ){
		to[3] = 0 ;
		if( grip ){
			to[1] = 0 ;
			*( Uint16 * )( to + 16 ) = ( Uint16 )( grip + i ) ;
		}
	}
	return to ;
}

static void col_set( PLAYER_WORK *pl_w, int no )
{
	Uint8 *top = ( Uint8 * )pl_w->char_adrs ;
	Uint8 *to = col_buff[no & 7], *start, *fr, *pick ;
	Uint32 *group = col_group[no & 7] ;
	Uint32 *dir = ( Uint32 * )( top + pl_w->char_ofs ) ;
	Uint32 *cat = ( Uint32 * )( top + dir[Char_Catch] ) ;
	FRAME_BOX *fb = col_fb[no & 7] ;
	CATCH_POS *pos ;
	int i, k, v, big, cnt, stand, boxes, grip ;

	if( !mod_ultimate( PL_COLOSSUS ) ) return ;
	boxes = ( int )( ( FRAME_BOX * )pl_w->hit_box_tbl - pl_w->frame_box_tbl ) ;
	if( boxes <= 0 || boxes > COL_FB - 4 ) return ;

	/* forward + HP's boxes: rising, pulling back, stretched out, and hitting */
	for( i = 0 ; i < ( int )( sizeof( col_box ) / sizeof( col_box[0] ) ) ; i ++ ) pl_w->hit_box_tbl[COL_BOX + i] = col_box[i] ;
	fr = armor_frame( pl_w, Char_Stand_P, 2 ) ;
	stand = *( Uint16 * )( armor_frame( pl_w, Char_Stand, 0 ) + 18 ) ;
	memcpy( fb, pl_w->frame_box_tbl, boxes * sizeof( FRAME_BOX ) ) ;
	for( i = 0 ; i < 4 ; i ++ ){
		k = COL_BOX + ( i == 3 ? 2 : i ) * 3 ;
		fb[boxes + i] = fb[*( Uint16 * )( fr + 18 )] ;	/* the standing HP's start: what throws can catch */
		fb[boxes + i].atck_box = i == 3 ? COL_BOX + 9 : 0 ;
		fb[boxes + i].atck_box2 = 0 ;
		fb[boxes + i].body_box0 = ( Sint16 )( ( fb[boxes + i].body_box0 & ~BOX_MASK ) | k ) ;
		fb[boxes + i].body_box1 = ( Sint16 )( ( fb[boxes + i].body_box1 & ~BOX_MASK ) | ( k + 1 ) ) ;
		fb[boxes + i].body_box2 = ( Sint16 )( ( fb[boxes + i].body_box2 & ~BOX_MASK ) | ( k + 2 ) ) ;
		fb[boxes + i].body_box3 = 0 ;
	}
	pl_w->frame_box_tbl = fb ;

	/* forward + HP, after the standing punches */
	memcpy( group, top + dir[Char_Stand_P], pl32_ch_fwd_hp * 4 ) ;
	start = to ;
	for( i = 0 ; i < ( int )( sizeof( col_fwd ) / sizeof( col_fwd[0] ) ) ; i ++ ){
		to = jug_frame( to, fr, col_fwd[i].ctr, col_fwd[i].spr, boxes + col_fwd[i].box ) ;
		if( i == 0 ) to[-20 + 12] = fr[7 * 20 + 12] ;	/* the standing HP's voice and swing */
		if( i == 5 ) to[-20 + 12] = JUG_SWING ;
		if( i > 6 ) to[-20 + 10] = ( fr + 11 * 20 )[10] ;	/* its recovery */
	}
	to = jug_end( to, top, start + 20 ) ;	/* not to the first frame: its voice would be heard again at the end */
	group[pl32_ch_fwd_hp] = ( Uint32 )( start - top ) ;
	dir[Char_Stand_P] = ( Uint32 )( ( Uint8 * )group - top ) ;

	/* the throws, and after them Body Hold: the reach, then the lift into each throw */
	group += 4 ;
	memcpy( group, cat, pl32_ch_grab_miss * 4 ) ;
	pick = top + cat[11] ;
	start = to ;
	to = jug_frame( to, pick, 2, 362, stand ) ;
	to = jug_frame( to, pick, 14, 363, stand ) ;
	to[-20 + 1] = 1 ;	/* cg_type: his hands can catch */
	to = jug_frame( to, pick, 10, 362, stand ) ;
	to = jug_end( to, top, start ) ;
	group[pl32_ch_grab_miss] = ( Uint32 )( start - top ) ;
	for( big = 0 ; big < 2 ; big ++ ){
		pick = top + cat[big ? 10 : 11] ;
		cnt = big ? COL_LIFT_BIG : COL_LIFT ;
		grip = big ? COL_GRIP + COL_LIFT + 8 : COL_GRIP ;
		for( i = 0 ; i < 3 ; i ++ ){
			static const Uint8 tail[2][3] = { { 22, 24, 23 }, { 19, 24, 23 } } ;	/* the toss, behind him, the piledriver */

			start = to ;
			k = i == 1 ? cnt - 2 : cnt ;	/* thrown behind him, they go no higher than his chest */
			to = col_copy( to, pick, k, grip ) ;
			to[-( k - k / 2 ) * 20 + 12] = 5 ;	/* his throws' voice as he lifts */
			fr = top + cat[tail[big][i]] ;
			for( k = 0 ; !( fr[k * 20 + 3] & END_OF_DATA ) ; k ++ ) ;
			k ++ ;
			if( i == 0 ){
				v = big ? 4 : 8 ;	/* held till it lets go */
				to = col_copy( to, fr, v, grip + cnt ) ;
				to[-20 + 12] = 6 ;	/* the voice of his throw behind him */
				to = col_copy( to, fr + v * 20, k - v, 0 ) ;
				if( big ) to[-20 + 1] = 0 ;
			} else to = col_copy( to, fr, k, 0 ) ;
			to = jug_end( to, top, start ) ;
			group[pl32_ch_lift + big * 3 + i] = ( Uint32 )( start - top ) ;
		}
	}
	dir[Char_Catch] = ( Uint32 )( ( Uint8 * )group - top ) ;
	for( v = 0 ; v < 59 ; v ++ ){
		for( i = 0 ; i < ( int )( sizeof( col_grip ) / sizeof( col_grip[0] ) ) ; i ++ ){
			pos = &pl_w->catch_pos_tbl[v][COL_GRIP + i] ;
			*pos = pl_w->catch_pos_tbl[v][COL_GRIP_FROM] ;
			pos->x += col_grip[i][0] ;
			pos->y += col_grip[i][1] ;
		}
	}

	for( i = 0 ; i < ( int )( sizeof( col_time ) / sizeof( col_time[0] ) ) ; i ++ ) box_retime( pl_w, armor_frame( pl_w, col_time[i].group, col_time[i].no ), col_time[i].startup, col_time[i].recovery ) ;
	sfa_row( pl_w, pl32_at_fwd_hp, ATCK_STAND_HP, 12 ) ;
	sfa_row( pl_w, pl32_at_toss, pl32_at_throw_p, 16 ) ;
	( ( Uint8 * )&pl_w->hit_data_tbl[pl32_at_toss] )[R_VECTOR] = 28 ;	/* up and forward, as there */
}

/*==============================================================*/
/*			Iceman. Children of the Atom's ground normals'		*/
/*			frame lengths (the pictures and boxes stay this		*/
/*			game's). His moves are in s_pl09.c					*/
/*==============================================================*/
static const struct { Uint8 group, no, cnt, dur[9] ; } ice_time[] = {
	{ Char_Stand_P, 0, 5, { 1, 1, 4, 6, 2 } },
	{ Char_Stand_P, 1, 6, { 3, 6, 1, 2, 3, 4 } },
	{ Char_Stand_P, 2, 9, { 4, 2, 2, 6, 2, 3, 3, 4, 6 } },
	{ Char_Stand_K, 0, 6, { 1, 1, 4, 2, 2, 4 } },
	{ Char_Stand_K, 1, 7, { 2, 2, 6, 2, 2, 3, 3 } },
	{ Char_Crouch_P, 0, 5, { 1, 1, 4, 2, 2 } },
	{ Char_Crouch_P, 1, 5, { 3, 1, 6, 4, 6 } },
	{ Char_Crouch_P, 2, 7, { 3, 2, 1, 8, 5, 5, 4 } },
	{ Char_Crouch_K, 0, 5, { 2, 4, 2, 2, 2 } },
} ;

/* The Ice Beam's other two aims, X-Men: COTA's: down on the ground and up in the air. This game
   never shows them but still has their drawings, each set in the order of one it does show:
   ground down is 0x18 past ground straight, air up 0x0d past air straight. The animations are
   copies of those with the drawings moved on, and go in as 32-35 after the 32 it has */
static const struct { Uint8 to, from, add ; } ice_pose[] = {
	{ 32, 6, 0x18 }, { 33, 10, 0x18 }, { 34, 9, 0x0d }, { 35, 13, 0x0d },
} ;
static Uint32 ice_buff[8][400] ;

static void ice_poses( PLAYER_WORK *pl_w, int no )
{
	Uint8 *top = ( Uint8 * )pl_w->char_adrs, *to ;
	Uint32 *dir = ( Uint32 * )( top + pl_w->char_ofs ), *tbl, *nt = ice_buff[no & 7] ;
	unsigned i ;
	int k, n ;

	tbl = ( Uint32 * )( top + dir[Char_Special] ) ;
	if( tbl == nt ) return ;	/* already there */
	for( i = 0 ; i < 32 ; i ++ ) nt[i] = tbl[i] ;
	to = ( Uint8 * )( nt + 36 ) ;
	for( i = 0 ; i < sizeof( ice_pose ) / sizeof( ice_pose[0] ) ; i ++ ){
		const Uint8 *from = top + tbl[ice_pose[i].from] ;
		Uint32 loop ;

		for( n = 1 ; !( from[( n - 1 ) * 20 + 3] & END_OF_DATA ) ; n ++ ) ;
		memcpy( to, from, n * 20 + 4 ) ;	/* and the word after the last frame: where it goes on from */
		for( k = 0 ; k < n ; k ++ ) *( Sint32 * )&to[k * 20 + 4] += ice_pose[i].add ;
		loop = *( const Uint32 * )&from[n * 20] ;
		if( loop >= tbl[ice_pose[i].from] && loop < tbl[ice_pose[i].from] + n * 20 ) loop += ( Uint32 )( to - from ) ;	/* in the copy itself */
		*( Uint32 * )&to[n * 20] = loop ;
		nt[ice_pose[i].to] = ( Uint32 )( to - top ) ;
		to += n * 20 + 4 ;
	}
	dir[Char_Special] = ( Uint32 )( ( Uint8 * )nt - top ) ;
}

static void ice_set( PLAYER_WORK *pl_w, int no )
{
	unsigned i, k ;
	Uint8 *fr ;

	if( !mod_ultimate( PL_ICEMAN ) ) return ;
	ice_poses( pl_w, no ) ;
	for( i = 0 ; i < sizeof( ice_time ) / sizeof( ice_time[0] ) ; i ++ ){
		fr = armor_frame( pl_w, ice_time[i].group, ice_time[i].no ) ;
		for( k = 0 ; k < ice_time[i].cnt ; k ++ ) fr[k * 20 + 2] = ice_time[i].dur[k] ;
	}
}

/*==============================================================*/
/*			Guile: the medium Somersault Kick's row, between	*/
/*			the light's and the heavy's. His moves are in s_pl02.c	*/
/*==============================================================*/
static void guile_set( PLAYER_WORK *pl_w )
{
	Uint8 *row ;

	if( !mod_ultimate( PL_GUILE ) ) return ;
	sfa_row( pl_w, pl02_at_smr_med, 0x32, 17 ) ;	/* 18 the heavy, 16 the light */
	row = ( Uint8 * )&pl_w->hit_data_tbl[pl02_at_smr_med] ;
	row[R_POWER] = 10 ;		/* 9 and 11 */
	row[R_METER] = 3 ;		/* 4 and 2 */
}

/*==============================================================*/
/*			Silver Samurai. Children of the Atom's faster		*/
/*			ground normals: startup and recovery (this game's	*/
/*			pictures and boxes). A frame that passes a code to	*/
/*			the program (a follow-up's window) keeps its length	*/
/*==============================================================*/
static const struct { Uint8 group, no, startup, recovery ; } sam_time[] = {
	{ Char_Stand_P, 0, 4, 16 }, { Char_Stand_P, 1, 6, 24 }, { Char_Stand_P, 2, 9, 40 },
	{ Char_Stand_K, 0, 0, 10 }, { Char_Stand_K, 1, 6, 16 }, { Char_Stand_K, 2, 0, 24 },
	{ Char_Crouch_P, 1, 6, 16 }, { Char_Crouch_P, 2, 9, 37 },
	{ Char_Crouch_K, 0, 4, 12 }, { Char_Crouch_K, 1, 6, 22 }, { Char_Crouch_K, 2, 9, 30 },
} ;

static void sam_set( PLAYER_WORK *pl_w )
{
	unsigned i ;
	int n, k, t, first, last, cut ;
	Uint8 *fr ;
	FRAME_BOX *fb ;

	if( !mod_ultimate( PL_SILVER_SAMURAI ) ) return ;
	for( i = 0 ; i < sizeof( sam_time ) / sizeof( sam_time[0] ) ; i ++ ){
		fr = armor_frame( pl_w, sam_time[i].group, sam_time[i].no ) ;
		for( n = 0 ; n < 200 && !( fr[n * 20 + 3] & END_OF_DATA ) ; n ++ ) ;
		n ++ ;
		first = last = -1 ;
		for( k = 0 ; k < n ; k ++ ){
			fb = &pl_w->frame_box_tbl[fr[k * 20 + 18] | fr[k * 20 + 19] << 8] ;
			if( fb->atck_box || fb->atck_box2 > 0 ){ if( first < 0 ) first = k ; last = k ; }
		}
		if( first < 0 ) continue ;
		if( sam_time[i].startup ){
			for( t = 0, k = 0 ; k < first ; k ++ ) t += fr[k * 20 + 2] ;
			cut = t + 1 - sam_time[i].startup ;
			for( k = first - 1 ; k >= 0 && cut > 0 ; k -- ) while( cut > 0 && !fr[k * 20 + 1] && fr[k * 20 + 2] > 1 ){ fr[k * 20 + 2] -- ; cut -- ; }
		}
		for( t = 0, k = last + 1 ; k < n ; k ++ ) t += fr[k * 20 + 2] ;
		cut = t - sam_time[i].recovery ;
		for( k = n - 1 ; k > last && cut > 0 ; k -- ) while( cut > 0 && !fr[k * 20 + 1] && fr[k * 20 + 2] > 1 ){ fr[k * 20 + 2] -- ; cut -- ; }
	}
}

/*==============================================================*/
/* Anakaris: his medium normals' damage, and Cobra Blow's hits (s_pl04.c times them) */
#define	ANA_ROW_CNT		0x5f

static HIT_DATA ana_hit[8][ANA_ROW_CNT] ;

static void ana_set( PLAYER_WORK *pl_w, int no )
{
	static const struct { Uint8 no, dmg ; } med[] = { { 1, 9 }, { 7, 9 }, { 10, 8 }, { 13, 9 } } ;
	/* the new rows from 0x58: the source row, the damage, and whether it is the last hit */
	static const struct { Uint8 from, dmg, last ; } row[] = {
		{ 52, 8, 0 }, { 52, 8, 1 },						/* light: 16 */
		{ 52, 6, 0 }, { 52, 5, 1 },						/* medium: 17 */
		{ 53, 5, 0 }, { 53, 4, 0 }, { 53, 5, 1 },		/* heavy: 19, so it does not fall short of the single hit */
	} ;
	Uint8 *p ;
	int i ;

	if( !mod_ultimate( PL_ANAKARIS ) ) return ;
	memcpy( ana_hit[no & 7], pl_w->hit_data_tbl, ( pl04_at_upper + 1 ) * sizeof( HIT_DATA ) ) ;
	pl_w->hit_data_tbl = ana_hit[no & 7] ;
	for( i = 0 ; i < 4 ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[med[i].no] )[R_DAMAGE] = med[i].dmg ;
	for( i = 0 ; i < 7 ; i ++ ){
		p = ( Uint8 * )&pl_w->hit_data_tbl[0x58 + i] ;
		memcpy( p, &pl_w->hit_data_tbl[row[i].from], sizeof( HIT_DATA ) ) ;
		p[R_DAMAGE] = row[i].dmg ;
		if( !row[i].last ){
			pl_w->hit_data_tbl[0x58 + i].damage_type = 0 ;	/* a flinch, not knocked away */
			p[R_VECTOR] = 0 ;
			p[R_POWER] = 0 ;
		}
	}
}

/* Marrow's new light Ricochet Slash: her medium's three hits at 4 damage, in rows of their own */
static void marrow_set( PLAYER_WORK *pl_w )
{
	int i ;

	if( !mod_ultimate( 0x16 ) ) return ;
	for( i = 0 ; i < 3 ; i ++ ){
		pl_w->hit_data_tbl[0x2a + i] = pl_w->hit_data_tbl[0x36 + i] ;
		( ( Uint8 * )&pl_w->hit_data_tbl[0x2a + i] )[R_DAMAGE] = 4 ;
	}
}

/*==============================================================*/
/*			Mediums mod: B.B. Hood's medium normals, half of	*/
/*			Vampire Savior's damage (it has twice the health)	*/
/*==============================================================*/
static HIT_DATA bbh_hit[8][0x4c] ;

static void bbh_set( PLAYER_WORK *pl_w, int no )
{
	static const Uint8 row[] = { 1, 4, 7, 13, 16 } ;	/* sMP, sMK, cMP, jMP, jMK; cMK is 7 already */
	int i ;

	if( !mod_ultimate( PL_BB_HOOD ) ) return ;
	memcpy( bbh_hit[no & 7], pl_w->hit_data_tbl, sizeof( bbh_hit[0] ) ) ;
	pl_w->hit_data_tbl = bbh_hit[no & 7] ;
	for( i = 0 ; i < 5 ; i ++ ) ( ( Uint8 * )&pl_w->hit_data_tbl[row[i]] )[R_DAMAGE] = 8 ;
}

/*==============================================================*/
/* Felicia: the medium normals half of Vampire Savior's damage, and after her rows the medium uppercut
   (between 17 and 19), the medium sand (between 13 and 16) and Toy Touch */
static HIT_DATA fel_hit[8][0x62] ;

static void fel_set( PLAYER_WORK *pl_w, int no )
{
	static const Uint8 row[] = { 0x13, 0x16, 7, 10, 16 } ;	/* sMP, sMK, cMP, cMK, jMK; jMP hits twice */
	HIT_DATA *t = fel_hit[no & 7] ;
	int i ;

	if( !mod_ultimate( PL_FELICIA ) ) return ;
	{	/* her high Cat Spike (special 20, unused until now) shouts as the medium one does */
		Uint8 *top = ( Uint8 * )pl_w->char_adrs ;
		Uint8 *f = top + ( ( Uint32 * )( top + ( ( Uint32 * )( top + pl_w->char_ofs ) )[Char_Special] ) )[20] ;

		for( i = 0 ; i < 40 ; i ++, f += 20 ){
			if( f[12] == 28 ) f[12] = 25 ;
			if( f[3] ) break ;
		}
	}
	memcpy( t, pl_w->hit_data_tbl, 0x5f * sizeof( HIT_DATA ) ) ;
	pl_w->hit_data_tbl = t ;
	t[0x5f] = t[58] ;
	( ( Uint8 * )&t[0x5f] )[R_DAMAGE] = 18 ;
	t[0x60] = t[67] ;
	( ( Uint8 * )&t[0x60] )[R_DAMAGE] = 15 ;
	t[0x61] = t[10] ;	/* a low medium's */
	( ( Uint8 * )&t[0x61] )[R_DAMAGE] = 6 ;
	if( !mod_switch( pl_w->pl_no, MOD_SW_NO_MED ) ) for( i = 0 ; i < 5 ; i ++ ) ( ( Uint8 * )&t[row[i]] )[R_DAMAGE] = 8 ;
}

/*==============================================================*/
/* Servbot: the drill is the medium punch's alone, and does a bit more: its two rows, from 2 to 4 */
static HIT_DATA serv_hit[8][0x80] ;

static void serv_set( PLAYER_WORK *pl_w, int no )
{
	if( !mod_ultimate( 0x3a ) || mod_switch( pl_w->pl_no, MOD_SW_NO_MED ) ) return ;
	memcpy( serv_hit[no & 7], pl_w->hit_data_tbl, sizeof( serv_hit[0] ) ) ;
	pl_w->hit_data_tbl = serv_hit[no & 7] ;
	( ( Uint8 * )&pl_w->hit_data_tbl[0x3c] )[R_DAMAGE] = 4 ;
	( ( Uint8 * )&pl_w->hit_data_tbl[0x3d] )[R_DAMAGE] = 4 ;
}

/*==============================================================*/
/* Hayato: the new light Shiden's rows (6 and 10 damage, under the medium's 8 and 12) and the medium
   Guren's (7, between 6 and 8) */
static HIT_DATA haya_hit[8][0x66] ;

static void haya_set( PLAYER_WORK *pl_w, int no )
{
	static const struct { Uint8 to, from, dmg ; } row[] = { { 0x60, 0x30, 6 }, { 0x61, 0x32, 10 }, { 0x64, 0x34, 7 }, { 0x65, 0x52, 7 } } ;
	int i ;

	if( !mod_ultimate( 0x12 ) ) return ;
	memcpy( haya_hit[no & 7], pl_w->hit_data_tbl, 0x57 * sizeof( HIT_DATA ) ) ;
	pl_w->hit_data_tbl = haya_hit[no & 7] ;
	for( i = 0 ; i < 4 ; i ++ ){
		pl_w->hit_data_tbl[row[i].to] = pl_w->hit_data_tbl[row[i].from] ;
		( ( Uint8 * )&pl_w->hit_data_tbl[row[i].to] )[R_DAMAGE] = row[i].dmg ;
	}
}

/*==============================================================*/
/*			Mediums mod: the Darkstalkers' normals where		*/
/*			Vampire Savior's are better (its wiki, 2026-12-29):	*/
/*			its startup and recovery, and half its damage		*/
/*==============================================================*/
/*			Sentinel. X-Men: Children of the Atom's normals:	*/
/*			its drawings, boxes and the better of the two		*/
/*			games' timing; standing MK is the launcher and		*/
/*			standing HK a plain heavy; the air dives on down	*/
/*			+ MP and down + HP (s_pl34.c). mod_sen_data.h is	*/
/*			made by gen_sen.py									*/
/*==============================================================*/
#include "mod_sen_data.h"
#define SEN_HB		256		/* the new boxes, after the character's own 256 */
static HIT_BOX sen_hb[8][SEN_HB + SEN_POOL] ;
static FRAME_BOX sen_fb[8][96 + SEN_FBS] ;
static Uint8 sen_buff[8][SEN_FRAMES * 20 + SEN_ANIMS * 4] __attribute__(( aligned( 4 ) )) ;
static Uint32 sen_gtbl[8][SEN_GROUPS][SEN_GMAX] ;

static Sint16 sen_box( int v, Sint16 was )
{
	return v == -1 ? was : v == -2 ? 0 : ( Sint16 )( SEN_HB + v ) ;
}

/* a frame of the COTA-made animations: its draw priority is COTA's whole (pl_sub.c's, no act state on top) */
int mod_sen_cota_frame( PLAYER_WORK *ew )
{
	Uint8 *p = ( Uint8 * )ew->cg_adrs ;

	if( ew->pl_type != PL_SENTINEL || !mod_ultimate( PL_SENTINEL ) ) return 0 ;
	return p >= sen_buff[0] && p < sen_buff[0] + sizeof( sen_buff ) ;
}

static void sen_set( PLAYER_WORK *pl_w, int no )
{
	Uint8 *top = ( Uint8 * )pl_w->char_adrs, *to = sen_buff[no & 7] ;
	Uint32 *dir = ( Uint32 * )( top + pl_w->char_ofs ), *old[SEN_GROUPS] ;
	FRAME_BOX *fb = sen_fb[no & 7] ;
	HIT_DATA *hd = pl_w->hit_data_tbl ;
	int i, k, g, boxes ;

	if( !mod_ultimate( PL_SENTINEL ) ) return ;
	if( ( Uint8 * )( top + dir[sen_group[0][0]] ) == ( Uint8 * )sen_gtbl[no & 7][0] ) return ;	/* already there */
	boxes = ( int )( ( FRAME_BOX * )pl_w->hit_box_tbl - pl_w->frame_box_tbl ) ;
	if( boxes <= 0 || boxes > 96 ) return ;

	/* the boxes: its own, then COTA's */
	memcpy( sen_hb[no & 7], pl_w->hit_box_tbl, SEN_HB * sizeof( HIT_BOX ) ) ;
	for( i = 0 ; i < SEN_POOL ; i ++ ) sen_hb[no & 7][SEN_HB + i] = sen_pool[i] ;
	memcpy( fb, pl_w->frame_box_tbl, boxes * sizeof( FRAME_BOX ) ) ;
	for( g = 0 ; g < SEN_GROUPS ; g ++ ){
		Uint32 *t = ( Uint32 * )( top + dir[sen_group[g][0]] ) ;
		old[g] = t ;
		for( i = 0 ; i < sen_group[g][1] ; i ++ ) sen_gtbl[no & 7][g][i] = t[i < sen_group[g][2] ? i : 0] ;
	}
	for( i = 0 ; i < SEN_ANIMS ; i ++ ){
		Uint8 *first = to, *tmpl = NULL, *btm = NULL ;

		for( g = 0 ; g < SEN_GROUPS ; g ++ ) if( sen_group[g][0] == sen_a[i].tg ) tmpl = top + old[g][sen_a[i].tn] ;
		if( tmpl == NULL ) return ;
		/* a move MvC2 has: its own frame boxes, whole (the user's rule): bg, bn the animation they come from */
		if( sen_a[i].bg ) for( g = 0 ; g < SEN_GROUPS ; g ++ ) if( sen_group[g][0] == sen_a[i].bg ) btm = top + old[g][sen_a[i].bn] ;
		for( k = 0 ; k < sen_a[i].cnt ; k ++, to += 20 ){
			int n = sen_a[i].first + k, f = sen_f[n].fb ;
			const Sint16 *v = sen_fbs[f].v ;
			FRAME_BOX *b = &fb[boxes + f] ;

			memcpy( to, tmpl + sen_f[n].tmpl * 20, 20 ) ;
			/* Build 15: byte 13 is this game's sprite rotation (its one fist drawing turned for the low and high Rocket Punch: 21,9 0x02,
			   21,13 0x10, the links 21,8 / 21,12 the same); COTA's effect drawings are drawn at their angle, so they are not turned again */
			if( sen_a[i].group == 21 ) to[13] = 0 ;
			*b = fb[*( Uint16 * )( to + 18 )] ;	/* catch box, throw box and the rest from the template */
			if( btm && sen_f[n].bt >= 0 ){
				*b = fb[*( Uint16 * )( btm + sen_f[n].bt * 20 + 18 )] ;
				goto keep ;
			}
			if( sen_a[i].kind == 5 ) goto keep ;	/* 5: only the picture: the template's boxes and codes */
			b->atck_box = sen_box( v[0], 0 ) ;
			b->atck_box2 = v[1] >= 0 ? sen_box( v[1], 0 ) : b->atck_box2 < 0 ? b->atck_box2 : 0 ;
			b->body_box0 = sen_box( v[2], b->body_box0 ) ;
			b->body_box1 = sen_box( v[3], b->body_box1 ) ;
			b->body_box2 = sen_box( v[4], b->body_box2 ) ;
			/* the limb: the attack's box, as its hurt box */
			b->body_box3 = v[0] >= 0 ? ( Uint16 )( ( b->body_box3 & ~BOX_MASK ? b->body_box3 & ~BOX_MASK : 0x6000 ) | ( SEN_HB + v[0] ) ) : b->body_box3 ;
			keep:
			if( !sen_f[n].first ){	/* a template frame's codes and sound go once */
				to[1] = 0 ;
				to[11] = 0 ;
				to[12] = 0 ;
				to[15] = 0 ;
			}
			if( sen_a[i].kind && sen_a[i].kind != 5 ){	/* 4: MvC2's codes go (the kick bursts); 1 to 3: and its sound, and 1 and 3 its attack */
				to[1] = 0 ;
				if( sen_a[i].kind < 4 ){
					to[11] = 0 ;
					to[12] = 0 ;
					to[15] = 0 ;
				}
				if( sen_a[i].kind == 1 || sen_a[i].kind == 3 ) to[10] = 0 ;
			}
			to[2] = sen_f[n].ctr ;
			to[8] = ( Uint8 )( 128 + ( sen_f[n].pr - 128 ) / 2 ) ;	/* COTA's draw priority (its frame byte: 128 standing, 160 attacks, 64 hit), on MvC2's scale: MvC2's frames all 128, its act state +16 attack, -32 hit (pl_sub.c) */
			to[3] = k == sen_a[i].cnt - 1 ? END_OF_DATA : 0 ;
			*( Sint32 * )( to + 4 ) = sen_f[n].spr ;
			if( sen_f[n].se == 0xff ) to[12] = 0 ;	/* Build 11: his whoosh where MvC2's same drawing or COTA's frame has it (gen_sen) */
			else if( sen_f[n].se ) to[12] = sen_f[n].se ;
			*( Uint16 * )( to + 18 ) = ( Uint16 )( boxes + f ) ;
		}
		*( Uint32 * )to = ( Uint32 )( first + sen_a[i].loop * 20 - top ) ;
		to += 4 ;
		for( g = 0 ; g < SEN_GROUPS ; g ++ ) if( sen_group[g][0] == sen_a[i].group ) sen_gtbl[no & 7][g][sen_a[i].no] = ( Uint32 )( first - top ) ;
	}
	for( g = 0 ; g < SEN_GROUPS ; g ++ ) dir[sen_group[g][0]] = ( Uint32 )( ( Uint8 * )sen_gtbl[no & 7][g] - top ) ;
	pl_w->frame_box_tbl = fb ;
	pl_w->hit_box_tbl = sen_hb[no & 7] ;

	/* the rows: standing MK is the launcher's (its own damage, 17); standing HK a plain heavy hit, not a launch */
	memcpy( &hd[ATCK_STAND_MK], &hd[pl34_at_upper], 28 ) ;
	/* Build 16 (the user's call): standing HK knocks them away as Ken's standing HK and Venom's standing HP do (their rows:
	   reaction 1, vector 0x1a, power 0x0b, air time 0x1e); its own damage, hit stop and guard */
	( ( Uint8 * )&hd[ATCK_STAND_HK] )[R_TYPE] = 0x01 ;
	( ( Uint8 * )&hd[ATCK_STAND_HK] )[R_VECTOR] = 0x1a ;
	( ( Uint8 * )&hd[ATCK_STAND_HK] )[R_POWER] = 0x0b ;
	( ( Uint8 * )&hd[ATCK_STAND_HK] )[R_RECOV] = 0x1e ;
	/* Build 16 (the user's call): standing LP hits twice, as this game's standing MP (its second hit's row is the first's at half
	   the damage: 6 and 3) */
	memcpy( &hd[PL34_AT_SLP_2], &hd[ATCK_STAND_LP], 28 ) ;
	( ( Uint8 * )&hd[PL34_AT_SLP_2] )[R_DAMAGE] = ( Uint8 )( ( ( ( Uint8 * )&hd[ATCK_STAND_LP] )[R_DAMAGE] + 1 ) / 2 ) ;
	/* Build 22 (the user's call): crouching LP the same way (its own row, half the damage for the second hit) */
	memcpy( &hd[PL34_AT_CLP_2], &hd[ATCK_CROUCH_LP], 28 ) ;
	( ( Uint8 * )&hd[PL34_AT_CLP_2] )[R_DAMAGE] = ( Uint8 )( ( ( ( Uint8 * )&hd[ATCK_CROUCH_LP] )[R_DAMAGE] + 1 ) / 2 ) ;
	( ( Uint8 * )&hd[ATCK_STAND_HK] )[18] &= ( Uint8 )~0x40 ;	/* no BLACK_COMBO */
	/* the dives: jumping HP's, 0.6 of COTA's damage (32 and 24) */
	memcpy( &hd[PL34_AT_DIVE_MP], &hd[ATCK_JUMP_HP], 28 ) ;
	( ( Uint8 * )&hd[PL34_AT_DIVE_MP] )[R_DAMAGE] = 19 ;
	memcpy( &hd[PL34_AT_DIVE_HP], &hd[ATCK_JUMP_HP], 28 ) ;
	( ( Uint8 * )&hd[PL34_AT_DIVE_HP] )[R_DAMAGE] = 14 ;
	/* crouching HP's missile: the heavy's row, 0.6 of COTA's 28; the grenades the drones' shot's, 0.6 of COTA's 8 */
	memcpy( &hd[PL34_AT_MISSILE_HP], &hd[ATCK_CROUCH_HP], 28 ) ;
	( ( Uint8 * )&hd[PL34_AT_MISSILE_HP] )[R_DAMAGE] = 17 ;
	/* the medium Rocket Punch: the heavy's row, the damage between the light's and the heavy's */
	memcpy( &hd[PL34_AT_ROCKET_M], &hd[pl34_at_rocket], 28 ) ;
	( ( Uint8 * )&hd[PL34_AT_ROCKET_M] )[R_DAMAGE] = ( Uint8 )( ( ( ( Uint8 * )&hd[pl34_at_rocket] )[R_DAMAGE] + ( ( Uint8 * )&hd[pl34_at_rocket_l] )[R_DAMAGE] + 1 ) / 2 ) ;
	memcpy( &hd[PL34_AT_THROW_M], &hd[pl34_at_throw], 28 ) ;	/* COTA's MP throw: this game's throw's damage */
	memcpy( &hd[PL34_AT_JROCKET_M], &hd[pl34_at_jrocket], 28 ) ;
	( ( Uint8 * )&hd[PL34_AT_JROCKET_M] )[R_DAMAGE] = ( Uint8 )( ( ( ( Uint8 * )&hd[pl34_at_jrocket] )[R_DAMAGE] + ( ( Uint8 * )&hd[pl34_at_jrocket_l] )[R_DAMAGE] + 1 ) / 2 ) ;
	/* COTA's air command kicks: this game's jumping rows, 0.6 of COTA's damage */
	memcpy( &hd[PL34_AT_JMK_CMD], &hd[ATCK_JUMP_MK], 28 ) ;
	( ( Uint8 * )&hd[PL34_AT_JMK_CMD] )[R_DAMAGE] = 11 ;
	memcpy( &hd[PL34_AT_JHK_D], &hd[ATCK_JUMP_HK], 28 ) ;
	( ( Uint8 * )&hd[PL34_AT_JHK_D] )[R_DAMAGE] = 14 ;
	memcpy( &hd[PL34_AT_JHK_D2], &hd[ATCK_JUMP_HK], 28 ) ;
	( ( Uint8 * )&hd[PL34_AT_JHK_D2] )[R_DAMAGE] = 10 ;
	memcpy( &hd[PL34_AT_GRENADE], &hd[pl34_at_force_shot], 28 ) ;
	( ( Uint8 * )&hd[PL34_AT_GRENADE] )[R_DAMAGE] = 5 ;
	/* Build 15: his MP missiles hit as shots do: at the wall he is not pushed back (NO_ZU, as the drones' shot's row; the
	   crouching HP one's row, from crouching HP, has it already). s.MP and c.MP hit only with the missiles */
	( ( Uint8 * )&hd[ATCK_STAND_MP] )[1] |= 0x80 ;
	( ( Uint8 * )&hd[ATCK_CROUCH_MP] )[1] |= 0x80 ;
	( ( Uint8 * )&hd[PL34_AT_MISSILE_HP] )[1] |= 0x80 ;
	/* Build 15 (the user's call): jumping LP and LK hit with the light slash's sound (hit_se 13, as Wolverine's light hits) */
	( ( Uint8 * )&hd[ATCK_JUMP_LP] )[0x0d] = 13 ;
	( ( Uint8 * )&hd[ATCK_JUMP_LK] )[0x0d] = 13 ;
	sfa3_sprite( 0x7600, pl_w->spr_adrs ) ;	/* the drawings are read now, not in the fight */
}

/*==============================================================*/
static void dark_best_set( PLAYER_WORK *pl_w )
{
	static const struct { Uint8 type, group, no, startup, recovery ; } tm[] = {
		{ PL_FELICIA, 7, 1, 6, 0 }, { PL_FELICIA, 7, 2, 7, 0 }, { PL_FELICIA, 8, 0, 0, 7 }, { PL_FELICIA, 11, 0, 0, 4 },
		{ PL_FELICIA, 12, 0, 0, 7 }, { PL_FELICIA, 11, 2, 0, 8 }, { PL_FELICIA, 12, 1, 0, 8 },
		/* Morrigan: standing MK, crouching LK and HK, jumping HP; then the air normals' recovery */
		{ PL_MORRIGAN, 8, 1, 0, 16 }, { PL_MORRIGAN, 10, 0, 0, 7 }, { PL_MORRIGAN, 10, 2, 8, 0 }, { PL_MORRIGAN, 11, 2, 8, 15 },
		{ PL_MORRIGAN, 11, 0, 0, 5 }, { PL_MORRIGAN, 12, 0, 0, 5 }, { PL_MORRIGAN, 11, 1, 0, 12 }, { PL_MORRIGAN, 12, 1, 0, 7 },
		{ PL_MORRIGAN, 12, 2, 0, 13 },
		{ PL_BB_HOOD, 7, 1, 6, 0 }, { PL_BB_HOOD, 11, 0, 0, 3 }, { PL_BB_HOOD, 12, 0, 0, 3 }, { PL_BB_HOOD, 11, 2, 0, 9 },
		{ PL_ANAKARIS, 7, 0, 0, 8 }, { PL_ANAKARIS, 7, 2, 0, 21 }, { PL_ANAKARIS, 8, 2, 0, 37 }, { PL_ANAKARIS, 9, 0, 0, 9 },
		{ PL_ANAKARIS, 9, 2, 0, 32 }, { PL_ANAKARIS, 10, 2, 0, 25 }, { PL_ANAKARIS, 11, 1, 0, 13 }, { PL_ANAKARIS, 11, 2, 0, 23 },
		/* Cobra Blow, ground and air: its snake is out on the same frame at every strength */
		{ PL_ANAKARIS, 21, 4, 10, 0 }, { PL_ANAKARIS, 21, 5, 10, 0 }, { PL_ANAKARIS, 21, 6, 10, 0 }, { PL_ANAKARIS, 21, 7, 10, 0 },
	} ;
	static const struct { Uint8 type, row, dmg ; } dm[] = {
		{ PL_FELICIA, 2, 12 }, { PL_FELICIA, 12, 4 }, { PL_FELICIA, 15, 4 },
		{ PL_ANAKARIS, 4, 9 }, { PL_ANAKARIS, 12, 5 }, { PL_ANAKARIS, 15, 5 }, { PL_ANAKARIS, 16, 9 },
	} ;
	Uint8 *top = ( Uint8 * )pl_w->char_adrs ;
	Uint32 *dir = ( Uint32 * )( top + pl_w->char_ofs ) ;
	int i ;

	if( !mod_ultimate( pl_w->load_type ) ) return ;
	for( i = 0 ; i < ( int )( sizeof( tm ) / sizeof( tm[0] ) ) ; i ++ ){
		if( tm[i].type != pl_w->load_type ) continue ;
		box_retime( pl_w, top + ( ( Uint32 * )( top + dir[tm[i].group] ) )[tm[i].no], tm[i].startup, tm[i].recovery ) ;
	}
	for( i = 0 ; i < ( int )( sizeof( dm ) / sizeof( dm[0] ) ) ; i ++ ){
		if( dm[i].type == pl_w->load_type ) ( ( Uint8 * )&pl_w->hit_data_tbl[dm[i].row] )[R_DAMAGE] = dm[i].dmg ;
	}
}

void mod_moves_set( PLAYER_WORK *pl_w, int no )
{
	if( pl_w->load_type == 0x12 ) haya_set( pl_w, no ) ;
	if( pl_w->load_type == 0x3a ) serv_set( pl_w, no ) ;
	if( pl_w->load_type == PL_BB_HOOD ) bbh_set( pl_w, no ) ;
	if( pl_w->load_type == PL_FELICIA ) fel_set( pl_w, no ) ;
	if( pl_w->load_type == PL_FELICIA ) fel_sfa_set( pl_w, no ) ;
	if( pl_w->load_type == 0x16 ) marrow_set( pl_w ) ;
	if( pl_w->load_type == PL_ANAKARIS ) ana_set( pl_w, no ) ;
	if( pl_w->load_type == PL_FELICIA || pl_w->load_type == PL_BB_HOOD || pl_w->load_type == PL_ANAKARIS
			|| pl_w->load_type == PL_MORRIGAN ){
		dark_best_set( pl_w ) ;
	}
	if( pl_w->load_type == PL_SILVER_SAMURAI ) sam_set( pl_w ) ;
	if( pl_w->load_type == PL_GUILE ) guile_set( pl_w ) ;
	if( pl_w->load_type == PL_ICEMAN ) ice_set( pl_w, no ) ;
	if( pl_w->load_type == PL_COLOSSUS ) col_set( pl_w, no ) ;
	if( pl_w->load_type == PL_THANOS ) tha_set( pl_w, no ) ;
	if( pl_w->load_type == PL_SENTINEL ) sen_set( pl_w, no ) ;
	if( pl_w->load_type == PL_DOOM ) doom_set( pl_w ) ;
	if( pl_w->load_type == PL_PSYLOCKE ) psy_set( pl_w ) ;
	if( pl_w->load_type == PL_CAMMY ) cam_set( pl_w ) ;
	if( pl_w->load_type == PL_JUGGERNAUT ) jug_set( pl_w, no ) ;
	if( pl_w->load_type == PL_MAGNETO ) mag_set( pl_w ) ;
	if( pl_w->load_type == PL_SABRETOOTH ) sab_set( pl_w ) ;
	if( pl_w->load_type == PL_STORM ) sto_set( pl_w ) ;
	if( pl_w->load_type == PL_CHARLIE ) chl_set( pl_w, no ) ;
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
	if( pl_w->load_type == PL_BLACKHEART ) blk_set( pl_w, no ) ;
	if( pl_w->load_type == PL_ZANGIEF ) zan_sfa_set( pl_w, no ) ;
	if( pl_w->load_type == PL_DHALSIM ) dhal_sfa_set( pl_w, no ) ;
	if( pl_w->load_type == PL_RYU ) ryu_sfa_set( pl_w, no ) ;
	if( pl_w->load_type == PL_KEN ) ken_sfa_set( pl_w, no ) ;
	if( pl_w->load_type == PL_CHUN_LI ) chun_sfa_set( pl_w, no ) ;
}

/*==============================================================*/
/*			Mediums mod: the MvC2 newcomers' medium specials.	*/
/*			MP or MK comes through as the light strength, so	*/
/*			the button itself is looked at, as psy_med does		*/
/*==============================================================*/
int mod_med_on( PLAYER_WORK *pl_w )
{
	return !pl_w->cpu_flag && mod_ultimate( pl_w->load_type ) && !mod_switch( pl_w->pl_no, MOD_SW_NO_MED ) ;
}

int mod_med( PLAYER_WORK *pl_w )
{
	Uint16 sw ;

	if( !mod_med_on( pl_w ) || pl_w->atck_level ) return 0 ;
	sw = ( pl_w->pl_sw_new ^ pl_w->pl_sw_old ) | pl_w->pl_sw_now ;
	if( pl_w->atck_pk ) return ( sw & KEY_MK ) && !( sw & KEY_LK_REAL ) ;
	return ( sw & KEY_MP ) && !( sw & KEY_LP_REAL ) ;
}
