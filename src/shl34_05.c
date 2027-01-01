/* mediums mod: Sentinel's effect 05, X-Men: Children of the Atom's (its objects 0xE4, 0xE8, 0x120 and 0x160): the
   missiles of standing and crouching MP and crouching HP, their smoke, the big explosion, standing MK's grenades and the
   steam. Their drawings are animations 31 to 38 of his specials (mod_moves.c's sen_set); everything here is the
   game's own numbers, so netplay's two sides play it alike with the zip or without. */
#include "player.h"
#include "vec.h"
#include "hit_work.h"
#include "work.h"
#include "sound.h"
#include "hit.h"
#include "effect.h"
#include "burst_ef.h"
#include "pl_char.h"
#include "pl34_def.h"

/* the kinds (shl34_05_set's no) */
enum { S5_MP_A, S5_MP_B, S5_CMP_A, S5_CMP_B, S5_HP, S5_SMOKE, S5_BOOM, S5_GRENADE, S5_STEAM_L, S5_STEAM_R, S5_SPARK, S5_OVAL, S5_FIST } ;
/* Build 14: the HP throw's fist and its links (COTA 11,25-30: objects at 0xCDE4 (the fist) and 0xC6E4.. (the links), read off
   the recomp's RAM, Psylocke held): by aim (ground down / straight / up, then air), the frame it comes out (from the aim's
   first frame), its rows; each row the fist and three links: the picture (Char 21 anim, 0 none), its frame, dots forward and
   down from him */
static const struct { Uint8 start, n ; Uint16 first ; } s5_fist_aim[6] = { { 18, 18, 0 }, { 18, 15, 18 }, { 18, 24, 33 }, { 18, 18, 57 }, { 18, 17, 75 }, { 16, 20, 92 } } ;
static const Sint16 s5_fist_row[112][4][4] = {
	{ { 44, 0, 120, -72 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
	{ { 44, 0, 138, -58 }, { 50, 0, 116, -73 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
	{ { 44, 0, 139, -44 }, { 50, 1, 116, -73 }, { 50, 1, 148, -48 }, { 0, 0, 0, 0 } },
	{ { 44, 0, 139, -29 }, { 50, 1, 116, -73 }, { 50, 1, 148, -48 }, { 0, 0, 0, 0 } },
	{ { 44, 0, 139, -29 }, { 50, 0, 116, -73 }, { 50, 0, 148, -48 }, { 0, 0, 0, 0 } },
	{ { 44, 0, 139, -29 }, { 50, 0, 116, -73 }, { 50, 0, 148, -48 }, { 0, 0, 0, 0 } },
	{ { 44, 1, 139, -29 }, { 50, 1, 116, -73 }, { 50, 1, 148, -48 }, { 0, 0, 0, 0 } },
	{ { 47, 0, 175, -29 }, { 50, 1, 116, -73 }, { 50, 1, 148, -48 }, { 0, 0, 0, 0 } },
	{ { 47, 0, 165, -36 }, { 50, 0, 116, -73 }, { 50, 0, 148, -48 }, { 0, 0, 0, 0 } },
	{ { 47, 0, 155, -45 }, { 50, 0, 116, -73 }, { 50, 0, 148, -48 }, { 0, 0, 0, 0 } },
	{ { 47, 1, 144, -53 }, { 50, 1, 116, -73 }, { 50, 0, 148, -48 }, { 0, 0, 0, 0 } },
	{ { 47, 1, 133, -61 }, { 50, 1, 116, -73 }, { 50, 0, 148, -48 }, { 0, 0, 0, 0 } },
	{ { 47, 1, 122, -71 }, { 50, 0, 116, -73 }, { 50, 0, 148, -48 }, { 0, 0, 0, 0 } },
	{ { 47, 1, 110, -72 }, { 50, 0, 116, -73 }, { 50, 0, 148, -48 }, { 0, 0, 0, 0 } },
	{ { 47, 0, 120, -72 }, { 50, 0, 116, -73 }, { 50, 0, 148, -48 }, { 0, 0, 0, 0 } },
	{ { 47, 0, 120, -72 }, { 50, 0, 116, -73 }, { 50, 0, 148, -48 }, { 0, 0, 0, 0 } },
	{ { 47, 0, 120, -72 }, { 50, 0, 116, -73 }, { 50, 0, 148, -48 }, { 0, 0, 0, 0 } },
	{ { 47, 0, 120, -72 }, { 50, 0, 116, -73 }, { 50, 0, 148, -48 }, { 0, 0, 0, 0 } },
	{ { 43, 0, 130, -94 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
	{ { 43, 0, 152, -94 }, { 49, 0, 124, -94 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
	{ { 43, 0, 172, -94 }, { 49, 1, 124, -94 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
	{ { 43, 0, 172, -94 }, { 49, 1, 124, -94 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
	{ { 43, 0, 172, -94 }, { 49, 0, 124, -94 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
	{ { 43, 0, 172, -94 }, { 49, 0, 124, -94 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
	{ { 46, 0, 175, -94 }, { 49, 1, 124, -94 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
	{ { 46, 0, 162, -94 }, { 49, 1, 124, -94 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
	{ { 46, 0, 149, -94 }, { 49, 0, 124, -94 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
	{ { 46, 1, 135, -94 }, { 49, 0, 124, -94 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
	{ { 46, 1, 121, -94 }, { 49, 0, 124, -94 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
	{ { 46, 1, 130, -94 }, { 49, 0, 124, -94 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
	{ { 46, 1, 130, -94 }, { 49, 0, 124, -94 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
	{ { 46, 0, 130, -94 }, { 49, 0, 124, -94 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
	{ { 46, 0, 130, -94 }, { 49, 0, 124, -94 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
	{ { 45, 0, 87, -141 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
	{ { 45, 0, 97, -149 }, { 51, 0, 87, -143 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
	{ { 45, 0, 107, -157 }, { 51, 1, 87, -143 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
	{ { 45, 0, 118, -165 }, { 51, 1, 87, -143 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
	{ { 45, 0, 129, -174 }, { 51, 0, 87, -143 }, { 51, 0, 119, -168 }, { 0, 0, 0, 0 } },
	{ { 45, 0, 140, -183 }, { 51, 0, 87, -143 }, { 51, 0, 119, -168 }, { 0, 0, 0, 0 } },
	{ { 45, 1, 151, -191 }, { 51, 1, 87, -143 }, { 51, 1, 119, -168 }, { 51, 1, 151, -193 } },
	{ { 45, 1, 151, -202 }, { 51, 1, 87, -143 }, { 51, 1, 119, -168 }, { 51, 1, 151, -193 } },
	{ { 45, 1, 151, -202 }, { 51, 0, 87, -143 }, { 51, 0, 119, -168 }, { 51, 0, 151, -193 } },
	{ { 45, 1, 151, -202 }, { 51, 0, 87, -143 }, { 51, 0, 119, -168 }, { 51, 0, 151, -193 } },
	{ { 45, 1, 151, -202 }, { 51, 1, 87, -143 }, { 51, 1, 119, -168 }, { 51, 1, 151, -193 } },
	{ { 48, 0, 164, -202 }, { 51, 1, 87, -143 }, { 51, 1, 119, -168 }, { 51, 1, 151, -193 } },
	{ { 48, 0, 154, -193 }, { 51, 0, 87, -143 }, { 51, 0, 119, -168 }, { 51, 0, 151, -193 } },
	{ { 48, 0, 144, -186 }, { 51, 0, 87, -143 }, { 51, 0, 119, -168 }, { 51, 0, 151, -193 } },
	{ { 48, 1, 133, -177 }, { 51, 1, 87, -143 }, { 51, 1, 119, -168 }, { 51, 0, 151, -193 } },
	{ { 48, 1, 122, -168 }, { 51, 1, 87, -143 }, { 51, 1, 119, -168 }, { 51, 0, 151, -193 } },
	{ { 48, 1, 111, -160 }, { 51, 0, 87, -143 }, { 51, 1, 119, -168 }, { 51, 0, 151, -193 } },
	{ { 48, 1, 99, -151 }, { 51, 0, 87, -143 }, { 51, 1, 119, -168 }, { 51, 0, 151, -193 } },
	{ { 48, 0, 87, -141 }, { 51, 0, 87, -143 }, { 51, 1, 119, -168 }, { 51, 0, 151, -193 } },
	{ { 48, 0, 75, -141 }, { 51, 0, 87, -143 }, { 51, 1, 119, -168 }, { 51, 0, 151, -193 } },
	{ { 48, 0, 87, -141 }, { 51, 0, 87, -143 }, { 51, 1, 119, -168 }, { 51, 0, 151, -193 } },
	{ { 48, 0, 87, -141 }, { 51, 0, 87, -143 }, { 51, 1, 119, -168 }, { 51, 0, 151, -193 } },
	{ { 48, 1, 87, -141 }, { 51, 0, 87, -143 }, { 51, 1, 119, -168 }, { 51, 0, 151, -193 } },
	{ { 48, 1, 87, -141 }, { 51, 0, 87, -143 }, { 51, 1, 119, -168 }, { 51, 0, 151, -193 } },
	{ { 44, 0, 80, -82 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
	{ { 44, 0, 98, -68 }, { 50, 0, 77, -84 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
	{ { 44, 0, 116, -54 }, { 50, 1, 77, -84 }, { 50, 1, 109, -59 }, { 0, 0, 0, 0 } },
	{ { 44, 0, 116, -39 }, { 50, 1, 77, -84 }, { 50, 1, 109, -59 }, { 0, 0, 0, 0 } },
	{ { 44, 0, 116, -39 }, { 50, 0, 77, -84 }, { 50, 0, 109, -59 }, { 0, 0, 0, 0 } },
	{ { 44, 0, 116, -39 }, { 50, 0, 77, -84 }, { 50, 0, 109, -59 }, { 0, 0, 0, 0 } },
	{ { 44, 1, 116, -39 }, { 50, 1, 77, -84 }, { 50, 1, 109, -59 }, { 0, 0, 0, 0 } },
	{ { 47, 0, 135, -39 }, { 50, 1, 77, -84 }, { 50, 1, 109, -59 }, { 0, 0, 0, 0 } },
	{ { 47, 0, 125, -46 }, { 50, 0, 77, -84 }, { 50, 0, 109, -59 }, { 0, 0, 0, 0 } },
	{ { 47, 0, 115, -55 }, { 50, 0, 77, -84 }, { 50, 0, 109, -59 }, { 0, 0, 0, 0 } },
	{ { 47, 1, 104, -63 }, { 50, 1, 77, -84 }, { 50, 0, 109, -59 }, { 0, 0, 0, 0 } },
	{ { 47, 1, 93, -71 }, { 50, 1, 77, -84 }, { 50, 0, 109, -59 }, { 0, 0, 0, 0 } },
	{ { 47, 1, 82, -81 }, { 50, 0, 77, -84 }, { 50, 0, 109, -59 }, { 0, 0, 0, 0 } },
	{ { 47, 1, 70, -82 }, { 50, 0, 77, -84 }, { 50, 0, 109, -59 }, { 0, 0, 0, 0 } },
	{ { 47, 0, 80, -82 }, { 50, 0, 77, -84 }, { 50, 0, 109, -59 }, { 0, 0, 0, 0 } },
	{ { 47, 0, 80, -82 }, { 50, 0, 77, -84 }, { 50, 0, 109, -59 }, { 0, 0, 0, 0 } },
	{ { 47, 0, 80, -82 }, { 50, 0, 77, -84 }, { 50, 0, 109, -59 }, { 0, 0, 0, 0 } },
	{ { 47, 0, 80, -82 }, { 50, 0, 77, -84 }, { 50, 0, 109, -59 }, { 0, 0, 0, 0 } },
	{ { 43, 0, 97, -105 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
	{ { 43, 0, 119, -105 }, { 49, 0, 92, -106 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
	{ { 43, 0, 142, -105 }, { 49, 1, 92, -106 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
	{ { 43, 0, 149, -105 }, { 49, 1, 92, -106 }, { 49, 1, 156, -106 }, { 0, 0, 0, 0 } },
	{ { 43, 0, 149, -105 }, { 49, 0, 92, -106 }, { 49, 0, 156, -106 }, { 0, 0, 0, 0 } },
	{ { 43, 0, 149, -105 }, { 49, 0, 92, -106 }, { 49, 0, 156, -106 }, { 0, 0, 0, 0 } },
	{ { 43, 1, 149, -105 }, { 49, 1, 92, -106 }, { 49, 1, 156, -106 }, { 0, 0, 0, 0 } },
	{ { 46, 0, 165, -105 }, { 49, 1, 92, -106 }, { 49, 1, 156, -106 }, { 0, 0, 0, 0 } },
	{ { 46, 0, 152, -105 }, { 49, 0, 92, -106 }, { 49, 1, 156, -106 }, { 0, 0, 0, 0 } },
	{ { 46, 0, 139, -105 }, { 49, 0, 92, -106 }, { 49, 1, 156, -106 }, { 0, 0, 0, 0 } },
	{ { 46, 1, 125, -105 }, { 49, 1, 92, -106 }, { 49, 1, 156, -106 }, { 0, 0, 0, 0 } },
	{ { 46, 1, 111, -105 }, { 49, 1, 92, -106 }, { 49, 1, 156, -106 }, { 0, 0, 0, 0 } },
	{ { 46, 1, 96, -105 }, { 49, 1, 92, -106 }, { 49, 1, 156, -106 }, { 0, 0, 0, 0 } },
	{ { 46, 1, 97, -105 }, { 49, 1, 92, -106 }, { 49, 1, 156, -106 }, { 0, 0, 0, 0 } },
	{ { 46, 0, 97, -105 }, { 49, 1, 92, -106 }, { 49, 1, 156, -106 }, { 0, 0, 0, 0 } },
	{ { 46, 0, 97, -105 }, { 49, 1, 92, -106 }, { 49, 1, 156, -106 }, { 0, 0, 0, 0 } },
	{ { 46, 0, 97, -105 }, { 49, 1, 92, -106 }, { 49, 1, 156, -106 }, { 0, 0, 0, 0 } },
	{ { 45, 0, 85, -141 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
	{ { 45, 0, 95, -149 }, { 51, 0, 83, -138 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
	{ { 45, 0, 105, -157 }, { 51, 1, 83, -138 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
	{ { 45, 0, 116, -165 }, { 51, 1, 83, -138 }, { 0, 0, 0, 0 }, { 0, 0, 0, 0 } },
	{ { 45, 0, 127, -174 }, { 51, 0, 83, -138 }, { 51, 0, 115, -163 }, { 0, 0, 0, 0 } },
	{ { 45, 0, 128, -183 }, { 51, 0, 83, -138 }, { 51, 0, 115, -163 }, { 0, 0, 0, 0 } },
	{ { 45, 1, 128, -183 }, { 51, 1, 83, -138 }, { 51, 1, 115, -163 }, { 0, 0, 0, 0 } },
	{ { 45, 1, 128, -183 }, { 51, 1, 83, -138 }, { 51, 1, 115, -163 }, { 0, 0, 0, 0 } },
	{ { 45, 1, 128, -183 }, { 51, 0, 83, -138 }, { 51, 0, 115, -163 }, { 0, 0, 0, 0 } },
	{ { 48, 0, 138, -183 }, { 51, 0, 83, -138 }, { 51, 0, 115, -163 }, { 0, 0, 0, 0 } },
	{ { 48, 0, 128, -175 }, { 51, 1, 83, -138 }, { 51, 1, 115, -163 }, { 0, 0, 0, 0 } },
	{ { 48, 0, 118, -166 }, { 51, 1, 83, -138 }, { 51, 1, 115, -163 }, { 0, 0, 0, 0 } },
	{ { 48, 1, 107, -159 }, { 51, 0, 83, -138 }, { 51, 1, 115, -163 }, { 0, 0, 0, 0 } },
	{ { 48, 1, 96, -150 }, { 51, 0, 83, -138 }, { 51, 1, 115, -163 }, { 0, 0, 0, 0 } },
	{ { 48, 1, 85, -141 }, { 51, 0, 83, -138 }, { 51, 1, 115, -163 }, { 0, 0, 0, 0 } },
	{ { 48, 1, 73, -141 }, { 51, 0, 83, -138 }, { 51, 1, 115, -163 }, { 0, 0, 0, 0 } },
	{ { 48, 0, 85, -141 }, { 51, 0, 83, -138 }, { 51, 1, 115, -163 }, { 0, 0, 0, 0 } },
	{ { 48, 0, 85, -141 }, { 51, 0, 83, -138 }, { 51, 1, 115, -163 }, { 0, 0, 0, 0 } },
	{ { 48, 0, 85, -141 }, { 51, 0, 83, -138 }, { 51, 1, 115, -163 }, { 0, 0, 0, 0 } },
	{ { 48, 0, 85, -141 }, { 51, 0, 83, -138 }, { 51, 1, 115, -163 }, { 0, 0, 0, 0 } },
} ;

/* the fist's row now: sub = aim * 4 + piece; timer0 the row */
static void s5_fist_put( PLAYER_WORK *ew )
{
	PLAYER_WORK *top = ew->master_w ;
	int aim = ew->routine_1 >> 2, j = ew->routine_1 & 3 ;
	const Sint16 *r = s5_fist_row[s5_fist_aim[aim].first + ew->timer0][j] ;
	Float fwd = top->disp_dir ? 1.0f : -1.0f ;

	if( !r[0] || ( j && r[2] >= s5_fist_row[s5_fist_aim[aim].first + ew->timer0][0][2] ) ){	/* Build 16: a link only behind the fist (none left ahead of it on the way back) */
		ew->disp_flag = 0 ;
		return ;
	}
	if( ew->routine_2 != r[0] || ew->routine_3 != r[1] ){
		ew->routine_2 = ( Uint8 )r[0] ;
		ew->routine_3 = ( Uint8 )r[1] ;
		pl_char_set2( ew, 21, ( Sint8 )r[0], r[1] ) ;
	}
	ew->disp_flag = 1 ;
	ew->disp_dir = top->disp_dir ;
	ew->pos.x = top->pos.x + fwd * DOT_X( ( Float )r[2] ) ;
	ew->pos.y = top->pos.y - DOT_Y( ( Float )r[3] ) ;
}

/* the missiles: speed and its growth forward and down, the animation (COTA's spawn table 042640, subs 4-10) */
static const struct { Float sx, ax, sy, ay ; Uint8 anim ; } s5_missile[5] = {
	{ 10.0f, 0.5f, 5.0f, 0.25f, 31 }, { 10.0f, 0.5f, 5.0f, 0.25f, 32 },
	{ 12.0f, 0.5f, 5.0f, 0.25f, 31 }, { 12.0f, 0.5f, 5.0f, 0.25f, 32 },
	{ 6.0f, 0.09375f, 0.0f, 0.0f, 33 },
} ;
/* where MP's missiles wait: at the hand, by the place his frame marks (COTA's table 042710, by its $27; dots forward and
   up). The crouching HP one from him, as before (124, 67) */
static const Sint16 s5_hand[4][5][2] = {
	{ { 57, 108 }, { 54, 108 }, { 57, 108 }, { 54, 109 }, { 52, 108 } },
	{ { 84, 99 }, { 83, 99 }, { 84, 99 }, { 81, 100 }, { 78, 101 } },
	{ { 60, 67 }, { 57, 67 }, { 60, 67 }, { 57, 68 }, { 55, 67 } },
	{ { 87, 62 }, { 86, 62 }, { 87, 62 }, { 84, 63 }, { 82, 64 } },
} ;
#define S5_HAND( top )	( ( ( PL34_LOCAL_W * )( top )->tlocal )->unk_07 )
#define S5_LAUNCH( top )	( ( ( PL34_LOCAL_W * )( top )->tlocal )->unk_02[1] )

static void s5_at_hand( PLAYER_WORK *ew, PLAYER_WORK *top )
{
	int i = S5_HAND( top ) > 4 ? 4 : S5_HAND( top ) ;
	Float fwd = top->disp_dir ? 1.0f : -1.0f ;

	ew->pos.x = top->pos.x + fwd * DOT_X( ( Float )s5_hand[ew->routine_0][i][0] ) ;
	ew->pos.y = top->pos.y + DOT_Y( ( Float )s5_hand[ew->routine_0][i][1] ) ;
	ew->disp_dir = top->disp_dir ;
}
/* the grenades (COTA's table at 046732): forward, up, the frames hidden first */
static const Uint8 s5_grenade[7][3] = {
	{ 59, 16, 1 }, { 91, 36, 3 }, { 121, 77, 5 }, { 118, 118, 7 }, { 111, 155, 10 }, { 94, 163, 18 }, { 74, 140, 24 },
} ;

static void shl34_05_main( PLAYER_WORK *ew ) ;

/****************************************************************/
/*	no: the kind; sub: the grenade's place in the table		*/
/****************************************************************/
PLAYER_WORK *shl34_05_set( PLAYER_WORK *pl_w, Uint8 no, Uint8 sub, Float x, Float y )
{
	PLAYER_WORK *ew, *top = pl_w->master_w ? pl_w->master_w : pl_w ;
	Float fwd ;

	if( !( ew = work_get( 0, CHAIN_SHL, LIST_TOP ) ) ) return ew ;
	ew->jmp_addr = shl34_05_main ;
	ew->master_w = top ;
	ew->ef_w = top ;
	ew->ef_no = 0x3405 ;
	CHAR_PART_COPY( ew, top ) ;
	ew->disp_flag = 1 ;
	ew->pl_no = top->pl_no ;
	ew->pl_type = top->pl_type ;
	ew->atck_level = top->atck_level ;
	ew->work_no = top->work_no ;
	ew->col_cnt = top->col_cnt ;
	ew->scale = top->scale ;
	ew->prio = top->prio ;
	ew->disp_dir = top->disp_dir ;	/* not pl_dir: past an effect's work (WORK_SIZE 0x1d0, pl_dir 0x1d2) it is the next work's pl_no */
	ew->routine_0 = no ;
	ew->routine_1 = sub ;
	ew->timer0 = 0 ;
	ew->atck_flag = 0 ;
	ew->dm_flag = 0 ;
	fwd = top->disp_dir ? 1.0f : -1.0f ;
	ew->spd.x = ew->spd.y = ew->acc.x = ew->acc.y = 0.0f ;
	if( no <= S5_HP ){
		if( no == S5_HP ){
			ew->pos.x = top->pos.x + fwd * DOT_X( 124.0f ) ;
			ew->pos.y = top->pos.y + DOT_Y( 67.0f ) ;
			ew->routine_2 = 2 ;	/* flies at once */
		} else {
			s5_at_hand( ew, top ) ;
			ew->routine_2 = 0 ;	/* waits at the hand (COTA 04226E) */
			ew->sub_prio = ( no & 1 ) ? 1 : -1 ;	/* COTA $44: the first behind him, the second in front */
		}
		ew->spd.x = fwd * DOT_X( s5_missile[no].sx ) ;
		ew->acc.x = fwd * DOT_X( s5_missile[no].ax ) ;
		ew->spd.y = -DOT_Y( s5_missile[no].sy ) ;
		ew->acc.y = -DOT_Y( s5_missile[no].ay ) ;
		BODY_SIZE_SET( ew, 0x8080808 ) ;
		ew->atck_flag = HIT_ON | HIT_OBJ ;	/* COTA: its boxes on from the start ($83/$84 0x44) */
		ew->dm_flag = HIT_ON | HIT_OBJ ;
		ew->atck_no = no == S5_HP ? PL34_AT_MISSILE_HP : no >= S5_CMP_A ? ATCK_CROUCH_MP : ATCK_STAND_MP ;
		HIT_RESET( ew ) ;
		if( no != S5_HP ) ew->atck_flag = ew->dm_flag = 0 ;	/* Build 16 (the user's call): no box while held in his arm, on from its launch */
		pl_char_set( ew, 21, s5_missile[no].anim ) ;
	} else if( no == S5_FIST ){	/* Build 14: the HP throw's fist and links, show only */
		ew->routine_2 = ew->routine_3 = 0xff ;
		ew->sub_prio = -2 ;
		s5_fist_put( ew ) ;
	} else if( no == S5_GRENADE ){
		ew->pos.x = top->pos.x + fwd * DOT_X( ( Float )s5_grenade[sub][0] ) ;
		ew->pos.y = top->pos.y + DOT_Y( ( Float )s5_grenade[sub][1] ) ;
		ew->spd.y = DOT_Y( 0.5f ) ;
		ew->atck_no = PL34_AT_GRENADE ;
		ew->disp_flag = 0 ;
		pl_char_set( ew, 21, 36 ) ;
	} else {
		ew->pos.x = x ;
		ew->pos.y = y ;
		if( no == S5_STEAM_L ) ew->sub_prio = -1 ;	/* COTA 0441D8: the left one behind him, the right one in front */
		if( no == S5_STEAM_R ) ew->sub_prio = 1 ;
		pl_char_set( ew, 21, no == S5_SMOKE ? 34 : no == S5_BOOM ? 35 : no == S5_STEAM_L ? 37 : no == S5_STEAM_R ? 38 :
			no == S5_SPARK ? 39 + sub % 3 : 42 ) ;	/* the sparks when he is hit, the win pose's oval */
	}
	return ew ;
}

/*==============================================================*/
static void s5_free( PLAYER_WORK *ew )
{
	if( ew->routine_0 == 0xff ) return ;	/* already given back */
	ew->disp_flag = 0 ;
	ew->atck_flag = 0 ;
	ew->dm_flag = 0 ;
	ew->routine_0 = 0xff ;
	Push_work( ew ) ;
}

/* a missile's end: this game's explosion (as its other shots: the burst of sparks, flash, ring and smoke, 0xc9; the
   crouching HP one the big one, 0x179, as Sentinel's entrance and the drones' bombs), and COTA's blow-up sound */
static void s5_blow( PLAYER_WORK *ew )
{
	burst_set( ew->master_w, &ew->pos, 1, ew->routine_0 == S5_HP ? 0x179 : 0xc9 ) ;
	pl_se_req( ew->master_w, 73 ) ;	/* Build 14: the blow-up's sound on COTA's frame (COTA 0x303, a shared explosion): this game's explosion, 73 */
	s5_free( ew ) ;
}

static int s5_mp_state( PLAYER_WORK *pl_w )	/* standing or crouching MP's animations: COTA's $a0 0x20 */
{
	return ( pl_w->char_no.b.grp == Char_Stand_P || pl_w->char_no.b.grp == Char_Crouch_P ) && pl_w->char_no.b.no == 1
		|| pl_w->char_no.b.grp == Char_Extra && pl_w->char_no.b.no >= 5 && pl_w->char_no.b.no <= 10 ;
}

static void s5_missile_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w = ew->master_w ;

	if( ew->hit_flag || ew->hit_box_no ){
		s5_blow( ew ) ;
		return ;
	}
	switch( ew->routine_2 ){
	case 0:	/* waiting at the hand (COTA 042280): gone if he leaves MP; let go by his $303 bit (the first 0, the second 1) */
		if( pl_w->routine_1 != PL_NORM || !s5_mp_state( pl_w ) ){
			s5_free( ew ) ;
			return ;
		}
		if( S5_LAUNCH( pl_w ) & ( 1 << ( ew->routine_0 & 1 ) ) ){
			ew->routine_2 = 1 ;
			ew->timer0 = 0 ;
		} else s5_at_hand( ew, pl_w ) ;
		hit_work_set( ew ) ;
		return ;
	case 1:	/* let go (COTA 042312): its animation runs where it is till its frame marked 0x80 (13 frames), then it flies
		   with COTA's sound 0x17e */
		pl_char_move( ew ) ;
		if( ++ew->timer0 >= 12 ){	/* Build 14: 12 (recomp: 22,21 + 12; it was a frame late) */
			ew->routine_2 = 2 ;
			ew->timer0 = 0 ;
			ew->atck_flag = HIT_ON | HIT_OBJ ;	/* Build 16: its boxes from here */
			ew->dm_flag = HIT_ON | HIT_OBJ ;
			mvc1_snd_req( 0x17e ) ;
		}
		hit_work_set( ew ) ;
		return ;
	}
	if( !( ew->pos.y > pl_w->ground_y ) ){
		ew->pos.y = pl_w->ground_y ;
		s5_blow( ew ) ;
		return ;
	}
	if( ++ew->timer0 > 90 ){	/* gone off the screen */
		s5_free( ew ) ;
		return ;
	}
	ew->pos.x += ew->spd.x ;
	ew->spd.x += ew->acc.x ;
	ew->pos.y += ew->spd.y ;
	ew->spd.y += ew->acc.y ;
	if( !( ew->timer0 & 3 ) && vs_sys_work.burst_cnt < 4 ){	/* the trail: this game's small puff (0x409), leaving room for real bursts */
		VEC3 p = ew->pos ;
		p.x -= ew->spd.x * 2.0f ;
		p.y -= ew->spd.y * 2.0f ;
		burst_set( pl_w, &p, 1, 0x409 ) ;
	}
	pl_char_move( ew ) ;
	hit_work_set( ew ) ;
}

/* the grenades last as long as the kick. The user's call: they hit only when the kick misses or is guarded (the kick itself
   hits with this game's s.HK launcher boxes and row, for the air combo); then each its own row, PL34_AT_GRENADE */
static void s5_grenade_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w = ew->master_w ;
	int sub = ew->routine_1, t = ++ew->timer0, live = t - s5_grenade[sub][2], kick = t + 7 ;

	if( !( ( pl_w->char_no.b.grp == Char_Stand_K && pl_w->char_no.b.no == 1 ) || ( pl_w->char_no.b.grp == Char_Extra && pl_w->char_no.b.no == 0 ) ) ){
		s5_free( ew ) ;
		return ;
	}
	if( live < 0 ) return ;
	if( live == 0 ){
		ew->disp_flag = 1 ;
		pl_char_set( ew, 21, 36 ) ;	/* (Build 14: no sound here; COTA has none) */
	}
	if( live >= 8 ){
		pl_se_req( pl_w, 73 ) ;	/* Build 14: each grenade's burst sound on COTA's frame (COTA 0x303, shared): this game's explosion, 73 */
		burst_set( pl_w, &ew->pos, 1, 0x409 ) ;	/* this game's puff (Build 14: all seven, up to the bursts' own limit) */
		s5_free( ew ) ;
		return ;
	}
	if( ew->hit_flag & HR_HIT ){	/* it has hit or been guarded: it blows up there, as this game's shots do */
		burst_set( pl_w, &ew->pos, 1, 0xc9 ) ;
		s5_free( ew ) ;
		return ;
	}
	ew->pos.y += ew->spd.y ;
	pl_char_move( ew ) ;
	/* the kick guarded, or its active frames (to its 24th) over without a hit */
	if( ( pl_w->hit_flag & HR_GUARD ) || ( kick > 24 && !( pl_w->hit_flag & HR_HIT ) ) ){
		ew->atck_no = PL34_AT_GRENADE ;
		if( !ew->atck_flag ){
			ew->atck_flag = HIT_ON | HIT_OBJ ;
			HIT_RESET( ew ) ;
		}
		hit_work_set( ew ) ;
	} else ew->atck_flag = 0 ;
}

static void shl34_05_main( PLAYER_WORK *ew )
{
	switch( ew->routine_0 ){
	case S5_MP_A : case S5_MP_B : case S5_CMP_A : case S5_CMP_B : case S5_HP :
		s5_missile_move( ew ) ;
		break ;
	case S5_GRENADE :
		s5_grenade_move( ew ) ;
		break ;
	case S5_FIST :	/* its rows from the turn it came out (players move first: row 0 the same turn); gone with the throw */
		if( ew->master_w->routine_1 != PL_CATCH || ew->timer0 >= s5_fist_aim[ew->routine_1 >> 2].n ){
			s5_free( ew ) ;
			break ;
		}
		s5_fist_put( ew ) ;
		ew->timer0 ++ ;
		break ;
	case 0xff :
		break ;
	default :	/* smoke, explosion, steam: once through */
		if( pl_char_move( ew ) < 0 ) s5_free( ew ) ;
		break ;
	}
}

/*==============================================================*/
/*	End of File.												*/
