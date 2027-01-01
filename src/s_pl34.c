/* Sentinel (character 34): command checks, normal attacks, appearance, win and lose poses, special
   moves and hyper combos, throws and the partner moves. */
#include "player.h"
#include "nl.h"
#include "vec.h"
#include "libc.h"
#include "scr.h"
#include "vs_sys.h"
#include "work.h"
#include "sound.h"
#include "hit.h"
#include "effect.h"
#include "burst_ef.h"
#include "pl_com.h"
#include "pl_dmg.h"
#include "pl_sub.h"
#include "pl_act.h"
#include "pl_char.h"
#include "pl_color.h"
#include "pl34_def.h"

void pl34_main( PLAYER_WORK *pl_w );
void pl34_com_ck( PLAYER_WORK *pl_w );
void pl34_atck_set( PLAYER_WORK *pl_w );
void pl34_atck( PLAYER_WORK *pl_w );
void pl34_dash( PLAYER_WORK *pl_w );
void pl34_noki( PLAYER_WORK *pl_w );
void pl34_appear( PLAYER_WORK *pl_w );
void pl34_win( PLAYER_WORK *pl_w );
void pl34_sp_atck( PLAYER_WORK *pl_w );
PLAYER_WORK *pl34_catch_ck( PLAYER_WORK *pl_w );
void pl34_catch_set( PLAYER_WORK *pl_w );
void pl34_catch( PLAYER_WORK *pl_w );
void pl34_hold( PLAYER_WORK *pl_w );
int pl34_delay_ck( PLAYER_WORK *pl_w );
void pl34_t_kick( PLAYER_WORK *pl_w );
void pl34_upper( PLAYER_WORK *pl_w );
void pl34_sp_unison( PLAYER_WORK *pl_w );
void pl34_sp_gattai( PLAYER_WORK *pl_w );
void pl34_sp_assist( PLAYER_WORK *pl_w );
void pl34_sp_zero( PLAYER_WORK *pl_w );
void pl34_tlocal_init( PLAYER_WORK *pl_w );

/* each attack's table: standing and crouching, jumping, super jumping */
static Sint8 lp_tbl[4] = {  1,  2,  1,  2 } ;
static Sint8 mp_tbl[4] = { -1, -1, -1, -1 } ;
static Sint8 hp_tbl[4] = { -1, -1, -1, -1 } ;
static Sint8 lk_tbl[4] = {  1,  2,  1,  2 } ;
static Sint8 mk_tbl[4] = { -1, -1, -1, -1 } ;
static Sint8 hk_tbl[4] = { -1, -1, -1, -1 } ;
static Sint8 j_lp_tbl[4] = {  1,  2,  1,  2 } ;
static Sint8 j_mp_tbl[4] = { -1, -1, -1, -1 } ;
static Sint8 j_hp_tbl[4] = { -1, -1, -1, -1 } ;
static Sint8 j_lk_tbl[4] = {  1,  2,  1,  2 } ;
static Sint8 j_mk_tbl[4] = { -1, -1, -1, -1 } ;
static Sint8 j_hk_tbl[4] = { -1, -1, -1, -1 } ;
static Sint8 sj_lp_tbl[4] = {  1,  2,  0,  2 } ;
static Sint8 sj_mp_tbl[4] = { -1,  2,  1,  2 } ;
static Sint8 sj_hp_tbl[4] = { -1, -1, -1,  2 } ;
static Sint8 sj_lk_tbl[4] = {  1,  2,  1,  2 } ;
static Sint8 sj_mk_tbl[4] = { -1,  2, -1,  2 } ;
static Sint8 sj_hk_tbl[4] = { -1, -1, -1, -1 } ;

/* commands: time or steps, kind, the special move, then the stick and buttons */
static Uint16 com_plasma[] = { 3, COM_GROUND | COM_HYPER | COM_ALL_SW, pl34_sp_plasma, 0, KEY_DOWN, KEY_DOWN | KEY_FORWARD, KEY_FORWARD, KEY_PUNCH } ;	/* Plasma Storm */
static Uint16 com_rocket2[] = { 3, COM_GROUND, pl34_sp_rocket2, 0, KEY_FORWARD, KEY_DOWN, KEY_DOWN | KEY_FORWARD, KEY_PUNCH } ;	/* Rocket Punch */
static Uint16 com_j_rocket2[] = { 3, COM_AIR, pl34_sp_rocket2, 0, KEY_FORWARD, KEY_DOWN, KEY_DOWN | KEY_FORWARD, KEY_PUNCH } ;	/* Rocket Punch */
static Uint16 com_rocket[] = { 3, COM_GROUND, pl34_sp_rocket, 0, KEY_DOWN, KEY_DOWN | KEY_FORWARD, KEY_FORWARD, KEY_PUNCH } ;	/* Rocket Punch */
static Uint16 com_j_rocket[] = { 3, COM_AIR, pl34_sp_rocket, 0, KEY_DOWN, KEY_DOWN | KEY_FORWARD, KEY_FORWARD, KEY_PUNCH } ;	/* Rocket Punch */
static Uint16 com_force[] = { 3, COM_GROUND, pl34_sp_force, 0, KEY_DOWN, KEY_DOWN | KEY_FORWARD, KEY_FORWARD, KEY_KICK } ;	/* Sentinel Force */
static Uint16 com_fly[] = { 3, COM_ALL_SW, pl34_sp_fly, 0, KEY_DOWN, KEY_DOWN | KEY_BACK, KEY_BACK, KEY_KICK } ;	/* Flight */
static Uint16 com_hforce[] = { 3, COM_GROUND | COM_HYPER | COM_ALL_SW, pl34_sp_hforce, 0, KEY_DOWN, KEY_DOWN | KEY_FORWARD, KEY_FORWARD, KEY_KICK } ;	/* Hyper Sentinel Force */
static Uint16 com_hdrive[] = { 3, COM_AIR | COM_HYPER | COM_ALL_SW, pl34_sp_hdrive, 0, KEY_DOWN, KEY_DOWN | KEY_FORWARD, KEY_FORWARD, KEY_PUNCH } ;	/* Hard Drive (hyper) */

static void ( *pl34_tbl[28])( PLAYER_WORK *pl_w ) = {
	pl34_main,
	pl34_com_ck,
	pl34_atck_set,
	pl34_atck,
	pl34_dash,
	pl34_noki,
	pl34_appear,
	pl34_win,
	pl34_sp_atck,
	( void (*)( PLAYER_WORK *pl_w ) )pl34_catch_ck,	/* returns a value */
	pl34_catch_set,
	pl34_catch,
	pl34_hold,
	( void ( * )( PLAYER_WORK *pl_w ) )pl34_delay_ck,
	pl34_t_kick,
	pl34_upper,
	pl34_sp_unison,
	pl34_sp_gattai,
	pl34_sp_assist,
	pl34_sp_zero,
	0,
	0,
	0,
	pl34_tlocal_init,
} ;

static Uint8 hdrive_ck( PLAYER_WORK *pl_w );
static Uint8 plasma_ck( PLAYER_WORK *pl_w );
static Uint8 hforce_ck( PLAYER_WORK *pl_w );
static Uint8 rocket2_ck( PLAYER_WORK *pl_w );
static void sen_rocket_lv( PLAYER_WORK *pl_w, int assist );	/* mediums mod */
static Uint8 j_rocket2_ck( PLAYER_WORK *pl_w );
static Uint8 rocket_ck( PLAYER_WORK *pl_w );
static Uint8 j_rocket_ck( PLAYER_WORK *pl_w );
static Uint8 force_ck( PLAYER_WORK *pl_w );
static Uint8 fly_ck( PLAYER_WORK *pl_w );
static int snapback_ck( PLAYER_WORK *pl_w );
static Uint8 chouhatsu_ck( PLAYER_WORK *pl_w );

/****************************************************************/
void pl34_tbl_set( PLAYER_WORK *pl_w )
{
	int i ;
	void ( **tbl )( PLAYER_WORK *pl_w ) = pl_w->pl_tbl ;

	for( i = 0 ; i < 28 ; i++ ) tbl[i] = pl34_tbl[i] ;
}

/****************************************************************/
/*			Commands											*/
/****************************************************************/
void pl34_com_ck( PLAYER_WORK *pl_w )
{
	if( pl_v_combi_ck( pl_w ) ) return ;
	if( pl_assist_ck( pl_w ) ) return ;
	if( pl_change_ck( pl_w ) ) return ;
	if( pl_vcounter_ck( pl_w ) ) return ;
	if( hdrive_ck( pl_w ) ) return ;
	if( plasma_ck( pl_w ) ) return ;
	if( hforce_ck( pl_w ) ) return ;
	if( j_rocket2_ck( pl_w ) ) return ;
	if( rocket2_ck( pl_w ) ) return ;
	if( j_rocket_ck( pl_w ) ) return ;
	if( rocket_ck( pl_w ) ) return ;
	if( force_ck( pl_w ) ) return ;
	if( fly_ck( pl_w ) ) return ;
	if( snapback_ck( pl_w ) ) return ;
	if( chouhatsu_ck( pl_w ) ) return ;
	pl_dash_ck( pl_w ) ;
	pl_sjump_ck( pl_w ) ;
}

/*==============================================================*/
/*			On the ground, or once a jump unless super			*/
/*			jumping												*/
/*==============================================================*/
static Uint8 hdrive_ck( PLAYER_WORK *pl_w )
{
	if( !com_nml_ck( pl_w, com_hdrive, &pl_w->com_w5 ) ) return 0 ;
	if( !*pl_w->gauge_level ) return 0 ;
	if( pl_w->pl_stance == STANCE_AIR && !pl_w->sjump_flag ){
		if( pl_w->jump_com_cnt ) return 0 ;
		pl_w->jump_com_cnt ++ ;
	}
	pl_w->routine_1 = PL_NORM ;
	pl_w->routine_2 = pl_w->routine_3 = 0 ;
	pl_w->pl_sp_type = pl34_sp_hdrive ;
	act_st_set( pl_w, N_SUPER ) ;
	return 1 ;
}

/*==============================================================*/
static Uint8 plasma_ck( PLAYER_WORK *pl_w )
{
	if( !com_nml_ck( pl_w, com_plasma, &pl_w->com_w ) ) return 0 ;
	if( !*pl_w->gauge_level ) return 0 ;
	pl_w->routine_1 = PL_NORM ;
	pl_w->routine_2 = pl_w->routine_3 = 0 ;
	pl_w->pl_sp_type = pl34_sp_plasma ;
	act_st_set( pl_w, N_SUPER ) ;
	return 1 ;
}

/*==============================================================*/
static Uint8 hforce_ck( PLAYER_WORK *pl_w )
{
	PL34_LOCAL_W *lw = ( PL34_LOCAL_W * )pl_w->tlocal ;

	if( !com_nml_ck( pl_w, com_hforce, &pl_w->com_w4 ) ) return 0 ;
	if( !*pl_w->gauge_level ) return 0 ;
	if( lw->drone_cnt ) return 0 ;
	lw->unk_06 = 0 ;
	lw->unk_07 = 0 ;
	pl_w->routine_1 = PL_NORM ;
	pl_w->routine_2 = pl_w->routine_3 = 0 ;
	pl_w->pl_sp_type = pl34_sp_hforce ;
	act_st_set( pl_w, N_SUPER ) ;
	return 1 ;
}

/*==============================================================*/
/*			The same move as sp_rocket, at its strongest			*/
/*==============================================================*/
static Uint8 rocket2_ck( PLAYER_WORK *pl_w )
{
	if( !com_nml_ck( pl_w, com_rocket2, &pl_w->com_w7 ) ) return 0 ;
	com_sw_set( pl_w, &pl_w->com_w7 ) ;
	pl_w->routine_1 = PL_NORM ;
	pl_w->routine_2 = pl_w->routine_3 = 0 ;
	pl_w->pl_sp_type = pl34_sp_rocket ;
	act_st_set( pl_w, N_SPECIAL ) ;
	pl_w->atck_level = 2 ;
	( ( PL34_LOCAL_W * )pl_w->tlocal )->unk_11 = 0 ;	/* mediums mod */
	return 1 ;
}

/*==============================================================*/
static Uint8 j_rocket2_ck( PLAYER_WORK *pl_w )
{
	if( !com_nml_ck( pl_w, com_j_rocket2, &pl_w->com_w6 ) ) return 0 ;
	if( pl_w->pl_stance == STANCE_AIR && !pl_w->sjump_flag ){
		if( pl_w->jump_com_cnt ) return 0 ;
		pl_w->jump_com_cnt ++ ;
	}
	com_sw_set( pl_w, &pl_w->com_w6 ) ;
	pl_w->routine_1 = PL_NORM ;
	pl_w->routine_2 = 0 ;
	pl_w->routine_3 = 1 ;
	pl_w->pl_sp_type = pl34_sp_rocket ;
	act_st_set( pl_w, N_SPECIAL ) ;
	pl_w->atck_level = 2 ;
	( ( PL34_LOCAL_W * )pl_w->tlocal )->unk_11 = 0 ;	/* mediums mod */
	return 1 ;
}

/*==============================================================*/
static Uint8 rocket_ck( PLAYER_WORK *pl_w )
{
	if( !com_nml_ck( pl_w, com_rocket, &pl_w->com_w0 ) ) return 0 ;
	com_sw_set( pl_w, &pl_w->com_w0 ) ;
	pl_w->routine_1 = PL_NORM ;
	pl_w->routine_2 = pl_w->routine_3 = 0 ;
	pl_w->pl_sp_type = pl34_sp_rocket ;
	act_st_set( pl_w, N_SPECIAL ) ;
	sen_rocket_lv( pl_w, 0 ) ;	/* mediums mod */
	return 1 ;
}

/*==============================================================*/
static Uint8 j_rocket_ck( PLAYER_WORK *pl_w )
{
	if( !com_nml_ck( pl_w, com_j_rocket, &pl_w->com_w1 ) ) return 0 ;
	if( pl_w->pl_stance == STANCE_AIR && !pl_w->sjump_flag ){
		if( pl_w->jump_com_cnt ) return 0 ;
		pl_w->jump_com_cnt ++ ;
	}
	com_sw_set( pl_w, &pl_w->com_w1 ) ;
	pl_w->routine_1 = PL_NORM ;
	pl_w->routine_2 = 0 ;
	pl_w->routine_3 = 1 ;
	pl_w->pl_sp_type = pl34_sp_rocket ;
	act_st_set( pl_w, N_SPECIAL ) ;
	sen_rocket_lv( pl_w, 0 ) ;	/* mediums mod */
	return 1 ;
}

/*==============================================================*/
static Uint8 force_ck( PLAYER_WORK *pl_w )
{
	PL34_LOCAL_W *lw = ( PL34_LOCAL_W * )pl_w->tlocal ;

	if( !com_nml_ck( pl_w, com_force, &pl_w->com_w2 ) ) return 0 ;
	if( lw->drone_cnt ) return 0 ;
	lw->unk_06 = 0 ;
	lw->unk_07 = 0 ;
	com_sw_set( pl_w, &pl_w->com_w2 ) ;
	pl_w->routine_1 = PL_NORM ;
	pl_w->routine_2 = pl_w->routine_3 = 0 ;
	pl_w->pl_sp_type = pl34_sp_force ;
	act_st_set( pl_w, N_SPECIAL ) ;
	return 1 ;
}

/*==============================================================*/
static Uint8 fly_ck( PLAYER_WORK *pl_w )
{
	if( !com_nml_ck( pl_w, com_fly, &pl_w->com_w3 ) ) return 0 ;
	com_sw_set( pl_w, &pl_w->com_w3 ) ;
	pl_w->routine_1 = PL_NORM ;
	pl_w->routine_2 = pl_w->routine_3 = 0 ;
	pl_w->pl_sp_type = pl34_sp_fly ;
	act_st_set( pl_w, N_SPECIAL ) ;
	return 1 ;
}

/*==============================================================*/
static int snapback_ck( PLAYER_WORK *pl_w )
{
	if( !pl_snapback_ck( pl_w ) ) return 0 ;
	if( !*pl_w->gauge_level ) return 0 ;
	pl_w->pl_sp_type = pl34_sp_snapback ;
	pl_w->routine_1 = PL_NORM ;
	act_st_set( pl_w, N_SUPER ) ;
	pl_w->routine_2 = pl_w->routine_3 = 0 ;
	return 1 ;
}

/*==============================================================*/
static Uint8 chouhatsu_ck( PLAYER_WORK *pl_w )
{
	if( !pl_chouhatsu_ck( pl_w, 7 ) ) return 0 ;
	pl_w->routine_1 = PL_NORM ;
	pl_w->routine_2 = pl_w->routine_3 = 0 ;
	pl_w->pl_sp_type = pl34_sp_chouhatsu ;
	act_st_set( pl_w, N_SPECIAL ) ;
	return 1 ;
}

/*==============================================================*/
/*			Hyper combos entered during another move, done		*/
/*			when it ends										*/
/*==============================================================*/
static int plasma_delay_ck( PLAYER_WORK *pl_w )
{
	if( !com_nml_ck( pl_w, com_plasma, &pl_w->com_w ) ) return 0 ;
	if( !*pl_w->gauge_level ) return 0 ;
	pl_w->delay_sp_type = 1 ;
	return 1 ;
}

/*==============================================================*/
static int hforce_delay_ck( PLAYER_WORK *pl_w )
{
	if( !com_nml_ck( pl_w, com_hforce, &pl_w->com_w4 ) ) return 0 ;
	if( !*pl_w->gauge_level ) return 0 ;
	pl_w->delay_sp_type = 6 ;
	return 1 ;
}

/****************************************************************/
int pl34_delay_ck( PLAYER_WORK *pl_w )
{
	if( plasma_delay_ck( pl_w ) || hforce_delay_ck( pl_w ) ) return 1 ;
	return 0 ;
}

static void flight_end( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw );
static void kick_eff_set( PLAYER_WORK *pl_w, Uint8 no );
static void sen_main_fx( PLAYER_WORK *pl_w );	/* mediums mod */

/****************************************************************/
void pl34_main( PLAYER_WORK *pl_w )
{
	PL34_LOCAL_W *lw = ( PL34_LOCAL_W * )pl_w->tlocal ;

	pl_w->armor_timer = 2 ;
	sen_main_fx( pl_w ) ;	/* mediums mod */
	if( lw->kick_timer ){
		if( pl_w->char_no.w == lw->kick_char.w ){
			lw->kick_timer -- ;
			if( pl_w->cg_type ){
				kick_eff_set( pl_w, pl_w->cg_type - 1 ) ;
				pl_w->cg_type = 0 ;
			}
		} else {
			lw->kick_timer = 0 ;
		}
	}
	if( pl_w->fly_flag == 0 || pl_w->routine_1 ){
		if( !( pl_w->fly_flag && pl_w->routine_1 == PL_CATCH ) && lw->color_flag ){
			lw->color_flag = 0 ;
			pl_color_set( pl_w, PC_DEFAULT ) ;
		}
		return ;
	}
	if( !--lw->fly_timer ){
		if( pl_w->act_st == N_SPECIAL ) lw->fly_timer = 1 ;
		else flight_end( pl_w, lw ) ;
	}
}

static void nml_atck( PLAYER_WORK *pl_w );
static void stand_punch( PLAYER_WORK *pl_w );
static void crouch_punch( PLAYER_WORK *pl_w );
static void stand_kick( PLAYER_WORK *pl_w );
static void crouch_kick( PLAYER_WORK *pl_w );
static void jump_atck_ck( PLAYER_WORK *pl_w );
static void jump_atck( PLAYER_WORK *pl_w );
static void jump_punch( PLAYER_WORK *pl_w );
static void jump_kick( PLAYER_WORK *pl_w );

/****************************************************************/
/*			Normal attacks										*/
/****************************************************************/
void pl34_atck_set( PLAYER_WORK *pl_w )
{
	static void ( *atck_set_jmp[])( PLAYER_WORK *pl_w ) = {
		nml_atck, jump_atck_ck, jump_atck, nml_atck,
	} ;

	atck_set_jmp[pl_w->atck_type]( pl_w ) ;
}

/*==============================================================*/
static void nml_atck( PLAYER_WORK *pl_w )
{
	/* Build 15: from his walk (COTA's steps: a whole step in one turn's speed) the brake slid him that step on; COTA's normals
	   stop him where he is */
	if( mod_ultimate( PL_SENTINEL ) && pl_w->atck_type == 0 ) pl_w->spd.x = pl_w->acc.x = 0.0f ;
	pl_brake_set( pl_w ) ;
	if( pl_w->atck_pk == 1 ){
		if( pl_w->pl_stance == STANCE_CROUCH ) crouch_kick( pl_w ) ;
		else stand_kick( pl_w ) ;
	} else {
		if( pl_w->pl_stance == STANCE_CROUCH ) crouch_punch( pl_w ) ;
		else stand_punch( pl_w ) ;
	}
}

/*==============================================================*/
/*	mediums mod: X-Men: Children of the Atom's missiles, with	*/
/*	ULTIMATE's Sentinel on: standing and crouching MP fire two	*/
/*	(held, he keeps the pose and vents steam; MP again as he	*/
/*	ends fires again), crouching HP a big one, and standing MK	*/
/*	throws its 7 grenades (shl34_05). All by the frame counts,	*/
/*	so both sides of netplay play them alike					*/
/*==============================================================*/
extern int mod_ultimate( int type ) ;	/* the port's (nl_am.c): F1's ULTIMATE */
#define SEN_ON()	( mod_ultimate( PL_SENTINEL ) )
#define SEN_STEAM( pl_w )	( ( ( PL34_LOCAL_W * )( pl_w )->tlocal )->unk_02[0] )	/* COTA $304: frames held to the steam */
#define SEN_LAUNCH( pl_w )	( ( ( PL34_LOCAL_W * )( pl_w )->tlocal )->unk_02[1] )	/* MP: COTA $303, the missiles let go (bit 0 the
									   first, bit 1 the second; 0xff both) */
#define SEN_HAND( pl_w )	( ( ( PL34_LOCAL_W * )( pl_w )->tlocal )->unk_07 )	/* MP: COTA $3c & 0x7f, the hand's place (0-4) */
#define SEN_PRESS( pl_w )	( ( ( PL34_LOCAL_W * )( pl_w )->tlocal )->unk_0b )	/* MP: COTA $ce's MP bit, a press kept */

/* COTA's MP (02C296 standing, 02C672 crouching), frame for frame. Its animations' frames (their lengths are this game's
   copies, gen_sen) and the hand's place each marks (COTA's frame byte & 0x7f; 0x01 the missiles come out):
   7,1 / 15,1 the shot, 22,19 / 22,22 the shot again, 22,20 / 22,23 one let go */
static const Uint8 sen_mp_len[4][8] = { { 4, 2, 4, 2, 2, 2, 3 }, { 4, 2, 4, 1, 1, 1, 2, 2 }, { 8, 3, 8, 3, 3, 3, 8 }, { 2, 3, 2, 4 } } ;
static const Uint8 sen_mp_idx[4][8] = { { 0, 0, 0, 0, 1, 1, 2 }, { 0, 0, 0, 0, 0, 1, 1, 2 }, { 0, 0, 0, 0, 1, 1, 2 }, { 3, 4, 3, 2 } } ;

/* the hand's place on frame t of animation k (past the end, the last frame's) and whether t starts the frame marked 01 */
static int sen_mp_hand( int k, int t, int *out )
{
	int i, s = 0 ;

	*out = 0 ;
	for( i = 0 ; i < 8 && sen_mp_len[k][i] ; i ++ ){
		if( t < s + sen_mp_len[k][i] ){
			if( t == s && k != 3 && sen_mp_idx[k][i] == 1 && ( i == 0 || sen_mp_idx[k][i - 1] != 1 ) ) *out = 1 ;
			return sen_mp_idx[k][i] ;
		}
		s += sen_mp_len[k][i] ;
	}
	return sen_mp_idx[k][i - 1] ;
}

static void sen_mp_init( PLAYER_WORK *pl_w, Uint8 again )
{
	pl_w->routine_3 = again ? 2 : 0 ;	/* 0 the shot, 2 the shot again (both COTA's $a 0) */
	pl_w->timer0 = 1 ;	/* Build 14: its first move is the animation's second frame (COTA's missiles on its frame 12, not 13) */
	pl_w->timer1 = 120 ;	/* COTA $58 */
	pl_w->cg_type = 0 ;
	SEN_STEAM( pl_w ) = 90 ;	/* COTA $304 */
	SEN_LAUNCH( pl_w ) = 0 ;
	SEN_HAND( pl_w ) = 0 ;
	SEN_PRESS( pl_w ) = 0 ;
}

/* the steam (COTA's object 0x120): standing still (sub 0) on him; held MP (sub 2, 02C358) 9 dots behind him and 2 down
   (COTA's table at 044182, read off the recomp's RAM: both at x - 9, y + 2). The left one behind him, the right one in
   front (COTA's layer table 0441D8: -1, +1) */
static void sen_steam_set( PLAYER_WORK *pl_w, int hold )
{
	Float fwd = pl_w->disp_dir ? 1.0f : -1.0f ;
	Float x = hold ? pl_w->pos.x - fwd * DOT_X( 9.0f ) : pl_w->pos.x ;
	Float y = hold ? pl_w->pos.y - DOT_Y( 2.0f ) : pl_w->pos.y ;

	shl34_05_set( pl_w, 8, 0, x, y ) ;
	shl34_05_set( pl_w, 9, 0, x, y ) ;
	if( !hold ) mvc1_snd_req( 0x178 ) ;	/* COTA: the standing one's sound (02B764), the held one none */
}

static void sen_mp_end( PLAYER_WORK *pl_w, int crouch )
{
	pl_w->routine_3 = 10 ;
	pl_w->timer0 = 0 ;
	SEN_PRESS( pl_w ) = 0 ;
	SEN_LAUNCH( pl_w ) = 0xff ;	/* both go */
	pl_char_set( pl_w, Char_Extra, crouch ? 10 : 7 ) ;
}

/* routine_3: 0 / 2 the shot (COTA $a 0), 4 held (2), 6 after the steam (4), 7 one let go (6), 8 after it (8), 10 the end
   (COTA $8 2). COTA $58 counts every frame but the end's: at 0 both go */
static void sen_mp_move( PLAYER_WORK *pl_w, int crouch )
{
	int t = pl_w->timer0 ++, start ;
	Uint16 press = pl_w->pl_sw_new & ~pl_w->pl_sw_old & KEY_MP ;

	if( press ) SEN_PRESS( pl_w ) = 1 ;
	if( pl_w->routine_3 != 10 && --pl_w->timer1 <= 0 ){
		sen_mp_end( pl_w, crouch ) ;
		return ;
	}
	switch( pl_w->routine_3 ){
	case 0: case 2:	/* the shot: the missiles come out on the frame marked 01, at the hand */
		SEN_HAND( pl_w ) = ( Uint8 )sen_mp_hand( pl_w->routine_3 ? 2 : crouch, t, &start ) ;
		if( start ){
			shl34_05_set( pl_w, crouch ? 2 : 0, 0, 0.0f, 0.0f ) ;
			shl34_05_set( pl_w, crouch ? 3 : 1, 0, 0.0f, 0.0f ) ;
			mvc1_snd_req( 0x17d ) ;
		}
		if( pl_char_move( pl_w ) < 0 ) pl_w->routine_3 = 4 ;
		break ;
	case 4:	/* held: let go and both go; 90 frames and the steam, then the limit is 60 more */
		if( !( pl_w->pl_sw_new & KEY_MP ) ){
			sen_mp_end( pl_w, crouch ) ;
			break ;
		}
		if( --SEN_STEAM( pl_w ) ) break ;
		sen_steam_set( pl_w, 1 ) ;
		pl_w->timer1 = 60 ;
		pl_w->routine_3 = 6 ;
		/* and on, as COTA, the same frame */
	case 6:	/* after the steam: held or not, MP lets the first go */
		if( SEN_PRESS( pl_w ) ){
			SEN_PRESS( pl_w ) = 0 ;
			SEN_LAUNCH( pl_w ) ++ ;
			pl_w->routine_3 = 7 ;
			pl_w->timer0 = 0 ;
			pl_char_set( pl_w, Char_Extra, crouch ? 9 : 6 ) ;
		}
		break ;
	case 7:	/* one let go; MP lets the other go */
		SEN_HAND( pl_w ) = ( Uint8 )sen_mp_hand( 3, t, &start ) ;
		if( pl_char_move( pl_w ) < 0 ) pl_w->routine_3 = 8 ;
		if( SEN_PRESS( pl_w ) ) sen_mp_end( pl_w, crouch ) ;
		break ;
	case 8:
		if( SEN_PRESS( pl_w ) ) sen_mp_end( pl_w, crouch ) ;
		break ;
	case 10:	/* the end; MP on its frames marked 0x10 (its 5th on, 16 frames in) shoots again */
		if( pl_char_move( pl_w ) < 0 ){
			pl_stand_ret( pl_w ) ;
			break ;
		}
		if( t >= 16 && SEN_PRESS( pl_w ) ){
			sen_mp_init( pl_w, 1 ) ;
			pl_char_set( pl_w, Char_Extra, crouch ? 8 : 5 ) ;
		}
		break ;
	}
}

static void sen_hp_move( PLAYER_WORK *pl_w )
{
	if( pl_w->timer0 ++ == 15 ){	/* COTA's frame marked 02 (frame 16: the move's 16th turn after the set) */
		shl34_05_set( pl_w, 4, 0, 0.0f, 0.0f ) ;
		mvc1_snd_req( 0x18a ) ;
	}
	if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
}

/* the grenades come out on the kick's 7th frame */
static void sen_grenade_ck( PLAYER_WORK *pl_w )
{
	int i ;

	if( SEN_ON() && ++pl_w->timer0 == 7 ){
		for( i = 0 ; i < 7 ; i ++ ) shl34_05_set( pl_w, 7, ( Uint8 )i, 0.0f, 0.0f ) ;
	}
}

/*==============================================================*/
static void stand_punch( PLAYER_WORK *pl_w )
{
	switch( pl_w->nml_no ){
	case 0:
		pl_w->char_no.b.no = 0 ;
		pl_w->atck_no = ATCK_STAND_LP ;
		pl_se_req( pl_w, SE_SWING_L ) ;
		pl_w->chain_tbl = lp_tbl ;
		pl_w->nml_level = 0 ;
		break ;
	case 1:
		pl_w->char_no.b.no = 1 ;
		pl_w->atck_no = ATCK_STAND_MP ;
		pl_w->chain_tbl = mp_tbl ;
		pl_w->nml_level = 1 ;
		if( SEN_ON() ) sen_mp_init( pl_w, 0 ) ;	/* mediums mod */
		break ;
	case 2:
		pl_w->char_no.b.no = 2 ;
		pl_w->atck_no = ATCK_STAND_HP ;
		pl_w->chain_tbl = hp_tbl ;
		pl_w->nml_level = 2 ;
		break ;
	}
	HIT_RESET( pl_w ) ;
	pl_char_set( pl_w, Char_Stand_P, pl_w->char_no.b.no ) ;
}

/*==============================================================*/
static void crouch_punch( PLAYER_WORK *pl_w )
{
	switch( pl_w->nml_no ){
	case 0:
		pl_w->char_no.b.no = 0 ;
		pl_w->atck_no = ATCK_CROUCH_LP ;
		pl_se_req( pl_w, SE_SWING_L ) ;
		pl_w->chain_tbl = lp_tbl ;
		pl_w->nml_level = 0 ;
		break ;
	case 1:
		pl_w->char_no.b.no = 1 ;
		pl_w->atck_no = ATCK_CROUCH_MP ;
		pl_w->chain_tbl = mp_tbl ;
		pl_w->nml_level = 1 ;
		if( SEN_ON() ) sen_mp_init( pl_w, 0 ) ;	/* mediums mod */
		break ;
	case 2:
		pl_w->char_no.b.no = 2 ;
		pl_w->atck_no = ATCK_CROUCH_HP ;
		pl_w->chain_tbl = hp_tbl ;
		pl_w->nml_level = 2 ;
		break ;
	}
	HIT_RESET( pl_w ) ;
	if( SEN_ON() && pl_w->nml_no == 2 ){	/* mediums mod: the missile */
		pl_w->timer0 = 0 ;
		pl_char_set( pl_w, Char_Extra, 4 ) ;
		return ;
	}
	pl_char_set( pl_w, Char_Crouch_P, pl_w->char_no.b.no ) ;
}

/*==============================================================*/
/*			The heavy kick leaves an effect for a while (see	*/
/*			pl34_main)											*/
/*==============================================================*/
static void stand_kick( PLAYER_WORK *pl_w )
{
	PL34_LOCAL_W *lw = ( PL34_LOCAL_W * )pl_w->tlocal ;

	switch( pl_w->nml_no ){
	case 0:
		pl_w->char_no.b.no = 0 ;
		pl_w->atck_no = ATCK_STAND_LK ;
		pl_se_req( pl_w, SE_SWING_L ) ;
		pl_w->chain_tbl = lk_tbl ;
		pl_w->nml_level = 0 ;
		break ;
	case 1:
		pl_w->char_no.b.no = 1 ;
		pl_w->atck_no = ATCK_STAND_MK ;
		pl_w->chain_tbl = mk_tbl ;
		pl_w->nml_level = 1 ;
		pl_w->timer0 = 0 ;	/* mediums mod: to the grenades */
		if( SEN_ON() ) mvc1_snd_req( 0x17b ) ;	/* Build 14: COTA's sound as s.MK starts (recomp: 8,1 + 0) */
		break ;
	case 2:
		pl_w->char_no.b.no = 2 ;
		pl_w->atck_no = ATCK_STAND_HK ;
		pl_w->chain_tbl = hk_tbl ;
		pl_se_req( pl_w, SE_SWING_H ) ;
		pl_w->nml_level = 2 ;
		lw->kick_char.b.grp = 8 ;
		lw->kick_char.b.no = pl_w->char_no.b.no ;
		break ;
	}
	HIT_RESET( pl_w ) ;
	pl_char_set( pl_w, Char_Stand_K, pl_w->char_no.b.no ) ;
}

/*==============================================================*/
static void crouch_kick( PLAYER_WORK *pl_w )
{
	switch( pl_w->nml_no ){
	case 0:
		pl_w->char_no.b.no = 0 ;
		pl_w->atck_no = ATCK_CROUCH_LK ;
		pl_se_req( pl_w, SE_SWING_L ) ;
		pl_w->chain_tbl = lk_tbl ;
		pl_w->nml_level = 0 ;
		break ;
	case 1:
		pl_w->char_no.b.no = 1 ;
		pl_w->atck_no = ATCK_CROUCH_MK ;
		pl_se_req( pl_w, SE_SWING_M ) ;
		pl_w->chain_tbl = mk_tbl ;
		pl_w->nml_level = 1 ;
		break ;
	case 2:
		pl_w->char_no.b.no = 2 ;
		pl_w->atck_no = ATCK_CROUCH_HK ;
		pl_w->chain_tbl = hk_tbl ;
		pl_w->nml_level = 2 ;
		break ;
	}
	HIT_RESET( pl_w ) ;
	pl_char_set( pl_w, Char_Crouch_K, pl_w->char_no.b.no ) ;
}

/*==============================================================*/
/*			In the air, only while that button's jump			*/
/*			attacks are left									*/
/*==============================================================*/
static void jump_atck_ck( PLAYER_WORK *pl_w )
{
	if( pl_w->fly_flag
	 || ( pl_w->atck_pk == 0 && ( pl_w->jump_atk_cnt & JATK_P_MASK ) )
	 || ( pl_w->atck_pk != 0 && ( pl_w->jump_atk_cnt & JATK_K_MASK ) ) ) jump_atck( pl_w ) ;
}

/*==============================================================*/
static void jump_atck( PLAYER_WORK *pl_w )
{
	if( pl_w->atck_pk == 1 ) jump_kick( pl_w ) ;
	else jump_punch( pl_w ) ;
}


/*==============================================================*/
/*	mediums mod: X-Men: Children of the Atom's air dives, as	*/
/*	measured in COTA (its 02BCFA and 02BDB2, moved by 02CA28	*/
/*	and 02CA8A). Speeds are COTA's dots a frame (DOT_X/DOT_Y).	*/
/*	Down + MP, any jump, any time: he floats at a sixteenth of	*/
/*	the jump's speed, and 35 frames in he dives. Normal jump:	*/
/*	5 forward, 6 down and 0.1875 more each frame, no stick.	*/
/*	Super jump: 4 forward (kept one frame only if still rising)	*/
/*	and 8 down, 0.25 more each frame, steered all through by	*/
/*	COTA's super jump control (00A4A2): 1 a frame toward the	*/
/*	stick from a straight-up super jump, 0.25 from a forward or	*/
/*	back one, at most 4 either way; the stick let go, falling,	*/
/*	stops him across. Down + HP, never steered: in a super jump	*/
/*	128 dots up or more (rising too), in a normal jump only	*/
/*	falling and 16 up or more; a 17 frame hover, then straight	*/
/*	down at 3.5, 0.5 more each frame; hitting someone or the	*/
/*	floor bounces him up 8, back 1, 0.375 down each frame.	*/
/*	lw->unk_0e is the dive (1, 2, 3 bounced), unk_0f its frames	*/
/*==============================================================*/
extern int mod_ultimate( int type ) ;	/* the port's (nl_am.c): F1's ULTIMATE */
#define PL34_LW( pl_w )	( ( PL34_LOCAL_W * )( pl_w )->tlocal )
#define SEN_DIVE( pl_w )	( PL34_LW( pl_w )->unk_0e )
static int sen_dive_set( PLAYER_WORK *pl_w )
{
	PL34_LOCAL_W *lw = PL34_LW( pl_w ) ;
	int hp = pl_w->nml_no == 2 ;

	if( !mod_ultimate( PL_SENTINEL ) || pl_w->cpu_flag || !( pl_w->atck_lever & KEY_DOWN ) || !pl_w->nml_no ) return 0 ;
	/* down + HP (COTA 02BDB2): a super jump 128 dots up or more, rising or not; a normal jump falling, 16 up or more */
	if( hp ){
		if( SJ_PHYS( pl_w ) ){
			if( pl_w->pos.y < pl_w->ground_y + DOT_Y( 128.0f ) ) return 0 ;
		} else if( pl_w->spd.y > 0.0f || pl_w->pos.y < pl_w->ground_y + DOT_Y( 16.0f ) ) return 0 ;
	}
	pl_w->spd.x /= 16.0f ;
	pl_w->spd.y /= 16.0f ;
	pl_w->acc.x /= 16.0f ;
	pl_w->acc.y /= 16.0f ;
	lw->unk_0e = ( Uint8 )( hp ? 2 : 1 ) ;
	lw->unk_0f = 0 ;
	pl_w->char_no.b.no = ( Uint8 )( hp ? 3 : 2 ) ;
	pl_w->atck_no = hp ? PL34_AT_DIVE_HP : PL34_AT_DIVE_MP ;
	pl_w->chain_tbl = j_hp_tbl ;
	pl_w->nml_level = 2 ;
	HIT_RESET( pl_w ) ;
	pl_char_set( pl_w, Char_Extra, pl_w->char_no.b.no ) ;
	if( hp ) pl_se_req( pl_w, SE_SWING_H ) ;	/* Build 14: on COTA's frame (recomp: 22,35 + 0, COTA 0x15e, a shared sound): this game's swing */
	if( pl_w->jump_atk_cnt & JATK_P_MASK ) pl_w->jump_atk_cnt -= 0x01 ;
	return 1 ;
}

/* COTA's super jump control (00A4A2, table 0C281C, limits 0C279A) for down + MP */
static void sen_sj_ctrl( PLAYER_WORK *pl_w, int rising, Float fwd )
{
	Uint16 k = pl_w->pl_sw_new & ( KEY_FORWARD | KEY_BACK ) ;

	if( pl_w->sjump_cnt < 7 ){
		pl_w->sjump_cnt ++ ;
		return ;
	}
	if( !k ){
		if( !rising ){
			pl_w->spd.x = 0.0f ;
			pl_w->acc.x = 0.0f ;
		}
		return ;
	}
	pl_w->spd.x += ( k & KEY_BACK ? -fwd : fwd ) * ( pl_w->jump_dir == -1 ? DOT_X( 1.0f ) : DOT_X( 0.25f ) ) ;
}

static void sen_dive_move( PLAYER_WORK *pl_w )
{
	PL34_LOCAL_W *lw = PL34_LW( pl_w ) ;
	Float fwd = pl_w->pl_dir ? 1.0f : -1.0f, f ;
	int sj = SJ_PHYS( pl_w ), rising = pl_w->spd.y > 0.0f ;

	if( pl_w->jump_move_flag ) return ;
	pl_w->jump_move_flag = 1 ;
	if( lw->unk_0f < 255 ) lw->unk_0f ++ ;
	if( SEN_DIVE( pl_w ) == 1 ){
		if( lw->unk_0f == 30 ) pl_voice_req( pl_w, 37 ) ;	/* Build 14: COTA's whoosh (0x17a) on 22,25's 30th frame (recomp); no jets sound */
		if( lw->unk_0f == 35 ){
			pl_w->acc.x = 0.0f ;
			if( sj ){
				pl_w->spd.x = fwd * DOT_X( 4.0f ) ;
				pl_w->spd.y = -DOT_Y( 8.0f ) ;
				pl_w->acc.y = -DOT_Y( 0.25f ) ;
			} else {
				pl_w->spd.x = fwd * DOT_X( 5.0f ) ;
				pl_w->spd.y = -DOT_Y( 6.0f ) ;
				pl_w->acc.y = -DOT_Y( 0.1875f ) ;
			}
		}
		if( sj ) sen_sj_ctrl( pl_w, rising, fwd ) ;
		pl_w->spd.y += pl_w->acc.y ;
		pl_w->pos.y += pl_w->spd.y ;
		f = pl_w->spd.x + pl_w->acc.x ;
		if( sj ){
			if( f > DOT_X( 4.0f ) ) f = DOT_X( 4.0f ) ;
			if( f < -DOT_X( 4.0f ) ) f = -DOT_X( 4.0f ) ;
		}
		pl_w->spd.x = f ;
		pl_w->pos.x += pl_w->spd.x ;
	} else {
		if( lw->unk_0f == 17 ){	/* (Build 14: its sound is on the first frame, sen_dive_set) */
			pl_w->spd.y = -DOT_Y( 3.5f ) ;
			pl_w->acc.y = -DOT_Y( 0.5f ) ;
		}
		pl_w->pos.x += pl_w->spd.x ;
		pl_w->spd.x += pl_w->acc.x ;
		pl_w->pos.y += pl_w->spd.y ;
		pl_w->spd.y += pl_w->acc.y ;
		if( lw->unk_0f > 17 && SEN_DIVE( pl_w ) == 2 ){
			int fl = 0 ;
			if( !( pl_w->hit_flag & HR_HIT ) ){
				if( !pl_land_ck( pl_w ) ) goto go ;
				fl = 1 ;	/* the floor: COTA 02CB38, its landing sound; this game's landing (dust, stomp, quake) */
			}
			lw->unk_0e = 3 ;	/* bounced */
			if( fl ){
				pl_w->pos.y = pl_w->ground_y ;
				land_ef_set( &pl_w->pos, sj ? 1 : 0 ) ;
				fall_se_req( pl_w ) ;
				scr_work.quake_level = 1 ;
				scr_work.quake_flag = 1 ;
			}
			pl_w->spd.x = -fwd * DOT_X( 1.0f ) ;
			pl_w->acc.x = 0.0f ;
			pl_w->spd.y = DOT_Y( 8.0f ) ;
			pl_w->acc.y = -DOT_Y( 0.375f ) ;
			pl_char_move( pl_w ) ;
			return ;
		}
	}
go:
	/* Build 14: the HP dive goes on (its last frame held) till the floor, as COTA's (22,35 to the bounce): ended by its
	   animation it fell without the bounce or its landing */
	if( pl_char_move( pl_w ) < 0 && !( SEN_DIVE( pl_w ) == 2 && lw->unk_0f > 17 ) ){
		lw->unk_0e = 0 ;
		pl_jump_ret( pl_w ) ;
	}
	if( pl_land_ck( pl_w ) ){
		lw->unk_0e = 0 ;
		pl_land_set( pl_w ) ;
	}
}

/*==============================================================*/
static void jump_punch( PLAYER_WORK *pl_w )
{
	PL34_LW( pl_w )->unk_0e = 0 ;
	if( sen_dive_set( pl_w ) ) return ;
	switch( pl_w->nml_no ){
	case 0:
		pl_w->char_no.b.no = 0 ;
		pl_w->atck_no = ATCK_JUMP_LP ;
		if( SEN_ON() ) pl_se_req( pl_w, SE_SWING_L ) ;	/* Build 14: COTA's swing on its first frame (recomp 0x140, shared): this game's */
		if( !pl_w->sjump_flag ) pl_w->chain_tbl = j_lp_tbl ;
		else pl_w->chain_tbl = sj_lp_tbl ;
		pl_w->nml_level = 0 ;
		break ;
	case 1:
		pl_w->char_no.b.no = 1 ;
		pl_w->atck_no = ATCK_JUMP_MP ;
		if( !pl_w->sjump_flag ) pl_w->chain_tbl = j_mp_tbl ;
		else pl_w->chain_tbl = sj_mp_tbl ;
		pl_w->nml_level = 1 ;
		break ;
	case 2:
		pl_w->char_no.b.no = 2 ;
		pl_w->atck_no = ATCK_JUMP_HP ;
		if( !pl_w->sjump_flag ) pl_w->chain_tbl = j_hp_tbl ;
		else pl_w->chain_tbl = sj_hp_tbl ;
		pl_w->nml_level = 2 ;
		break ;
	}
	HIT_RESET( pl_w ) ;
	pl_char_set( pl_w, Char_Jump_P, pl_w->char_no.b.no ) ;
	if( pl_w->jump_atk_cnt & JATK_P_MASK ) pl_w->jump_atk_cnt -= 0x01 ;
}

/*==============================================================*/
/* mediums mod: COTA's air command kicks. Its dispatch (02BED6 for MK, 02BFAA for HK; in flight 02C11A and 02C176) reads
   the stick: MK with right or left 22,2 (its row 0x33), up 22,0 (0x32), down 22,1 (0x34); in a jump down wins over up,
   in flight up over down. HK with down is 18,5 (row 0x0f) and, in a jump, it hits again every 4 frames (row 0x15, 02CC12) */
static int sen_air_kick( PLAYER_WORK *pl_w )
{
	Uint16 lv = pl_w->atck_lever ;
	int no ;

	if( !SEN_ON() || pl_w->cpu_flag ) return 0 ;
	if( pl_w->nml_no == 1 ){
		if( pl_w->fly_flag ) no = lv & KEY_UP ? 13 : lv & KEY_DOWN ? 14 : lv & ( KEY_FORWARD | KEY_BACK ) ? 15 : -1 ;
		else no = lv & KEY_DOWN ? 14 : lv & KEY_UP ? 13 : lv & ( KEY_FORWARD | KEY_BACK ) ? 15 : -1 ;
		if( no < 0 ) return 0 ;
		pl_w->atck_no = PL34_AT_JMK_CMD ;
		pl_w->chain_tbl = pl_w->sjump_flag ? sj_mk_tbl : j_mk_tbl ;
		pl_w->nml_level = 1 ;
	} else if( pl_w->nml_no == 2 && ( lv & KEY_DOWN ) ){
		no = 16 ;
		pl_w->atck_no = PL34_AT_JHK_D ;
		pl_w->chain_tbl = pl_w->sjump_flag ? sj_hk_tbl : j_hk_tbl ;
		pl_w->nml_level = 2 ;
	} else return 0 ;
	PL34_LW( pl_w )->unk_0f = 0 ;	/* its frames */
	pl_w->char_no.b.no = ( Uint8 )no ;
	HIT_RESET( pl_w ) ;
	pl_char_set( pl_w, Char_Extra, ( Uint8 )no ) ;
	if( pl_w->jump_atk_cnt & JATK_K_MASK ) pl_w->jump_atk_cnt -= 0x10 ;
	return 1 ;
}

/* their frames: COTA's sounds (22,2 0x157 on its 5th picture, 18,5 0x17b on its 3rd), down + MK's end near the floor
   (its pictures 10 to 12 carry COTA's flag 1: under 48 dots up it falls instead, 02CBE0) and down + HK's hits again */
static int sen_air_kick_move( PLAYER_WORK *pl_w )
{
	PL34_LOCAL_W *lw = PL34_LW( pl_w ) ;
	int no = pl_w->char_no.b.no, t ;

	if( pl_w->char_no.b.grp != Char_Extra || no < 13 || no > 16 ) return 0 ;
	if( lw->unk_0f < 255 ) lw->unk_0f ++ ;
	t = lw->unk_0f ;
	if( no == 15 && t == 5 ) pl_se_req( pl_w, SE_SWING_M ) ;	/* Build 14: COTA 0x157 is a shared sound: this game's swing, on COTA's frame */
	if( no == 16 ){
		if( t == 9 ) mvc1_snd_req( 0x17b ) ;
		if( !pl_w->fly_flag && !( t & 3 ) ){
			pl_w->atck_no = PL34_AT_JHK_D2 ;
			HIT_RESET( pl_w ) ;
		}
	}
	if( no == 14 && t >= 12 && t <= 14 && pl_w->pos.y < pl_w->ground_y + DOT_Y( 48.0f ) ){
		pl_jump_ret( pl_w ) ;
		return 1 ;
	}
	return 0 ;
}

static void jump_kick( PLAYER_WORK *pl_w )
{
	PL34_LW( pl_w )->unk_0e = 0 ;
	if( sen_air_kick( pl_w ) ) return ;	/* mediums mod */
	switch( pl_w->nml_no ){
	case 0:
		pl_w->char_no.b.no = 0 ;
		pl_w->atck_no = ATCK_JUMP_LK ;
		if( SEN_ON() ) pl_se_req( pl_w, SE_SWING_L ) ;	/* Build 14: COTA's swing on its first frame (recomp 0x140, shared): this game's */
		if( !pl_w->sjump_flag ) pl_w->chain_tbl = j_lk_tbl ;
		else pl_w->chain_tbl = sj_lk_tbl ;
		pl_w->nml_level = 0 ;
		break ;
	case 1:
		pl_w->char_no.b.no = 1 ;
		pl_w->atck_no = ATCK_JUMP_MK ;
		if( SEN_ON() ) pl_se_req( pl_w, SE_SWING_M ) ;	/* Build 14: COTA's swing on its first frame (recomp 0x140, shared): this game's */
		if( !pl_w->sjump_flag ) pl_w->chain_tbl = j_mk_tbl ;
		else pl_w->chain_tbl = sj_mk_tbl ;
		pl_w->nml_level = 1 ;
		break ;
	case 2:
		pl_w->char_no.b.no = 2 ;
		pl_w->atck_no = ATCK_JUMP_HK ;
		if( !pl_w->sjump_flag ) pl_w->chain_tbl = j_hk_tbl ;
		else pl_w->chain_tbl = sj_hk_tbl ;
		pl_w->nml_level = 2 ;
		break ;
	}
	HIT_RESET( pl_w ) ;
	pl_char_set( pl_w, Char_Jump_K, pl_w->char_no.b.no ) ;
	if( pl_w->jump_atk_cnt & JATK_K_MASK ) pl_w->jump_atk_cnt -= 0x10 ;
}

static void nml_move_dash( PLAYER_WORK *pl_w );
static void nml_move( PLAYER_WORK *pl_w );
static void stand_punch_move( PLAYER_WORK *pl_w );
static void crouch_punch_move( PLAYER_WORK *pl_w );
static void stand_kick_move( PLAYER_WORK *pl_w );
static void crouch_kick_move( PLAYER_WORK *pl_w );
static void sjump_move( PLAYER_WORK *pl_w );
static void jump_move( PLAYER_WORK *pl_w );
static void jump_punch_move( PLAYER_WORK *pl_w );
static void jump_kick_move( PLAYER_WORK *pl_w );

/****************************************************************/
void pl34_atck( PLAYER_WORK *pl_w )
{
	static void ( *atck_jmp[])( PLAYER_WORK *pl_w ) = {
		nml_move, jump_move, sjump_move, nml_move_dash,
	} ;

	atck_jmp[pl_w->atck_type]( pl_w ) ;
}

/*==============================================================*/
static void nml_move_dash( PLAYER_WORK *pl_w )
{
	pl_smoke_set( pl_w ) ;
	nml_move( pl_w ) ;
}

/*==============================================================*/
static void nml_move( PLAYER_WORK *pl_w )
{
	pl_w->pos.x += pl_w->spd.x ;
	pl_w->spd.x += pl_w->acc.x ;
	pl_w->pos.y += pl_w->spd.y ;
	pl_w->spd.y += pl_w->acc.y ;
	pl_brake_stop( pl_w ) ;
	if( pl_w->atck_pk == 1 ){
		if( pl_w->pl_stance == STANCE_CROUCH ) crouch_kick_move( pl_w ) ;
		else stand_kick_move( pl_w ) ;
	} else {
		if( pl_w->pl_stance == STANCE_CROUCH ) crouch_punch_move( pl_w ) ;
		else stand_punch_move( pl_w ) ;
	}
}

/*==============================================================*/
/*			The heavy punch fires a shot: wait for the			*/
/*			frame, then hold it for a while						*/
/*==============================================================*/
/* Build 16: the time into his current animation, from its frames (as pl34_post) */
static int sen_anim_t( PLAYER_WORK *pl_w )
{
	Uint32 *tbl ;
	Uint8 *a, *p ;
	int t = 0 ;

	tbl = ( Uint32 * )( pl_w->char_adrs + pl_w->char_ofs ) ;
	tbl = ( Uint32 * )( pl_w->char_adrs + tbl[pl_w->char_no.b.grp] ) ;
	a = ( Uint8 * )pl_w->char_adrs + tbl[pl_w->char_no.b.no] ;
	for( p = a ; p < ( Uint8 * )pl_w->cg_adrs && p < a + 20 * 64 ; p += 20 ) t += p[2] ;
	return t + ( ( Uint8 * )pl_w->cg_adrs )[2] - pl_w->cg_ctr ;
}

static void stand_punch_move( PLAYER_WORK *pl_w )
{
	PL34_LOCAL_W *lw = ( PL34_LOCAL_W * )pl_w->tlocal ;

	switch( pl_w->nml_no ){
	case 0:
		if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
		/* Build 16 (the user's call): a second hit, as this game's standing MP (its frame code: the second row and HIT_RESET):
		   his active frames are 6 to 9 of the animation, the first hit 6-7, the second 8-9 */
		/* Build 20 (the user's call): if the first hit whiffed (no hit or guard: hit_flag has no HR_HIT when its active
		   frames end), the 3-frame hold before the fist pops is skipped: on the hold's first frame the animation steps on
		   at once, so the second hit is on frames 13-15 and the move is 3 frames shorter. From the game state only */
		if( SEN_ON() && pl_w->char_no.b.grp == Char_Stand_P && pl_w->char_no.b.no == 0 && pl_w->atck_no == ATCK_STAND_LP && sen_anim_t( pl_w ) == 12
			&& !( pl_w->hit_flag & HR_HIT ) ){
			pl_w->cg_ctr = 1 ;
			if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
		}
		if( SEN_ON() && pl_w->char_no.b.grp == Char_Stand_P && pl_w->char_no.b.no == 0 && pl_w->atck_no == ATCK_STAND_LP && sen_anim_t( pl_w ) == 15 ){
			pl_w->atck_no = PL34_AT_SLP_2 ;
			HIT_RESET( pl_w ) ;
		}
		break ;
	case 1:
		if( SEN_ON() ){	/* mediums mod */
			sen_mp_move( pl_w, 0 ) ;
			break ;
		}
		if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
		if( pl_w->cg_type ){
			pl_w->cg_type = 0 ;
			pl_w->atck_no = pl34_at_stand_mp_2 ;
			HIT_RESET( pl_w ) ;
		}
		break ;
	case 2:
		switch( pl_w->routine_3 ){
		case 0:
			pl_w->routine_3 ++ ;
			lw->punch_cg = 0 ;
		case 1:
			if( pl_w->cg_type ){
				lw->punch_cg = pl_w->cg_type ;
				shl34_03_set( pl_w, 0 ) ;
				pl_voice_req( pl_w, 38 ) ;
				pl_w->routine_3 ++ ;
				pl_w->timer0 = 20 ;
			}
			pl_char_move( pl_w ) ;
			break ;
		case 2:
			if( !--pl_w->timer0 ){
				pl_w->routine_3 ++ ;
				lw->punch_cg = 0 ;
				pl_char_set( pl_w, Char_Stand_P, 3 ) ;
			}
			lw->punch_cg = pl_w->cg_type ;
			pl_char_move( pl_w ) ;
			break ;
		case 3:
			if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
			lw->punch_cg = pl_w->cg_type ;
			if( !lw->punch_cg ) lw->punch_cg = -1 ;
			break ;
		}
		break ;
	}
}

/*==============================================================*/
static void crouch_punch_move( PLAYER_WORK *pl_w )
{
	PL34_LOCAL_W *lw = ( PL34_LOCAL_W * )pl_w->tlocal ;

	switch( pl_w->nml_no ){
	case 0:
		if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
		/* Build 22 (the user's call): crouching LP works as standing LP (Builds 16-20): the same whiff rule, then a second
		   hit when the fist pops out (frame 16, or 13 after a whiff) */
		if( SEN_ON() && pl_w->char_no.b.grp == Char_Crouch_P && pl_w->char_no.b.no == 0 && pl_w->atck_no == ATCK_CROUCH_LP && sen_anim_t( pl_w ) == 12
			&& !( pl_w->hit_flag & HR_HIT ) ){
			pl_w->cg_ctr = 1 ;
			if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
		}
		if( SEN_ON() && pl_w->char_no.b.grp == Char_Crouch_P && pl_w->char_no.b.no == 0 && pl_w->atck_no == ATCK_CROUCH_LP && sen_anim_t( pl_w ) == 15 ){
			pl_w->atck_no = PL34_AT_CLP_2 ;
			HIT_RESET( pl_w ) ;
		}
		break ;
	case 1:
		if( SEN_ON() ){	/* mediums mod */
			sen_mp_move( pl_w, 1 ) ;
			break ;
		}
		if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
		if( pl_w->cg_type ){
			pl_w->cg_type = 0 ;
			pl_w->atck_no = pl34_at_crouch_mp_2 ;
			HIT_RESET( pl_w ) ;
		}
		break ;
	case 2:
		if( SEN_ON() ){	/* mediums mod */
			sen_hp_move( pl_w ) ;
			break ;
		}
		switch( pl_w->routine_3 ){
		case 0:
			pl_w->routine_3 ++ ;
			lw->punch_cg = 0 ;
		case 1:
			if( pl_w->cg_type ){
				lw->punch_cg = pl_w->cg_type ;
				shl34_03_set( pl_w, 1 ) ;
				pl_voice_req( pl_w, 38 ) ;
				pl_w->routine_3 ++ ;
				pl_w->timer0 = 20 ;
			}
			pl_char_move( pl_w ) ;
			break ;
		case 2:
			if( !--pl_w->timer0 ){
				pl_w->routine_3 ++ ;
				lw->punch_cg = 0 ;
				pl_char_set( pl_w, Char_Crouch_P, 3 ) ;
			}
			lw->punch_cg = pl_w->cg_type ;
			pl_char_move( pl_w ) ;
			break ;
		case 3:
			if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
			lw->punch_cg = pl_w->cg_type ;
			if( !lw->punch_cg ) lw->punch_cg = -1 ;
			break ;
		}
		break ;
	}
}

/*==============================================================*/
static void stand_kick_move( PLAYER_WORK *pl_w )
{
	PL34_LOCAL_W *lw = ( PL34_LOCAL_W * )pl_w->tlocal ;

	switch( pl_w->nml_no ){
	case 0:
		if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
		break ;
	case 1:
		sen_grenade_ck( pl_w ) ;	/* mediums mod */
		if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
		break ;
	case 2:
		lw->kick_timer = 8 ;
		if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
		break ;
	}
}

/*==============================================================*/
/*			The medium and heavy kicks hit again on the			*/
/*			frames the animation marks							*/
/*==============================================================*/
static void crouch_kick_move( PLAYER_WORK *pl_w )
{
	switch( pl_w->nml_no ){
	case 0:
		if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
		break ;
	case 1:
	case 2:
		if( pl_w->cg_type ){
			pl_w->atck_no = pl_w->cg_type ;
			HIT_RESET( pl_w ) ;
			pl_w->cg_type = 0 ;
		}
		if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
		break ;
	}
}

/*==============================================================*/
static void sjump_move( PLAYER_WORK *pl_w )
{
	pl_jump_hit_ck( pl_w ) ;
	if( !SEN_DIVE( pl_w ) ) pl_sjump_ctrl( pl_w ) ;	/* mediums mod: the dives steer themselves (COTA's control in down + MP) */
	jump_move( pl_w ) ;
}

/*==============================================================*/
static void jump_move( PLAYER_WORK *pl_w )
{
	if( SEN_DIVE( pl_w ) ){	/* mediums mod */
		sen_dive_move( pl_w ) ;
		return ;
	}
	pl_jump_move( pl_w ) ;
	pl_sjump_top_ck( pl_w ) ;
	if( pl_w->atck_pk == 1 ) jump_kick_move( pl_w ) ;
	else jump_punch_move( pl_w ) ;
	if( pl_land_ck( pl_w ) ) pl_land_set( pl_w ) ;
}

/*==============================================================*/
static void jump_punch_move( PLAYER_WORK *pl_w )
{
	if( pl_char_move( pl_w ) < 0 ) pl_jump_ret( pl_w ) ;
}

/*==============================================================*/
static void jump_kick_move( PLAYER_WORK *pl_w )
{
	if( SEN_ON() && sen_air_kick_move( pl_w ) ) return ;	/* mediums mod */
	if( pl_char_move( pl_w ) < 0 ) pl_jump_ret( pl_w ) ;
}

/****************************************************************/
/*			The launcher										*/
/****************************************************************/
void pl34_upper( PLAYER_WORK *pl_w )
{
	PL34_LOCAL_W *lw = ( PL34_LOCAL_W * )pl_w->tlocal ;

	lw->kick_timer = 8 ;
	if( !pl_w->routine_2 ){
		pl_brake_set( pl_w ) ;
		pl_w->routine_2 ++ ;
		pl_gauge_add( pl_w, 5 ) ;
		if( pl_w->atck_pk == 1 ){
			pl_w->atck_no = pl34_at_upper ;
			pl_w->pl_stance = STANCE_STAND ;
			pl_char_set( pl_w, Char_Extra, 0 ) ;
			HIT_RESET( pl_w ) ;
			lw->kick_char.w = pl_w->char_no.w ;
		}
		pl_w->timer0 = 0 ;	/* mediums mod */
	}
	if( pl_w->atck_pk == 1 ) sen_grenade_ck( pl_w ) ;
	if( pl_w->atck_type == 3 ) pl_smoke_set( pl_w ) ;
	pl_w->pos.x += pl_w->spd.x ;
	pl_w->spd.x += pl_w->acc.x ;
	pl_w->pos.y += pl_w->spd.y ;
	pl_w->spd.y += pl_w->acc.y ;
	pl_brake_stop( pl_w ) ;
	if( pl_w->cg_flag1 ){
		pl_se_req( pl_w, SE_SWING_H ) ;
		pl_w->cg_flag1 = 0 ;
	}
	if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
}

static void dash_init( PLAYER_WORK *pl_w );
static void dash_move( PLAYER_WORK *pl_w );
static void dash_end( PLAYER_WORK *pl_w );

/****************************************************************/
void pl34_dash( PLAYER_WORK *pl_w )
{
	static void ( *dash_jmp[])( PLAYER_WORK *pl_w ) = {
		dash_init, dash_move, dash_end,
	} ;

	dash_jmp[pl_w->routine_2]( pl_w ) ;
}

/*==============================================================*/
static void dash_init( PLAYER_WORK *pl_w )
{
	pl_char_move( pl_w ) ;
	if( !pl_w->cg_type ){
		pl_w->routine_2 ++ ;
		pl_w->timer0 = 20 ;
		pl_w->spd.x = 0.0f ;
		pl_w->spd.y = 0.0f ;
		pl_w->acc.x = 0.0f ;
		pl_w->acc.y = 0.0f ;
		pl_w->spd.x = pl_w->pl_dir ? DOT_X( 8.0f ) : -DOT_X( 8.0f ) ;
	}
}

/*--------------------------------------------------------------*/
static void dash_move( PLAYER_WORK *pl_w )
{
	pl_char_move( pl_w ) ;
	pl_w->pos.x += pl_w->spd.x ;
	pl_w->spd.x += pl_w->acc.x ;
	pl_w->pos.y += pl_w->spd.y ;
	pl_w->spd.y += pl_w->acc.y ;
	if( !pl_w->timer0-- ){
		pl_w->routine_2 ++ ;
		pl_w->spd.x = 0.0f ;
		pl_w->spd.y = 0.0f ;
		pl_w->acc.x = 0.0f ;
		pl_w->acc.y = 0.0f ;
		pl_char_set( pl_w, Char_Dash, 2 ) ;
	}
}

/*--------------------------------------------------------------*/
static void dash_end( PLAYER_WORK *pl_w )
{
	if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
}

static void noki_init( PLAYER_WORK *pl_w );
static void noki_move( PLAYER_WORK *pl_w );
static void noki_end( PLAYER_WORK *pl_w );

/****************************************************************/
/*			The back dash										*/
/****************************************************************/
void pl34_noki( PLAYER_WORK *pl_w )
{
	static void ( *noki_jmp[])( PLAYER_WORK *pl_w ) = {
		noki_init, noki_move, noki_end,
	} ;

	noki_jmp[pl_w->routine_2]( pl_w ) ;
}

/*==============================================================*/
static void noki_init( PLAYER_WORK *pl_w )
{
	pl_w->spd.x = 0.0f ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.x = 0.0f ;
	pl_w->acc.y = 0.0f ;
	pl_w->routine_2 ++ ;
	pl_w->timer0 = 20 ;
	pl_w->spd.x = pl_w->pl_dir ? -DOT_X( 10.0f ) : DOT_X( 10.0f ) ;
	noki_move( pl_w ) ;
}

/*--------------------------------------------------------------*/
static void noki_move( PLAYER_WORK *pl_w )
{
	pl_w->pos.x += pl_w->spd.x ;
	pl_w->spd.x += pl_w->acc.x ;
	pl_w->pos.y += pl_w->spd.y ;
	pl_w->spd.y += pl_w->acc.y ;
	pl_char_move( pl_w ) ;
	if( !pl_w->timer0-- ){
		pl_w->routine_2 ++ ;
		pl_char_set( pl_w, Char_Dash, 3 ) ;
	}
}

/*--------------------------------------------------------------*/
static void noki_end( PLAYER_WORK *pl_w )
{
	if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
}

static void appear_init( PLAYER_WORK *pl_w );
static void appear_fall( PLAYER_WORK *pl_w );
static void appear_end( PLAYER_WORK *pl_w );

/****************************************************************/
void pl34_appear( PLAYER_WORK *pl_w )
{
	static void ( *appear_jmp[])( PLAYER_WORK *pl_w ) = {
		appear_init, appear_fall, appear_end,
	} ;

	appear_jmp[pl_w->routine_2]( pl_w ) ;
}

/*==============================================================*/
/*			Flies down from above the screen					*/
/*==============================================================*/
static void appear_init( PLAYER_WORK *pl_w )
{
	if( vs_sys_work.vs_st < VS_APPEAR ){
		pl_w->disp_flag = 0 ;
		return ;
	}
	pl_w->routine_2 ++ ;
	pl_w->disp_flag = 1 ;
	pl_w->pos.y += DOT_Y( 256.0f ) ;
	pl_w->spd.x = 0.0f ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.x = 0.0f ;
	pl_w->acc.y = 0.0f ;
	pl_w->spd.y = -DOT_Y( 2.0f ) ;
	pl_voice_req( pl_w, 47 ) ;
	pl_char_set( pl_w, Char_Fly, 6 ) ;
}

/*--------------------------------------------------------------*/
static void appear_fall( PLAYER_WORK *pl_w )
{
	pl_w->pos.x += pl_w->spd.x ;
	pl_w->spd.x += pl_w->acc.x ;
	pl_w->pos.y += pl_w->spd.y ;
	pl_w->spd.y += pl_w->acc.y ;
	pl_char_move( pl_w ) ;
	if( pl_w->pos.y < pl_w->ground_y ){
		pl_w->pos.y = pl_w->ground_y ;
		pl_w->routine_2 ++ ;
		pl_char_set( pl_w, Char_Jump, 3 ) ;
		pl_land_ef_set( pl_w ) ;
		pl_voice_req( pl_w, 31 ) ;
	}
}

/*--------------------------------------------------------------*/
static void appear_end( PLAYER_WORK *pl_w )
{
	if( pl_char_move( pl_w ) < 0 ) pl_w->routine_1 ++ ;
}

static void win_init( PLAYER_WORK *pl_w );
static void win_move( PLAYER_WORK *pl_w );
static void sen_win_fx( PLAYER_WORK *pl_w );	/* mediums mod */

/****************************************************************/
void pl34_win( PLAYER_WORK *pl_w )
{
	static void ( *win_jmp[])( PLAYER_WORK *pl_w ) = {
		win_init, win_move,
	} ;

	if( pl_w->routine_2 == 0 ) ( ( PL34_LOCAL_W * )pl_w->tlocal )->unk_06 = 0 ;
	win_jmp[pl_w->routine_2]( pl_w ) ;
	sen_win_fx( pl_w ) ;	/* mediums mod */
}

/*==============================================================*/
static void win_pose( PLAYER_WORK *pl_w )
{
	pl_char_set( pl_w, Char_Win, CH34_WIN ) ;
}

/*==============================================================*/
static void lose_pose( PLAYER_WORK *pl_w )
{
	pl_char_set( pl_w, Char_Win, CH34_LOSE ) ;
}

/*==============================================================*/
static void win_init( PLAYER_WORK *pl_w )
{
	static void ( *win_pose_jmp[])( PLAYER_WORK *pl_w ) = {
		win_pose, lose_pose, win_pose, lose_pose, lose_pose,
	} ;

	pl_w->routine_2 ++ ;
	pl_w->routine_3 = 0 ;
	win_pose_jmp[pl_w->type]( pl_w ) ;
}

/*--------------------------------------------------------------*/
static void win_move( PLAYER_WORK *pl_w )
{
	if( pl_win_end_ck( pl_w ) ){
		pl_stand_ret( pl_w ) ;
		return ;
	}
	pl_char_move( pl_w ) ;
}

static void sp_rocket( PLAYER_WORK *pl_w );
static void sp_plasma( PLAYER_WORK *pl_w );
static void sp_force( PLAYER_WORK *pl_w );
static void sp_snapback( PLAYER_WORK *pl_w );
static void sp_fly( PLAYER_WORK *pl_w );
static void sp_stand_hk( PLAYER_WORK *pl_w );
static void sp_hforce( PLAYER_WORK *pl_w );
static void sp_chouhatsu( PLAYER_WORK *pl_w );
static void sp_hdrive( PLAYER_WORK *pl_w );

/****************************************************************/
void pl34_sp_atck( PLAYER_WORK *pl_w )
{
	static void ( *pl_sp_tbl[])( PLAYER_WORK *pl_w ) = {
		sp_rocket,					/* 00 Rocket Punch */
		sp_plasma,					/* 01 Plasma Storm (hyper) */
		sp_force,					/* 02 Sentinel Force */
		sp_snapback,					/* 03 the snapback */
		sp_fly,					/* 04 Flight */
		sp_stand_hk,					/* 05 standing heavy kick (beta assist and counter) */
		sp_hforce,					/* 06 Hyper Sentinel Force (hyper) */
		sp_chouhatsu,					/* 07 the taunt */
		sp_hdrive,					/* 08 Hard Drive (hyper) */
		sp_rocket,					/* 09 Rocket Punch at its strongest */
	} ;

	pl_sp_tbl[ pl_w->pl_sp_type ]( pl_w ) ;
}

static void rocket_init( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw );
static void rocket_move( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw );
static void rocket_wait( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw );
static void rocket_next( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw );
static void rocket_end( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw );

#define SEN_AIM_ON()	( mod_ultimate( PL_SENTINEL ) )
/*==============================================================*/
/*			Rocket Punch, on the ground or in the air			*/
/*			(routine_3 1)										*/
/*==============================================================*/
static void sp_rocket( PLAYER_WORK *pl_w )
{
	static void ( *rocket_jmp[])( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw ) = {
		rocket_init, rocket_move, rocket_wait, rocket_next, rocket_end,
	} ;
	PL34_LOCAL_W *lw = ( PL34_LOCAL_W * )pl_w->tlocal ;

	rocket_jmp[pl_w->routine_2]( pl_w, lw ) ;
}

/*==============================================================*/
static void rocket_init( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw )
{
	pl_w->routine_2 ++ ;
	pl_dir_set( pl_w ) ;
	if( !pl_w->routine_3 ){
		pl_w->spd.x = 0.0f ;
		pl_w->spd.y = 0.0f ;
		pl_w->acc.x = 0.0f ;
		pl_w->acc.y = 0.0f ;
		pl_w->pl_stance = STANCE_STAND ;
		pl_w->pos.y = pl_w->ground_y ;
		pl_sp_ef_set( pl_w ) ;
		pl_w->atck_no = pl_w->atck_level ;
		HIT_RESET( pl_w ) ;
		if( SEN_AIM_ON() ) pl_char_set( pl_w, Char_Extra, 31 + pl_w->atck_level ) ;	/* mediums mod: COTA 23,2 / 23,0 / 23,4 (02D774) */
		else pl_char_set( pl_w, Char_Special, 0 ) ;
		pls34_00_set( pl_w, pl_w->atck_level ) ;
	} else {
		pl_w->spd.x = pl_w->spd.x / 16.0f ;
		pl_w->acc.x = pl_w->acc.x / 16.0f ;
		pl_w->spd.y = pl_w->spd.y / 16.0f ;
		pl_w->acc.y = pl_w->acc.y / 16.0f ;
		pl_w->atck_no = pl_w->atck_level ;
		HIT_RESET( pl_w ) ;
		if( SEN_AIM_ON() ) pl_char_set( pl_w, Char_Extra, 34 + pl_w->atck_level ) ;	/* mediums mod: COTA 23,8 / 23,6 / 23,10 */
		else pl_char_set( pl_w, Char_Special, 14 ) ;
		pls34_00_set( pl_w, pl_w->atck_level + 3 ) ;
	}
	lw->fist_end_flag = 0 ;
	pl_w->timer0 = 0 ;	/* mediums mod */
	pl_gauge_add( pl_w, 5 ) ;
	pl_w->atck_no = pl34_at_rocket ;
	HIT_RESET( pl_w ) ;
}

/*--------------------------------------------------------------*/
static void rocket_move( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw )
{
	pl_char_move( pl_w ) ;
	if( SEN_AIM_ON() ){	/* mediums mod: COTA fires the fist on the launch's flagged frame (02D786): 23,0 after 15 frames, the others after 13 */
		pl_w->cg_prm = 0 ;
		if( ++pl_w->timer0 >= ( ( !pl_w->routine_3 && pl_w->atck_level == 1 ) ? 15 : 13 ) ) pl_w->cg_prm = 1 ;
	}
	if( pl_w->cg_prm ){
		pl_w->cg_prm = 0 ;
		if( !( pl_w->ef_w = shl34_00_set( pl_w, pl_w->routine_3 * 3 + pl_w->atck_level ) ) ) lw->fist_end_flag = 1 ;
		pl_w->routine_2 ++ ;
		pl_voice_req( pl_w, 20 ) ;
		pl_voice_req( pl_w, 37 ) ;
	}
}

/*--------------------------------------------------------------*/
static void rocket_wait( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw )
{
	if( lw->fist_end_flag ){
		pl_w->routine_2 ++ ;
		if( SEN_AIM_ON() ){	/* mediums mod: COTA's returns 23,3 / 23,1 / 23,5, air 23,9 / 23,7 / 23,11 (02D7E8) */
			pl_char_set( pl_w, Char_Extra, ( pl_w->routine_3 == 0 ? 20 : 26 ) + pl_w->atck_level ) ;
			pl_w->timer0 = 0 ;
		} else pl_char_set( pl_w, Char_Special, pl_w->routine_3 == 0 ? 1 : 15 ) ;
	}
	pl_w->pos.x += pl_w->spd.x ;
	pl_w->spd.x += pl_w->acc.x ;
	pl_w->pos.y += pl_w->spd.y ;
	pl_w->spd.y += pl_w->acc.y ;
	if( pl_w->pos.y < pl_w->ground_y ) pl_w->pos.y = pl_w->ground_y ;
	pl_char_move( pl_w ) ;
}

/*--------------------------------------------------------------*/
static void rocket_next( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw )
{
	pl_w->pos.x += pl_w->spd.x ;
	pl_w->spd.x += pl_w->acc.x ;
	pl_w->pos.y += pl_w->spd.y ;
	pl_w->spd.y += pl_w->acc.y ;
	if( pl_w->pos.y < pl_w->ground_y ) pl_w->pos.y = pl_w->ground_y ;
	pl_char_move( pl_w ) ;
	if( SEN_AIM_ON() ){	/* mediums mod: COTA's return plays out (24 frames), then he stands / falls */
		pl_w->cg_prm = 0 ;
		if( ++pl_w->timer0 >= 24 ){
			if( !pl_w->routine_3 ){
				pl_stand_ret( pl_w ) ;
			} else {
				pl_w->acc.y = -DOT_Y( 0.375f ) ;
				pl_jump_ret( pl_w ) ;
			}
		}
		return ;
	}
	if( pl_w->cg_prm ){
		pl_w->cg_prm = 0 ;
		pl_w->routine_2 ++ ;
	}
}

/*--------------------------------------------------------------*/
static void rocket_end( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw )
{
	pl_w->pos.x += pl_w->spd.x ;
	pl_w->spd.x += pl_w->acc.x ;
	pl_w->pos.y += pl_w->spd.y ;
	pl_w->spd.y += pl_w->acc.y ;
	if( pl_w->pos.y < pl_w->ground_y ) pl_w->pos.y = pl_w->ground_y ;
	if( pl_char_move( pl_w ) < 0 ){
		if( !pl_w->routine_3 ){
			pl_stand_ret( pl_w ) ;
		} else {
			pl_w->acc.y = -DOT_Y( 0.375f ) ;
			pl_jump_ret( pl_w ) ;
		}
	}
}

static void plasma_init( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw );
static void plasma_wait( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw );
static void plasma_move( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw );
static void plasma_end( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw );

/*==============================================================*/
/*			A hyper combo										*/
/*==============================================================*/
static void sp_plasma( PLAYER_WORK *pl_w )
{
	static void ( *plasma_jmp[])( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw ) = {
		plasma_init, plasma_wait, plasma_move, plasma_end,
	} ;
	PL34_LOCAL_W *lw = ( PL34_LOCAL_W * )pl_w->tlocal ;

	plasma_jmp[pl_w->routine_2]( pl_w, lw ) ;
}

/*==============================================================*/
static void plasma_init( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw )
{
	if( pl_w->team_type == 6 ){
		pl_w->stop_move_flag = 0xff ;
		pl_w->stop_move_timer = 16 ;
	}
	pl_w->routine_2 ++ ;
	lw->unk_0b = 0 ;
	lw->unk_0c = 0 ;
	lw->unk_0d = 0 ;
	lw->unk_0e = 0 ;
	lw->unk_0f = 0 ;
	lw->unk_0a = 16 ;
	pl_dir_set( pl_w ) ;
	pl_w->spd.x = 0.0f ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.x = 0.0f ;
	pl_w->acc.y = 0.0f ;
	pl_w->pl_stance = STANCE_STAND ;
	pl_w->pos.y = pl_w->ground_y ;
	pl_sp_ef_set( pl_w ) ;
	pl_w->atck_no = pl34_at_rocket2 ;
	HIT_RESET( pl_w ) ;
	pl_voice_req( pl_w, 22 ) ;
	pl_char_set( pl_w, Char_Super, 0 ) ;
}

/*--------------------------------------------------------------*/
static void plasma_wait( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw )
{
	VEC3 ofs ;

	pl_w->delay_timer = 2 ;
	pl_w->hyper_bg_tm = 5 ;
	pl_w->stop_move_timer = ( pl_w->team_type == 6 ) ? 2 : 0 ;
	lw->unk_0a = 3 ;
	if( pl_char_move( pl_w ) < 0 ){
		pl_w->stop_move_flag = 0 ;
		pl_w->stop_move_timer = 0 ;
		pl_w->routine_2 ++ ;
		pl_char_set( pl_w, Char_Super, 1 ) ;
		pl_w->timer0 = 90 ;
		shl34_04_set( pl_w ) ;
		pl_voice_req( pl_w, 45 ) ;
		ofs.x = -200.0f ;
		ofs.y = 240.0f ;
		pl_hyper_start( pl_w, &ofs, 1 ) ;
	}
}

/*--------------------------------------------------------------*/
static void plasma_move( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw )
{
	lw->unk_0a = 3 ;
	pl_w->delay_timer = 2 ;
	pl_w->hyper_bg_tm = 5 ;
	pl_char_move( pl_w ) ;
	if( !sw_renda_ck( pl_w ) && !pl_w->timer0-- ){
		pl_w->delay_flag = 0 ;
		pl_w->delay_timer = 0 ;
		pl_w->hyper_bg = 0 ;
		pl_w->hyper_bg_tm = 0 ;
		pl_w->routine_2 ++ ;
		pl_char_set( pl_w, Char_Super, 2 ) ;
	}
}

/*--------------------------------------------------------------*/
static void plasma_end( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw )
{
	lw->unk_0a = 3 ;
	if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
}

static void force_init( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw );
static void force_move( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw );
static void force_end( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw );

/*==============================================================*/
static void sp_force( PLAYER_WORK *pl_w )
{
	static void ( *force_jmp[])( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw ) = {
		force_init, force_move, force_end,
	} ;
	PL34_LOCAL_W *lw = ( PL34_LOCAL_W * )pl_w->tlocal ;

	force_jmp[pl_w->routine_2]( pl_w, lw ) ;
}

/*==============================================================*/
static void force_init( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw )
{
	pl_w->routine_2 ++ ;
	pl_dir_set( pl_w ) ;
	pl_w->spd.x = 0.0f ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.x = 0.0f ;
	pl_w->acc.y = 0.0f ;
	pl_w->pl_stance = STANCE_STAND ;
	pl_w->pos.y = pl_w->ground_y ;
	pl_sp_ef_set( pl_w ) ;
	pl_gauge_add( pl_w, 5 ) ;
	pl_w->atck_no = pl34_at_force ;
	HIT_RESET( pl_w ) ;
	pl_char_set( pl_w, Char_Special, 22 ) ;
	pl_w->timer0 = 72 ;
	force_move( pl_w, lw ) ;
}

/*--------------------------------------------------------------*/
static void force_move( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw )
{
	if( pl_char_move( pl_w ) < 0 ){
		pl_w->routine_2 ++ ;
		pl_voice_req( pl_w, 21 ) ;
		pl_voice_req( pl_w, 47 ) ;
		shl34_01_set( pl_w, pl_w->atck_level ) ;
		force_end( pl_w, lw ) ;
	}
}

/*--------------------------------------------------------------*/
static void force_end( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw )
{
	pl_char_move( pl_w ) ;
	if( !--pl_w->timer0 ) pl_stand_ret( pl_w ) ;
}

static void snapback_init( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw );
static void snapback_move( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw );

/*==============================================================*/
/*			A kick that leaves the same effect as the heavy		*/
/*			kick												*/
/*==============================================================*/
static void sp_snapback( PLAYER_WORK *pl_w )
{
	static void ( *snapback_jmp[])( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw ) = {
		snapback_init, snapback_move,
	} ;
	PL34_LOCAL_W *lw = ( PL34_LOCAL_W * )pl_w->tlocal ;

	snapback_jmp[pl_w->routine_2]( pl_w, lw ) ;
}

/*==============================================================*/
static void snapback_init( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw )
{
	pl_w->routine_2 ++ ;
	pl_w->spd.x = 0.0f ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.x = 0.0f ;
	pl_w->acc.y = 0.0f ;
	pl_w->pl_stance = STANCE_STAND ;
	pl_color_set( pl_w, PC_DEFAULT ) ;
	pl_dir_set( pl_w ) ;
	pl_sp_ef_set( pl_w ) ;
	pl_w->atck_no = pl34_at_snapback ;
	HIT_RESET( pl_w ) ;
	pl_char_set( pl_w, Char_Special, 27 ) ;
	lw->kick_char.w = pl_w->char_no.w ;
}

/*--------------------------------------------------------------*/
static void snapback_move( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw )
{
	VEC3 ofs ;

	lw->kick_timer = 8 ;
	if( pl_char_move( pl_w ) < 0 ){
		pl_stand_ret( pl_w ) ;
		return ;
	}
	if( pl_w->cg_flag1 ){
		pl_w->cg_flag1 = 0 ;
		ofs.x = -80.0f ;
		ofs.y = DOT_Y( 64.0f ) ;
		pl_snap_flash( pl_w, &ofs ) ;
	}
}

static void flight_init( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw );
static void flight_move( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw );
static void flight_end( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw );
static void flight_color( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw );

/*==============================================================*/
/*			Flight: sets fly_flag for 900 frames (see			*/
/*			pl34_main); done again, it ends						*/
/*==============================================================*/
static void sp_fly( PLAYER_WORK *pl_w )
{
	static void ( *flight_jmp[])( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw ) = {
		flight_init, flight_move,
	} ;
	PL34_LOCAL_W *lw = ( PL34_LOCAL_W * )pl_w->tlocal ;

	flight_jmp[pl_w->routine_2]( pl_w, lw ) ;
}

/*==============================================================*/
static void flight_init( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw )
{
	if( pl_w->fly_flag ){
		flight_end( pl_w, lw ) ;
		return ;
	}
	pl_w->routine_2 ++ ;
	pl_dir_set( pl_w ) ;
	flight_color( pl_w, lw ) ;
	pl_w->fly_flag = 1 ;
	lw->fly_timer = 900 ;
	pl_w->pl_stance = STANCE_AIR ;
	pl_w->sjump_flag = 0 ;
	pl_w->jump_com_cnt = 0 ;
	pl_w->jump_dash_cnt = 0 ;
	pl_w->timer0 = 16 ;
	pl_w->spd.x = 0.0f ;
	pl_w->acc.x = 0.0f ;
	pl_w->spd.y = DOT_Y( 3.0f ) ;
	pl_w->acc.y = -DOT_Y( 0.25f ) ;
	pl_char_set( pl_w, Char_Fly, 0 ) ;
	flight_move( pl_w, lw ) ;
}

/*--------------------------------------------------------------*/
static void flight_move( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw )
{
	pl_w->pos.x += pl_w->spd.x ;
	pl_w->spd.x += pl_w->acc.x ;
	pl_w->pos.y += pl_w->spd.y ;
	pl_w->spd.y += pl_w->acc.y ;
	pl_char_move( pl_w ) ;
	if( !pl_w->timer0-- || ( pl_w->timer0 <= 8 && pl_w->pl_sw_now ) ) pl_stand_ret( pl_w ) ;
}

/*==============================================================*/
static void flight_end( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw )
{
	pl_w->fly_flag = 0 ;
	pl_w->spd.x = 0.0f ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.x = 0.0f ;
	pl_w->acc.y = 0.0f ;
	pl_w->acc.y = -DOT_Y( 0.375f ) ;
	if( lw->color_flag ){
		lw->color_flag = 0 ;
		pl_color_set( pl_w, PC_DEFAULT ) ;
	}
	pl_jump_ret( pl_w ) ;
}

static void stand_hk_init( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw );
static void stand_hk_end( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw );

/*==============================================================*/
/*			The heavy kick as a special move					*/
/*==============================================================*/
static void sp_stand_hk( PLAYER_WORK *pl_w )
{
	static void ( *stand_hk_jmp[])( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw ) = {
		stand_hk_init, stand_hk_end,
	} ;
	PL34_LOCAL_W *lw = ( PL34_LOCAL_W * )pl_w->tlocal ;

	stand_hk_jmp[pl_w->routine_2]( pl_w, lw ) ;
}

/*==============================================================*/
static void stand_hk_init( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw )
{
	pl_w->routine_2 ++ ;
	pl_w->char_no.b.no = 2 ;
	pl_gauge_add( pl_w, 2 ) ;
	if( pl_w->team_type == 3 ){
		pl_w->atck_no = pl34_at_upper ;
		HIT_RESET( pl_w ) ;
	} else {
		pl_w->atck_no = ATCK_STAND_HK ;
		HIT_RESET( pl_w ) ;
	}
	if( SEN_ON() ){	/* mediums mod: standing HK no longer launches, so the assist and counter use the launcher, standing MK's kick */
		pl_w->char_no.b.no = 1 ;
		if( pl_w->team_type != 3 ) pl_w->atck_no = ATCK_STAND_MK ;
	}
	pl_char_set( pl_w, Char_Stand_K, pl_w->char_no.b.no ) ;
}

/*--------------------------------------------------------------*/
static void stand_hk_end( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw )
{
	if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
}

static void hforce_init( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw );
static void hforce_wait( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw );
static void hforce_fire( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw );
static void hforce_end( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw );

/*==============================================================*/
/*			A hyper combo: three shots, one every 30 frames		*/
/*==============================================================*/
static void sp_hforce( PLAYER_WORK *pl_w )
{
	static void ( *hforce_jmp[])( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw ) = {
		hforce_init, hforce_wait, hforce_fire, hforce_end,
	} ;
	PL34_LOCAL_W *lw = ( PL34_LOCAL_W * )pl_w->tlocal ;

	hforce_jmp[pl_w->routine_2]( pl_w, lw ) ;
}

/*==============================================================*/
static void hforce_init( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw )
{
	if( pl_w->team_type == 6 ){
		pl_w->stop_move_flag = 0xff ;
		pl_w->stop_move_timer = 16 ;
	}
	pl_w->routine_2 ++ ;
	pl_dir_set( pl_w ) ;
	pl_w->spd.x = 0.0f ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.x = 0.0f ;
	pl_w->acc.y = 0.0f ;
	pl_w->pl_stance = STANCE_STAND ;
	pl_w->pos.y = pl_w->ground_y ;
	pl_sp_ef_set( pl_w ) ;
	pl_w->atck_no = pl34_at_hforce ;
	HIT_RESET( pl_w ) ;
	pl_char_set( pl_w, Char_Super, 3 ) ;
	hforce_wait( pl_w, lw ) ;
}

/*--------------------------------------------------------------*/
static void hforce_wait( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw )
{
	VEC3 ofs ;

	pl_w->delay_timer = 2 ;
	pl_w->hyper_bg_tm = 5 ;
	pl_w->stop_move_timer = ( pl_w->team_type == 6 ) ? 2 : 0 ;
	if( pl_char_move( pl_w ) < 0 ){
		pl_w->stop_move_flag = 0 ;
		pl_w->stop_move_timer = 0 ;
		pl_w->routine_2 ++ ;
		pl_w->timer0 = 1 ;
		pl_w->timer1 = 3 ;
		pl_voice_req( pl_w, 21 ) ;
		ofs.x = -DOT_X( 128.0f ) ;
		ofs.y = DOT_Y( 118.0f ) ;
		pl_hyper_start( pl_w, &ofs, 1 ) ;
		hforce_fire( pl_w, lw ) ;
	}
}

/*--------------------------------------------------------------*/
static void hforce_fire( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw )
{
	pl_w->delay_timer = 2 ;
	pl_w->hyper_bg_tm = 5 ;
	if( !--pl_w->timer0 ){
		if( shl34_01_set( pl_w, 2 ) ){
			pl_voice_req( pl_w, 47 ) ;
			if( !--pl_w->timer1 ){
				pl_w->delay_flag = 0 ;
				pl_w->delay_timer = 0 ;
				pl_w->hyper_bg = 0 ;
				pl_w->hyper_bg_tm = 0 ;
				pl_w->routine_2 ++ ;
				pl_char_set( pl_w, Char_Super, 4 ) ;
			}
		}
		pl_w->timer0 = 30 ;
	}
}

/*--------------------------------------------------------------*/
static void hforce_end( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw )
{
	if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
}

static void chouhatsu_init( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw );
static void chouhatsu_end( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw );

/*==============================================================*/
static void sp_chouhatsu( PLAYER_WORK *pl_w )
{
	static void ( *chouhatsu_jmp[])( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw ) = {
		chouhatsu_init, chouhatsu_end,
	} ;
	PL34_LOCAL_W *lw = ( PL34_LOCAL_W * )pl_w->tlocal ;

	chouhatsu_jmp[pl_w->routine_2]( pl_w, lw ) ;
}

/*==============================================================*/
static void chouhatsu_init( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw )
{
	pl_w->routine_2 ++ ;
	pl_w->spd.x = 0.0f ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.x = 0.0f ;
	pl_w->acc.y = 0.0f ;
	pl_char_set( pl_w, Char_Special, 30 ) ;
}

/*--------------------------------------------------------------*/
static void chouhatsu_end( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw )
{
	if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
}

static void hdrive_init( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw );
static void hdrive_wait( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw );
static void hdrive_rush( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw );
static void hdrive_fall( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw );
static void hdrive_end( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw );

/*==============================================================*/
/*			A hyper combo in the air: a rush that hits up to	*/
/*			nine times, then a fall								*/
/*==============================================================*/
static void sp_hdrive( PLAYER_WORK *pl_w )
{
	static void ( *hdrive_jmp[])( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw ) = {
		hdrive_init, hdrive_wait, hdrive_rush, hdrive_fall, hdrive_end,
	} ;
	PL34_LOCAL_W *lw = ( PL34_LOCAL_W * )pl_w->tlocal ;

	hdrive_jmp[pl_w->routine_2]( pl_w, lw ) ;
}

/*==============================================================*/
static void hdrive_init( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw )
{
	if( pl_w->team_type == 6 ){
		pl_w->stop_move_flag = 0xff ;
		pl_w->stop_move_timer = 16 ;
	}
	pl_w->routine_2 ++ ;
	pl_w->spd.x = 0.0f ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.x = 0.0f ;
	pl_w->acc.y = 0.0f ;
	pl_dir_set( pl_w ) ;
	pl_w->pl_stance = STANCE_AIR ;
	pl_w->atck_no = pl34_at_hdrive ;
	HIT_RESET( pl_w ) ;
	pl_char_set( pl_w, Char_Super, 5 ) ;
}

/*--------------------------------------------------------------*/
static void hdrive_wait( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw )
{
	VEC3 ofs ;

	pl_w->delay_timer = 2 ;
	pl_w->hyper_bg_tm = 5 ;
	pl_w->stop_move_timer = ( pl_w->team_type == 6 ) ? 2 : 0 ;
	if( pl_char_move( pl_w ) < 0 ){
		pl_w->stop_move_flag = 0 ;
		pl_w->stop_move_timer = 0 ;
		pl_w->routine_2 ++ ;
		pl_w->spd.x = pl_w->pl_dir ? DOT_X( 7.0f ) : -DOT_X( 7.0f ) ;
		pl_w->timer0 = 30 ;
		pl_w->timer1 = 9 ;
		ofs.x = -80.0f ;
		ofs.y = DOT_Y( 118.0f ) ;
		pl_hyper_start( pl_w, &ofs, 1 ) ;
		pls34_01_set( pl_w ) ;
		pl_char_set( pl_w, Char_Super, 6 ) ;
	}
}

/*--------------------------------------------------------------*/
static void hdrive_rush( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw )
{
	pl_w->delay_timer = 2 ;
	pl_w->hyper_bg_tm = 5 ;
	if( pl_w->cg_type ) pl_w->pos.x += pl_w->spd.x ;
	pl_w->spd.x += pl_w->acc.x ;
	pl_w->pos.y += pl_w->spd.y ;
	pl_w->spd.y += pl_w->acc.y ;
	pl_char_move( pl_w ) ;
	if( pl_w->hit_flag && pl_w->timer1 && pl_w->cg_prm ){
		if( --pl_w->timer1 ){
			pl_w->atck_no = pl34_at_hdrive ;
			HIT_RESET( pl_w ) ;
		} else {
			pl_w->timer0 = 1 ;
		}
	}
	if( !pl_w->timer0-- ){
		pl_w->delay_flag = 0 ;
		pl_w->delay_timer = 0 ;
		pl_w->hyper_bg = 0 ;
		pl_w->hyper_bg_tm = 0 ;
		pl_w->routine_2 ++ ;
		pl_w->atck_no = pl34_at_hdrive_end ;
		HIT_RESET( pl_w ) ;
		pl_w->spd.x = pl_w->pl_dir ? 5.0f : -5.0f ;
		pl_w->acc.x = pl_w->pl_dir ? -0.052083332f : 0.052083332f ;
		pl_w->spd.y = -5.0f ;
		pl_w->acc.y = -DOT_X( 0.375f ) ;
		pl_char_set( pl_w, Char_Super, 7 ) ;
	}
}

/*--------------------------------------------------------------*/
static void hdrive_fall( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw )
{
	pl_w->pos.x += pl_w->spd.x ;
	pl_w->spd.x += pl_w->acc.x ;
	pl_w->pos.y += pl_w->spd.y ;
	pl_w->spd.y += pl_w->acc.y ;
	pl_char_move( pl_w ) ;
	if( pl_w->pos.y < pl_w->ground_y ){
		flight_end( pl_w, lw ) ;
		pl_w->routine_2 ++ ;
		pl_w->pos.y = pl_w->ground_y ;
		pl_w->pl_stance = STANCE_STAND ;
		pl_char_set( pl_w, Char_Super, 8 ) ;
		pl_land_ef_set( pl_w ) ;
	}
}

/*--------------------------------------------------------------*/
static void hdrive_end( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw )
{
	if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
}
static void t_kick_init( PLAYER_WORK *pl_w );
static void t_kick_move( PLAYER_WORK *pl_w );
static void t_kick_land( PLAYER_WORK *pl_w );

/****************************************************************/
/*			The tag-in attack: he flies in and lands			*/
/****************************************************************/
void pl34_t_kick( PLAYER_WORK *pl_w )
{
	static void ( *t_kick_jmp[])( PLAYER_WORK *pl_w ) = {
		t_kick_init, t_kick_move, t_kick_land,
	} ;

	t_kick_jmp[pl_w->routine_2]( pl_w ) ;
}

/*==============================================================*/
static void t_kick_init( PLAYER_WORK *pl_w )
{
	pl_color_set( pl_w, PC_DEFAULT ) ;
	pl_w->routine_2 ++ ;
	pl_w->pl_stance = STANCE_AIR ;
	pl_w->spd.x = 30.0f ;
	pl_w->acc.x = 0.0f ;
	if( !pl_w->pl_dir ){
		pl_w->spd.x = -pl_w->spd.x ;
		pl_w->acc.x = -pl_w->acc.x ;
	}
	pl_w->spd.y = DOT_Y( 2.0f ) ;
	pl_w->acc.y = -DOT_Y( 0.375f ) ;
	pl_w->atck_no = pl34_at_t_kick ;
	HIT_RESET( pl_w ) ;
	pl_char_set( pl_w, Char_Special, 29 ) ;
}

/*--------------------------------------------------------------*/
static void t_kick_move( PLAYER_WORK *pl_w )
{
	pl_char_move( pl_w ) ;
	pl_w->pos.x += pl_w->spd.x ;
	pl_w->spd.x += pl_w->acc.x ;
	pl_w->pos.y += pl_w->spd.y ;
	pl_w->spd.y += pl_w->acc.y ;
	if( pl_w->pos.y <= pl_w->ground_y ){
		pl_w->pos.y = pl_w->ground_y ;
		pl_w->routine_2 ++ ;
		pl_char_set( pl_w, Char_Extra, 1 ) ;
		pl_land_ef_set( pl_w ) ;
		pl_voice_req( pl_w, 31 ) ;
	}
}

/*--------------------------------------------------------------*/
static void t_kick_land( PLAYER_WORK *pl_w )
{
	if( pl_char_move( pl_w ) < 0 ){
		pl_color_set( pl_w, PC_DEFAULT ) ;
		pl_stop_stand_ret( pl_w ) ;
	}
}

/****************************************************************/
/*			Can a throw start?									*/
/****************************************************************/
static int sen_med_throw( PLAYER_WORK *pl_w );
static void sen_throw_set( PLAYER_WORK *pl_w );
static void sen_throw( PLAYER_WORK *pl_w );

PLAYER_WORK *pl34_catch_ck( PLAYER_WORK *pl_w )
{
	PLAYER_WORK *em ;

	int med ;

	if( !( pl_w->atck_lever & ( KEY_FORWARD | KEY_BACK ) ) ) return 0 ;
	if( pl_w->atck_pk ) return 0 ;
	med = sen_med_throw( pl_w ) ;	/* mediums mod: ULTIMATE's MP throw, COTA's */
	if( !pl_w->atck_level && !med ) return 0 ;
	if( ( em = pl_catch_ck( pl_w ) ) ){
		if( pl_w->pl_stance == STANCE_AIR ) pl_w->catch_no = med ? 3 : 1 ;
		else if( pl_w->pl_stance == STANCE_STAND ) pl_w->catch_no = med ? 2 : 0 ;
		else return 0 ;
		return em ;
	}
	return 0 ;
}

static const Sint16 sen_hold_g[][4] = { { 0, 43, -2, 64 }, { 6, 120, 117, 149 }, { 12, 60, 112, 256 }, { 28, -21, 125, 64 }, { 34, -21, 125, 64 } } ;
static const Sint16 sen_hold_a[][4] = { { 0, 61, 115, 256 }, { 17, 51, 156, 32 }, { 30, 51, 156, 32 } } ;
/* the held one's pose, 4th column: this game's damage frame (Char_Damage animation * 16 + frame) showing COTA's grabbed pose
   at that moment. Read off the COTA recomp's RAM with Psylocke, Wolverine and Cyclops held (their 13,n and drawn sprite each frame),
   each drawing matched against the same character's MvC2 damage frames (pixel-identical or nearest by silhouette); per moment the
   frame two of the three agree on, else Psylocke's (pixel-exact, and the positions are hers). COTA's 13,n numbering differs per
   character, MvC2's damage animations do not */
static void sen_hold_put( PLAYER_WORK *pl_w, PLAYER_WORK *em, const Sint16 ( *k )[4], int n, int t )
{
	int i ;
	Float fwd = pl_w->disp_dir ? 1.0f : -1.0f ;

	if( !em || t < 0 ) return ;
	for( i = 0 ; i < n - 1 && t >= k[i + 1][0] ; i ++ ) ;
	em->pos.x = pl_w->pos.x + fwd * DOT_X( ( Float )k[i][1] ) ;
	em->pos.y = pl_w->pos.y + DOT_Y( ( Float )k[i][2] ) ;
	em->disp_dir = pl_w->disp_dir ^ 1 ;
	{	/* COTA in a corner (recomp, Psylocke against the wall): the held one stays at the screen's edge and he is pushed
		   back by what it would pass, never pulled forward (this game's edge: pl_wall_ck's eye +-285) */
		Float lim = scr_work.eye[0].x + fwd * 285.0f, over = ( em->pos.x - lim ) * fwd ;

		if( over > 0.0f ){
			em->pos.x = lim ;
			pl_w->pos.x -= fwd * over ;
		}
	}
	if( k[i][3] >= 0 ){	/* the damage frame: animation * 16 + frame; held there */
		Uint32 *tbl = ( Uint32 * )( em->char_adrs + em->char_ofs ) ;
		Sint8 *f ;

		tbl = ( Uint32 * )( em->char_adrs + tbl[Char_Damage] ) ;
		f = ( Sint8 * )( tbl[k[i][3] >> 4] + em->char_adrs ) + ( k[i][3] & 15 ) * 20 ;
		if( em->char_no.b.grp != Char_Damage || em->char_no.b.no != ( k[i][3] >> 4 ) || em->cg_adrs != f ) pl_char_set2( em, Char_Damage, ( Sint8 )( k[i][3] >> 4 ), k[i][3] & 15 ) ;
		em->cg_ctr = 0x7f ;
	}
}
/* COTA's HP throw (11,39 / 11,40 then the aim): where it holds the one it grabbed, frame by frame from the throw's start,
   read off the recomp's RAM (ground: throw start 11,39, the aim at t29; air: 11,40, the aim at t8). Down / straight / up = atck_level 0 / 1 / 2 */
static const Sint16 sen_hpg[3][14][4] = {
	{ { 0, 43, -2, 64 }, { 13, 120, 117, 149 }, { 21, 143, 17, 272 }, { 29, 124, -15, 272 }, { 35, 134, -1, 0 }, { 41, 127, 0, 0 }, { 48, 142, 29, 208 }, { 49, 143, 15, 208 }, { 50, 143, 0, 208 }, { 55, 143, 0, 208 } },
	{ { 0, 43, -2, 64 }, { 13, 120, 117, 149 }, { 21, 143, 17, 272 }, { 29, 143, 17, 272 }, { 35, 139, 49, 48 }, { 41, 121, 44, 64 }, { 48, 123, 47, 80 }, { 49, 143, 47, 80 }, { 54, 143, 47, 80 } },
	{ { 0, 43, -2, 64 }, { 13, 120, 117, 149 }, { 21, 143, 17, 272 }, { 29, 110, 87, 64 }, { 35, 83, 97, 64 }, { 41, 81, 101, 64 }, { 48, 89, 105, 64 }, { 49, 99, 113, 64 }, { 50, 110, 121, 64 }, { 51, 121, 130, 64 }, { 52, 132, 139, 64 }, { 53, 143, 147, 64 }, { 54, 143, 158, 64 }, { 59, 143, 158, 64 } },
} ;
static const int sen_hpg_n[3] = { 10, 9, 14 } ;
static const Sint16 sen_hpa[3][10][4] = {
	{ { 0, 85, 44, 32 }, { 8, 60, 2, 32 }, { 14, 87, 9, 16 }, { 20, 88, 11, 16 }, { 27, 102, 39, 208 }, { 28, 120, 25, 208 }, { 29, 120, 10, 208 }, { 34, 120, 10, 208 } },
	{ { 0, 85, 44, 32 }, { 8, 85, 44, 32 }, { 14, 89, 56, 64 }, { 20, 90, 57, 64 }, { 27, 90, 58, 80 }, { 28, 113, 58, 80 }, { 29, 120, 58, 80 }, { 34, 120, 58, 80 } },
	{ { 0, 85, 44, 32 }, { 8, 76, 63, 64 }, { 14, 76, 100, 64 }, { 19, 77, 97, 64 }, { 25, 87, 105, 64 }, { 26, 97, 113, 64 }, { 27, 108, 121, 64 }, { 28, 119, 130, 64 }, { 29, 120, 139, 64 }, { 34, 120, 139, 64 } },
} ;
static const int sen_hpa_n[3] = { 8, 8, 10 } ;
static void sen_hp_hold( PLAYER_WORK *pl_w, int air )
{
	int lv = pl_w->atck_level > 2 ? 1 : pl_w->atck_level, t = pl_w->timer0 + ( air ? 9 : 30 ) ;	/* Build 14: + 1, the turn's own (was a frame late) */

	if( t <= ( air ? 8 : 29 ) ) lv = 1 ;	/* before the aim: the same in all three */
	if( !pl_w->catch_w || pl_w->catch_w->catch_type ) return ;	/* let go (sen_hp_end) */
	if( !air && ( t == 13 || t == 21 ) ){	/* Build 15: on the ground COTA steps him back as the arm goes out (recomp, all three aims:
						   x 550 -> 542 at t13, -> 519 at t21, and he stays there); the held one goes with him (its rows are from him) */
		pl_w->pos.x -= ( pl_w->disp_dir ? 1.0f : -1.0f ) * DOT_X( t == 13 ? 8.0f : 23.0f ) ;
	}
	if( air ) sen_hold_put( pl_w, pl_w->catch_w, sen_hpa[lv], sen_hpa_n[lv], t ) ;
	else sen_hold_put( pl_w, pl_w->catch_w, sen_hpg[lv], sen_hpg_n[lv], t ) ;
}

/* mediums mod (Build 14): COTA's HP throw end. COTA has no fist that carries: the fist is part of his picture (11,25-30) and
   he keeps holding (the tables above, to their last row) and lets go himself on that row's frame. Read off the recomp's RAM
   (Psylocke, Wolverine, Cyclops): ground let go at t55 / 54 / 59 (down / straight / up), air t34; his 23,x from t62 / 59 / 68,
   air t41 / 40 / 41. The thrown one leaves at 8.33 dots a frame forward, nothing up, falling 0.5625 dots a frame per frame
   (this game's thrown fall, caught_blow), tumbling with no air recovery, down on landing (straight away for down) */
static const Sint8 sen_hp_ret[2][3] = { { 62, 59, 68 }, { 41, 40, 41 } } ;
/* Build 14: the aim's frame the fist comes out (recomp: 18, the air's up 16) */
static int sen_fist_at( PLAYER_WORK *pl_w, int air )
{
	return air && pl_w->atck_level == 2 ? 16 : 18 ;
}
static int sen_hp_end( PLAYER_WORK *pl_w, int air )
{
	int lv = pl_w->atck_level > 2 ? 1 : pl_w->atck_level, t = pl_w->timer0 + ( air ? 9 : 30 ) ;
	int rel = air ? sen_hpa[lv][sen_hpa_n[lv] - 1][0] : sen_hpg[lv][sen_hpg_n[lv] - 1][0] ;
	PLAYER_WORK *em = pl_w->catch_w ;

	if( t == rel && em && em->routine_1 == PL_CAUGHT && !em->catch_type ){
		em->catch_w = pl_w ;
		em->dm_hit_w = pl_w ;
		em->catch_type = 1 ;
		em->pl_dir = pl_w->pl_dir ^ 1 ;	/* facing him, as held (COTA's too) */
		em->pl_stance = STANCE_AIR ;
		em->atck_no = pl34_at_throw ;	/* this game's HP throw's damage */
		pl_w->atck_no = pl34_at_throw ;
	}
	return t >= sen_hp_ret[air][lv] ;
}
int pl34_cota_blow( PLAYER_WORK *em )
{
	PLAYER_WORK *pl_w = em->catch_w ;

	if( !pl_w || pl_w->pl_type != PL_SENTINEL || !SEN_AIM_ON() || pl_w->routine_1 != PL_CATCH ) return 0 ;
	if( ( pl_w->catch_no & CATCH_NO_MASK ) > 1 ) return 0 ;
	em->spd.x = ( pl_w->disp_dir ? 1.0f : -1.0f ) * DOT_X( 25.0f / 3.0f ) ;
	em->spd.y = 0.0f ;
	em->recover_timer = 127 ;
	em->timer1 = 2 ;
	pl_char_set( em, Char_Damage, 18 ) ;
	return 1 ;
}
/* the tumble: COTA's 9,23 drawings match this game's damage 18, 19, then 20, four frames each (Cyclops, all exact; Psylocke and
   Wolverine also end on 20 after 19), then 26 on landing (COTA's 9,26 = damage 26, both games) */
void pl34_cota_blow_fly( PLAYER_WORK *em )
{
	if( ++ em->timer1 == 6 ) pl_char_set( em, Char_Damage, 19 ) ;
	else if( em->timer1 == 10 ) pl_char_set( em, Char_Damage, 20 ) ;
	if( em->timer1 > 100 ) em->timer1 = 100 ;
}

/* mediums mod (Build 12): the HP throw aimed as COTA's (02E45C): stick down / none / up -> 0 / 1 / 2 (atck_level, so
   the fist, its links and the held one's place take this game's down / straight / up Rocket Punch kinds); his pictures
   COTA's 11,26/25/27 (air 11,29/28/30), back with 23,3/1/5 (air 23,9/7/11): Char_Extra 17-28 (gen_sen AIMS). First COTA's
   wind-up (02DAC8 / 02DB2E: 11,39, 29 frames; air 11,40, 8: Char_Extra 29 / 30), the stick read at its end (02E45C, $c6 =
   the stick held, pl_sw_new). The fist leaves on COTA's flagged frame (the 4th: 18 frames in, 16 for 11,30); the return is 24 frames.
   The held one keeps this game's straight-throw places (the hidden arm overlay, type straight) */
static int sen_aim( PLAYER_WORK *pl_w )
{
	if( pl_w->pl_sw_new & KEY_DOWN ) return 0 ;	/* the stick held now (COTA $c6) */
	if( pl_w->pl_sw_new & KEY_UP ) return 2 ;
	return 1 ;
}

/*==============================================================*/
static void nml_catch_set( PLAYER_WORK *pl_w )
{
	PL34_LOCAL_W *lw = ( PL34_LOCAL_W * )pl_w->tlocal ;
	VEC3 ofs ;
	void *ew ;

	if( pl_w->atck_lever & KEY_BACK ){
		pl_w->pl_dir = pl_w->pl_dir ^ 1 ;
		pl_w->disp_dir = pl_w->disp_dir ^ 1 ;
	}
	pl_w->hit_stop = 10 ;
	pl_w->routine_2 = pl_w->routine_3 = 0 ;
	pl_w->spd.x = 0.0f ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.x = 0.0f ;
	pl_w->acc.y = 0.0f ;
	scr_excep_set( pl_w, 5, 5 ) ;
	ofs.x = -120.0f ;
	ofs.y = DOT_Y( 48.0f ) ;
	nage_hit_set( pl_w, &ofs ) ;
	lw->fist_end_flag = 0 ;
	catch_gauge_add( pl_w ) ;
	pl_w->timer0 = 0 ;
	if( SEN_AIM_ON() ){
		pl_w->atck_level = 1 ;
		pl_w->timer0 = -29 ;
		pl_char_set( pl_w, Char_Extra, 29 ) ;
		/* Build 15: COTA's grab has no hit stop at the catch: the held one is at the first row's place on the catch's own frame
		   (recomp: t0), not left standing through this game's 10-frame stop */
		pl_w->hit_stop = 0 ;
		sen_hold_put( pl_w, pl_w->catch_w, sen_hpg[1], sen_hpg_n[1], 0 ) ;
		mvc1_snd_req( 0x17b ) ;	/* Build 14: COTA's grab sound (recomp: 0x1ff, this game's own catch sound, and 0x17b) */
	} else {
		pl_char_set( pl_w, Char_Special, 0 ) ;
		pl_w->atck_level = 1 ;
	}
	if( ( ew = pls34_00_set2( pl_w, 1 ) ) ) pl_catch_pass( pl_w, ew ) ;
	else pl_stand_ret( pl_w ) ;
}

/*==============================================================*/
static void jump_catch_set( PLAYER_WORK *pl_w )
{
	PL34_LOCAL_W *lw = ( PL34_LOCAL_W * )pl_w->tlocal ;
	VEC3 ofs ;
	void *ew ;

	pl_w->hit_stop = 10 ;
	pl_w->routine_2 = pl_w->routine_3 = 0 ;
	pl_w->spd.x = 0.0f ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.x = 0.0f ;
	pl_w->acc.y = 0.0f ;
	scr_excep_set( pl_w, 5, 5 ) ;
	ofs.x = -120.0f ;
	ofs.y = DOT_Y( 48.0f ) ;
	nage_hit_set( pl_w, &ofs ) ;
	lw->fist_end_flag = 0 ;
	catch_gauge_add( pl_w ) ;
	pl_w->timer0 = 0 ;
	if( SEN_AIM_ON() ){
		pl_w->atck_level = 1 ;
		pl_w->timer0 = -8 ;
		pl_char_set( pl_w, Char_Extra, 30 ) ;
		pl_w->hit_stop = 0 ;	/* Build 15: as on the ground */
		sen_hold_put( pl_w, pl_w->catch_w, sen_hpa[1], sen_hpa_n[1], 0 ) ;
		mvc1_snd_req( 0x17b ) ;	/* Build 14: as on the ground; and again on the aim (air only, recomp) */
	} else {
		pl_char_set( pl_w, Char_Special, 14 ) ;
		pl_w->atck_level = 1 ;
	}
	if( ( ew = pls34_00_set2( pl_w, 4 ) ) ) pl_catch_pass( pl_w, ew ) ;
	else pl_jump_ret( pl_w ) ;
}

/****************************************************************/
/*			Start the throw that pl34_catch_ck chose			*/
/****************************************************************/
void pl34_catch_set( PLAYER_WORK *pl_w )
{
	static void ( *catch_set_jmp[])( PLAYER_WORK *pl_w ) = {
		nml_catch_set, jump_catch_set, sen_throw_set, sen_throw_set,
	} ;

	catch_set_jmp[pl_w->catch_no & CATCH_NO_MASK]( pl_w ) ;
}

/*==============================================================*/
static void nml_catch_fire( PLAYER_WORK *pl_w )
{
	PL34_LOCAL_W *lw = ( PL34_LOCAL_W * )pl_w->tlocal ;
	int aim = SEN_AIM_ON() ;

	pl_char_move( pl_w ) ;
	if( aim ) sen_hp_hold( pl_w, 0 ) ;	/* COTA's hold till he lets go */
	if( aim ){	/* COTA: no fist; he throws it himself */
		pl_w->cg_prm = 0 ;
		if( pl_w->timer0 >= 0 && sen_hp_end( pl_w, 0 ) ){
			pl_w->routine_2 = 2 ;
			pl_w->timer0 = 0 ;
			pl_char_set( pl_w, Char_Extra, 20 + pl_w->atck_level ) ;
			return ;
		}
		if( ++ pl_w->timer0 == 0 ){
			pl_w->atck_level = sen_aim( pl_w ) ;
			pl_char_set( pl_w, Char_Extra, 17 + pl_w->atck_level ) ;
		} else if( pl_w->timer0 == sen_fist_at( pl_w, 0 ) ){	/* Build 14: COTA's fist (recomp: its objects, voice 0x1e1, whoosh 0x17a) */
			int i ;
			for( i = 0 ; i < 4 ; i ++ ) shl34_05_set( pl_w, 12, ( Uint8 )( ( 0 * 3 + pl_w->atck_level ) * 4 + i ), 0.0f, 0.0f ) ;
			pl_voice_req( pl_w, 20 ) ;
			pl_voice_req( pl_w, 37 ) ;
		}
		return ;
	}
	if( pl_w->cg_prm ){
		pl_w->cg_prm = 0 ;
		if( !( pl_w->ef_w = shl34_00_set_1( pl_w, aim ? pl_w->atck_level + 0 : 1 ) ) ) lw->fist_end_flag = 1 ;
		else pl_catch_pass( pl_w, pl_w->ef_w ) ;
		pl_w->routine_2 ++ ;
		pl_voice_req( pl_w, 37 ) ;
	}
}

/*--------------------------------------------------------------*/
static void nml_catch_wait( PLAYER_WORK *pl_w )
{
	PL34_LOCAL_W *lw = ( PL34_LOCAL_W * )pl_w->tlocal ;

	if( lw->fist_end_flag ){
		pl_w->routine_2 ++ ;
		pl_w->timer0 = 0 ;
		if( SEN_AIM_ON() ) pl_char_set( pl_w, Char_Extra, 20 + pl_w->atck_level ) ;
		else pl_char_set( pl_w, Char_Special, 1 ) ;
	}
	pl_char_move( pl_w ) ;
}

/*--------------------------------------------------------------*/
static void nml_catch_next( PLAYER_WORK *pl_w )
{
	pl_char_move( pl_w ) ;
	if( SEN_AIM_ON() ){	/* COTA's 23,x: its 24 frames, then back */
		pl_w->cg_prm = 0 ;
		if( ++ pl_w->timer0 >= 24 ){
			SCR_EXCEP_SET ;
			pl_stand_ret( pl_w ) ;
		}
		return ;
	}
	if( pl_w->cg_prm ){
		pl_w->cg_prm = 0 ;
		pl_w->routine_2 ++ ;
	}
}

/*--------------------------------------------------------------*/
static void nml_catch_end( PLAYER_WORK *pl_w )
{
	if( pl_char_move( pl_w ) < 0 ){
		SCR_EXCEP_SET ;
		pl_stand_ret( pl_w ) ;
	}
}

/*==============================================================*/
static void nml_catch( PLAYER_WORK *pl_w )
{
	static void ( *nml_catch_jmp[])( PLAYER_WORK *pl_w ) = {
		nml_catch_fire, nml_catch_wait, nml_catch_next, nml_catch_end,
	} ;

	nml_catch_jmp[pl_w->routine_2]( pl_w ) ;
}

/*==============================================================*/
static void jump_catch_fire( PLAYER_WORK *pl_w )
{
	PL34_LOCAL_W *lw = ( PL34_LOCAL_W * )pl_w->tlocal ;
	int aim = SEN_AIM_ON() ;

	pl_char_move( pl_w ) ;
	if( aim ) sen_hp_hold( pl_w, 1 ) ;
	if( aim ){	/* COTA: no fist; he throws it himself */
		pl_w->cg_prm = 0 ;
		if( pl_w->timer0 >= 0 && sen_hp_end( pl_w, 1 ) ){
			pl_w->routine_2 = 2 ;
			pl_w->timer0 = 0 ;
			pl_char_set( pl_w, Char_Extra, 26 + pl_w->atck_level ) ;
			return ;
		}
		if( ++ pl_w->timer0 == 0 ){
			pl_w->atck_level = sen_aim( pl_w ) ;
			pl_char_set( pl_w, Char_Extra, 23 + pl_w->atck_level ) ;
			mvc1_snd_req( 0x17b ) ;	/* Build 14: COTA's air aim sound (recomp: 11,28-30 + 0) */
		} else if( pl_w->timer0 == sen_fist_at( pl_w, 1 ) ){	/* Build 14: COTA's fist (recomp: its objects, voice 0x1e1, whoosh 0x17a) */
			int i ;
			for( i = 0 ; i < 4 ; i ++ ) shl34_05_set( pl_w, 12, ( Uint8 )( ( 1 * 3 + pl_w->atck_level ) * 4 + i ), 0.0f, 0.0f ) ;
			pl_voice_req( pl_w, 20 ) ;
			pl_voice_req( pl_w, 37 ) ;
		}
		return ;
	}
	if( pl_w->cg_prm ){
		pl_w->cg_prm = 0 ;
		if( !( pl_w->ef_w = shl34_00_set_1( pl_w, aim ? pl_w->atck_level + 3 : 4 ) ) ) lw->fist_end_flag = 1 ;
		else pl_catch_pass( pl_w, pl_w->ef_w ) ;
		pl_w->routine_2 ++ ;
		pl_voice_req( pl_w, 37 ) ;
	}
}

/*--------------------------------------------------------------*/
static void jump_catch_wait( PLAYER_WORK *pl_w )
{
	PL34_LOCAL_W *lw = ( PL34_LOCAL_W * )pl_w->tlocal ;

	if( lw->fist_end_flag ){
		pl_w->routine_2 ++ ;
		pl_w->timer0 = 0 ;
		if( SEN_AIM_ON() ) pl_char_set( pl_w, Char_Extra, 26 + pl_w->atck_level ) ;
		else pl_char_set( pl_w, Char_Special, 15 ) ;
	}
	pl_char_move( pl_w ) ;
}

/*--------------------------------------------------------------*/
static void jump_catch_next( PLAYER_WORK *pl_w )
{
	pl_char_move( pl_w ) ;
	if( SEN_AIM_ON() ){	/* COTA's 23,x: its 24 frames, then back */
		pl_w->cg_prm = 0 ;
		if( ++ pl_w->timer0 >= 24 ){
			SCR_EXCEP_SET ;
			pl_jump_ret( pl_w ) ;
		}
		return ;
	}
	if( pl_w->cg_prm ){
		pl_w->cg_prm = 0 ;
		pl_w->routine_2 ++ ;
	}
}

/*--------------------------------------------------------------*/
static void jump_catch_end( PLAYER_WORK *pl_w )
{
	if( pl_char_move( pl_w ) < 0 ){
		SCR_EXCEP_SET ;
		pl_jump_ret( pl_w ) ;
	}
}

/*==============================================================*/
static void jump_catch( PLAYER_WORK *pl_w )
{
	static void ( *jump_catch_jmp[])( PLAYER_WORK *pl_w ) = {
		jump_catch_fire, jump_catch_wait, jump_catch_next, jump_catch_end,
	} ;

	jump_catch_jmp[pl_w->routine_2]( pl_w ) ;
}

/****************************************************************/
/*			A throw in progress									*/
/****************************************************************/
void pl34_catch( PLAYER_WORK *pl_w )
{
	static void ( *catch_jmp[])( PLAYER_WORK *pl_w ) = {
		nml_catch, jump_catch, sen_throw, sen_throw,
	} ;

	pl_w->catch_flag = 1 ;
	catch_jmp[pl_w->catch_no & CATCH_NO_MASK]( pl_w ) ;
}

/****************************************************************/
void pl34_hold( PLAYER_WORK *pl_w )
{
}

/****************************************************************/
void pl34_sp_unison( PLAYER_WORK *pl_w )
{
	pl_w->routine_2 = pl_w->routine_3 = pl_w->routine_1 = PL_NORM ;
	switch( pl_w->pl_personal ){
	case 0:
		pl_w->pl_sp_type = pl34_sp_hforce ;
		break ;
	case 1:
		pl_w->pl_sp_type = pl34_sp_hforce ;
		break ;
	case 2:
		pl_w->pl_sp_type = pl34_sp_hforce ;
		break ;
	}
	act_st_set( pl_w, N_SUPER ) ;
}

/****************************************************************/
void pl34_sp_gattai( PLAYER_WORK *pl_w )
{
	pl_w->routine_2 = pl_w->routine_3 = pl_w->routine_1 = PL_NORM ;
	switch( pl_w->pl_personal ){
	case 0:
		pl_w->pl_sp_type = pl34_sp_hforce ;
		break ;
	case 1:
		pl_w->pl_sp_type = pl34_sp_hforce ;
		break ;
	case 2:
		pl_w->pl_sp_type = pl34_sp_hforce ;
		break ;
	}
	act_st_set( pl_w, N_SUPER ) ;
}

/****************************************************************/
void pl34_sp_assist( PLAYER_WORK *pl_w )
{
	pl_w->routine_2 = pl_w->routine_3 = pl_w->routine_1 = PL_NORM ;
	switch( pl_w->pl_personal ){
	case 0:
		pl_w->pl_sp_type = pl34_sp_rocket ;
		pl_w->atck_level = 0 ;
		sen_rocket_lv( pl_w, 1 ) ;	/* mediums mod: the medium one */
		break ;
	case 1:
		pl_w->pl_sp_type = pl34_sp_stand_hk ;
		pl_w->atck_level = 0 ;
		break ;
	case 2:
		pl_w->pl_sp_type = pl34_sp_force ;
		pl_w->atck_level = 0 ;
		break ;
	}
	act_st_set( pl_w, N_SPECIAL ) ;
}

/****************************************************************/
void pl34_sp_zero( PLAYER_WORK *pl_w )
{
	pl_w->routine_2 = pl_w->routine_3 = pl_w->routine_1 = PL_NORM ;
	switch( pl_w->pl_personal ){
	case 0:
		pl_w->pl_sp_type = pl34_sp_rocket ;
		pl_w->atck_level = 0 ;
		sen_rocket_lv( pl_w, 1 ) ;	/* mediums mod: the medium one */
		break ;
	case 1:
		pl_w->pl_sp_type = pl34_sp_stand_hk ;
		pl_w->atck_level = 0 ;
		break ;
	case 2:
		pl_w->pl_sp_type = pl34_sp_force ;
		pl_w->atck_level = 0 ;
		break ;
	}
	act_st_set( pl_w, N_SPECIAL ) ;
}

/*==============================================================*/
static void flight_color( PLAYER_WORK *pl_w, PL34_LOCAL_W *lw )
{
	lw->color_flag = 1 ;
	ef_color_set( pl_w, 3, 2, 1 ) ;
}

/****************************************************************/
/*			Clear the work, all but drone_cnt					*/
/****************************************************************/
void pl34_tlocal_init( PLAYER_WORK *pl_w )
{
	PL34_LOCAL_W *lw = ( PL34_LOCAL_W * )pl_w->tlocal ;
	Uint8 keep = lw->drone_cnt ;

	memset( pl_w->tlocal, 0, sizeof( pl_w->tlocal ) ) ;
	lw->drone_cnt = keep ;
}

/* where the heavy kick's effects appear, in 16.16 */
static Sint32 kick_eff_ofs[][2] = {
	{ 0x400000, 0x300000 },
	{ 0x780000, 0x540000 },
	{ 0x600000, 0x9e0000 },
} ;

/*==============================================================*/
static void kick_eff_set( PLAYER_WORK *pl_w, Uint8 no )
{
	VEC3 pos ;

	pos.x = pl_w->pos.x ;
	pos.y = pl_w->pos.y ;
	if( !pl_w->disp_dir ) pos.x -= kick_eff_ofs[no][0] * 1.6666666f / 65536.0f ;
	else pos.x += kick_eff_ofs[no][0] * 1.6666666f / 65536.0f ;
	pos.y += kick_eff_ofs[no][1] * 2.142857f / 65536.0f ;
	if( !no ) pl_se_req( pl_w, 73 ) ;
	burst_set( pl_w, &pos, 1, 0x409 ) ;
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "s_pl34.c" End of File	*/

/*==============================================================*/
/*	mediums mod: ULTIMATE's Rocket Punch has COTA's three		*/
/*	angles on its three buttons. COTA's medium (straight out)	*/
/*	is MvC2's heavy fist, and COTA's heavy MvC2's strongest		*/
/*	(F, D, DF): so MP takes the straight one with its own row,	*/
/*	HP the strongest's angle with the heavy's row. The assist	*/
/*	and its counter are the medium								*/
/*==============================================================*/
extern int mod_med( PLAYER_WORK *pl_w ) ;	/* mod_moves.c */
extern int mod_med_on( PLAYER_WORK *pl_w ) ;

static void sen_rocket_lv( PLAYER_WORK *pl_w, int assist )
{
	PL34_LOCAL_W *lw = ( PL34_LOCAL_W * )pl_w->tlocal ;

	lw->unk_11 = 0 ;
	if( !mod_ultimate( PL_SENTINEL ) ) return ;
	if( assist ? mod_med_on( pl_w ) : mod_med( pl_w ) ){
		lw->unk_11 = 1 ;
		pl_w->atck_level = 1 ;
	} else if( !assist && pl_w->atck_level == 1 ){
		lw->unk_11 = 2 ;
		pl_w->atck_level = 2 ;
	}
}

/*==============================================================*/
/*	mediums mod: X-Men: Children of the Atom's MP throw, with	*/
/*	ULTIMATE's Sentinel on and the medium buttons: forward or	*/
/*	back + MP. He grabs, lifts them overhead and hurls them		*/
/*	(COTA's 11,0 on the ground, 11,22 in the air, its release	*/
/*	frame and place). HP keeps this game's grabbing-fist throw,	*/
/*	which is COTA's HP throw. All by the frame counts			*/
/*==============================================================*/
static int sen_med_throw( PLAYER_WORK *pl_w )
{
	return mod_ultimate( PL_SENTINEL ) && mod_med( pl_w ) ;
}

/* where the held one is: frame, forward, up (dots), to the release */
/* COTA's held-opponent places (frame from the throw's start, dots forward / up from Sentinel), read off the COTA recomp's RAM
   (opponent work 0xff4400 vs Sentinel 0xff4000, every frame of anim 11,0 / 11,22). COTA snaps, it doesn't slide.
   The last entry is the release frame (11,0 frame 4 = t34, 11,22 frame 4 = t30). */
static void sen_throw_set( PLAYER_WORK *pl_w )
{
	PLAYER_WORK *em = pl_w->catch_w ;

	if( pl_w->atck_lever & KEY_BACK ){
		pl_w->pl_dir = pl_w->pl_dir ^ 1 ;
		pl_w->disp_dir = pl_w->disp_dir ^ 1 ;
	}
	pl_w->hit_stop = 10 ;
	pl_w->routine_2 = pl_w->routine_3 = 0 ;
	pl_w->timer0 = 0 ;
	pl_w->spd.x = pl_w->spd.y = pl_w->acc.x = pl_w->acc.y = 0.0f ;
	scr_excep_set( pl_w, 5, 5 ) ;
	catch_gauge_add( pl_w ) ;
	em->disp_dir = pl_w->disp_dir ^ 1 ;
	em->pl_dir = em->disp_dir ;
	pl_w->atck_level = 1 ;
	pl_char_set( pl_w, Char_Extra, ( pl_w->catch_no & CATCH_NO_MASK ) == 3 ? 12 : 11 ) ;
	/* Build 15: COTA's grab has no hit stop at the catch: the held one is at the first row's place on the catch's own frame
	   (recomp: t0), not left standing through this game's 10-frame stop */
	pl_w->hit_stop = 0 ;
	if( ( pl_w->catch_no & CATCH_NO_MASK ) == 3 ) sen_hold_put( pl_w, em, sen_hold_a, 3, 0 ) ;
	else sen_hold_put( pl_w, em, sen_hold_g, 5, 0 ) ;
	catch_se_req( pl_w ) ;
	mvc1_snd_req( 0x17b ) ;	/* Build 14: COTA's grab sound (recomp: 0x1ff, this game's catch sound, and 0x17b) */
}

static void sen_throw( PLAYER_WORK *pl_w )
{
	PLAYER_WORK *em = pl_w->catch_w ;
	int air = ( pl_w->catch_no & CATCH_NO_MASK ) == 3, t = pl_w->timer0 + 1, n = air ? 3 : 5, i ;	/* Build 14: + 1, the turn's own */
	const Sint16 ( *k )[4] = air ? sen_hold_a : sen_hold_g ;

	if( pl_w->routine_2 == 0 ){
		sen_hold_put( pl_w, em, k, n, t ) ;
		( void )i ;
		if( t == k[n - 1][0] - 6 ) pl_se_req( pl_w, SE_SWING_H ) ;
		if( t >= k[n - 1][0] ){	/* COTA's release frame */
			pl_w->routine_2 ++ ;
			if( em ){
				em->dm_hit_w = pl_w ;
				em->catch_type = 1 ;
				em->pl_dir = pl_w->pl_dir ;
				em->pl_stance = STANCE_AIR ;
				em->atck_no = PL34_AT_THROW_M ;
			}
			pl_w->atck_no = PL34_AT_THROW_M ;
			scr_excep_clr() ;
		}
	}
	pl_w->timer0 ++ ;
	if( pl_char_move( pl_w ) < 0 ){
		SCR_EXCEP_SET ;
		if( air ) pl_jump_ret( pl_w ) ;
		else pl_stand_ret( pl_w ) ;
	}
}

/*	and COTA's touches: the steam he vents standing still (COTA: 1 frame in 256 at random), the sparks when he is hit, and the win pose's oval with its voice */
/* mediums mod (Build 11): COTA's walk (02E930) moves in steps, not at a speed: on each frame's first turn x += the step
   its frame flag ($3d) picks from the table at 02E9AE (forward walk COTA 0,1, back walk 0,2; these walks are COTA's frame
   for frame). lw->unk_0d: the frame (+1) whose step is done, in his work so netplay's rollback keeps it */
static const Sint8 sen_walk_f[18] = { 11, 6, 11, 0, 0, 0, 0, 14, 42, 14, 7, 8, 0, 0, 0, 0, 33, 26 } ;
static const Sint8 sen_walk_b[28] = { -5, -6, -6, -6, -6, -6, -5, -3, 0, -2, -3, -4, -5, -5, -5, -6, -6, -6, -6, -6, -5, -3, 0, -3, -3, -4, -5, -5 } ;
int sen_walk_step( PLAYER_WORK *pl_w, Float *spd )
{
	PL34_LOCAL_W *lw = ( PL34_LOCAL_W * )pl_w->tlocal ;
	Uint32 *tbl ;
	int back, at, n, next ;

	if( !mod_ultimate( PL_SENTINEL ) || pl_w->char_no.b.grp != Char_Stand || ( pl_w->char_no.b.no & ~( 1 | 8 ) ) != 2 ) return 0 ;
	back = pl_w->char_no.b.no & 1 ;
	n = back ? 28 : 18 ;
	tbl = ( Uint32 * )( pl_w->char_adrs + pl_w->char_ofs ) ;
	tbl = ( Uint32 * )( pl_w->char_adrs + tbl[Char_Stand] ) ;
	at = ( int )( ( ( Uint8 * )pl_w->cg_adrs - ( ( Uint8 * )pl_w->char_adrs + tbl[pl_w->char_no.b.no] ) ) / 20 ) ;
	if( at < 0 || at >= n ) return 0 ;
	next = pl_w->cg_ctr <= 1 ? ( at + 1 < n ? at + 1 : 0 ) : at ;	/* the frame shown after this turn's pl_char_move */
	*spd = 0.0f ;
	if( lw->unk_0d != next + 1 ){
		lw->unk_0d = ( Uint8 )( next + 1 ) ;
		*spd = ( pl_w->pl_dir ? 1.0f : -1.0f ) * DOT_X( ( Float )( back ? sen_walk_b[next] : sen_walk_f[next] ) ) ;
	}
	return 1 ;
}

/* Build 14: after the turn's pl_jmp (pl_main.c): COTA's sounds on his getting up (19,0 here 17,0; recomp: 0x140 on its first
   frame, 0x17c two later). The time in the animation from its frames; once a turn (hit stop runs no pl_jmp) */
void pl34_post( PLAYER_WORK *pl_w )
{
	Uint32 *tbl ;
	Uint8 *a, *p ;
	int t ;

	int g = pl_w->char_no.b.grp, n = pl_w->char_no.b.no ;

	if( pl_w->pl_type != PL_SENTINEL || !mod_ultimate( PL_SENTINEL ) ) return ;
	if( !( g == 17 && n == 0 ) && !( g == Char_Crouch && ( n == 0 || n == 2 ) ) ) return ;
	tbl = ( Uint32 * )( pl_w->char_adrs + pl_w->char_ofs ) ;
	tbl = ( Uint32 * )( pl_w->char_adrs + tbl[g] ) ;
	a = ( Uint8 * )pl_w->char_adrs + tbl[n] ;
	t = 0 ;
	for( p = a ; p < ( Uint8 * )pl_w->cg_adrs && p < a + 20 * 64 ; p += 20 ) t += p[2] ;
	t += ( ( Uint8 * )pl_w->cg_adrs )[2] - pl_w->cg_ctr ;
	if( g == Char_Crouch ){	/* Build 15 (the user's call): his get-up's servo (COTA 0x17c) going down and standing up, on their first frame */
		if( t == 0 ) mvc1_snd_req( 0x17c ) ;
		return ;
	}
	if( t == 0 ) pl_se_req( pl_w, SE_SWING_L ) ;	/* COTA 0x140, its shared swing: this game's */
	if( t == 2 ) mvc1_snd_req( 0x17c ) ;
}

static void sen_main_fx( PLAYER_WORK *pl_w )
{
	PL34_LOCAL_W *lw = ( PL34_LOCAL_W * )pl_w->tlocal ;
	static const Sint16 spot[4][2] = { { 20, 120 }, { -30, 80 }, { 10, 160 }, { -10, 60 } } ;
	Float fwd = pl_w->disp_dir ? 1.0f : -1.0f ;

	if( !mod_ultimate( PL_SENTINEL ) ) return ;
	if( !( pl_w->char_no.b.grp == Char_Stand && ( pl_w->char_no.b.no & ~( 1 | 8 ) ) == 2 ) ) lw->unk_0d = 0 ;	/* Build 11: a new walk starts with its first step */
	/* a dive ended any other way (a hyper combo, a hit, a throw) leaves no dive behind for the next jump */
	if( !( pl_w->char_no.b.grp == Char_Extra && ( pl_w->char_no.b.no == 2 || pl_w->char_no.b.no == 3 ) ) ) lw->unk_0e = 0 ;
	/* COTA's footsteps (its walk, 02E930): on its frames marked 0x80 (forward, COTA 0,1: frames 3 and 11; back, 0,2: 8 and
	   22; these walks are COTA's frame for frame) a small quake (COTA 0x18 forward, 0x1c back: scr_quake_2's levels 4 and
	   5) and its stomp, 0x176. Found by the frame's place in the animation: the 22:55 build looked for this game's stomp
	   sound on the frame (31), which the walks' frames do not carry, so it never shook. Not over a quake already going */
	/* Build 14 (the sound audit): COTA queues the stomp and the quake the turn before the step's picture (recomp: forward 11,
	   49, 95, the picture at 12, 50, 96): here (before the turn's pl_char_move) on the frame before it, its last turn but one;
	   the stomp (31) from here, the walks' frames carry none now (gen_sen SECLR) */
	if( pl_w->char_no.b.grp == Char_Stand && ( pl_w->char_no.b.no & ~( 1 | 8 ) ) == 2 && pl_w->cg_ctr == 2 ){
		Uint32 *tbl = ( Uint32 * )( pl_w->char_adrs + pl_w->char_ofs ) ;
		int back = pl_w->char_no.b.no & 1, at ;

		tbl = ( Uint32 * )( pl_w->char_adrs + tbl[Char_Stand] ) ;
		at = ( int )( ( ( Uint8 * )pl_w->cg_adrs - ( ( Uint8 * )pl_w->char_adrs + tbl[pl_w->char_no.b.no] ) ) / 20 ) ;
		if( back ? ( at == 7 || at == 21 ) : ( at == 2 || at == 10 ) ){
			pl_voice_req( pl_w, 31 ) ;
			if( !scr_work.quake_level ){
				scr_work.quake_level = back ? 5 : 4 ;
				scr_work.quake_flag = 1 ;
			}
		}
	}
	/* COTA 02B6FC: standing still (its $a0 0: not walking, crouching or flying) the steam 1 frame in 256, by its random
	   (001332) & 0xff; here this game's random, the one both sides of netplay share */
	if( pl_w->routine_1 == PL_NORM && pl_w->act_st == N_STAND && pl_w->char_no.b.grp == Char_Stand && pl_w->char_no.b.no == 0 ){
		if( !( nlRand() & 0xff ) ) sen_steam_set( pl_w, 0 ) ;
	}
	if( pl_w->routine_1 == PL_DAMAGE && pl_w->vital_new ){
		if( !( lw->unk_06 & 7 ) ){
			int s = ( lw->unk_06 >> 3 ) & 3 ;
			shl34_05_set( pl_w, 10, ( Uint8 )s, pl_w->pos.x + fwd * DOT_X( ( Float )spot[s][0] ), pl_w->pos.y + DOT_Y( ( Float )spot[s][1] ) ) ;
		}
		lw->unk_06 ++ ;
	} else if( pl_w->routine_1 == PL_DAMAGE ) lw->unk_06 = 0 ;
}

static void sen_win_fx( PLAYER_WORK *pl_w )
{
	PL34_LOCAL_W *lw = ( PL34_LOCAL_W * )pl_w->tlocal ;
	Float fwd = pl_w->disp_dir ? 1.0f : -1.0f ;

	if( !mod_ultimate( PL_SENTINEL ) || ( pl_w->type != 0 && pl_w->type != 2 ) ) return ;
	if( lw->unk_06 < 255 && ++lw->unk_06 == 20 ){
		shl34_05_set( pl_w, 11, 0, pl_w->pos.x + fwd * DOT_X( 40.0f ), pl_w->pos.y + DOT_Y( 140.0f ) ) ;
		mvc1_snd_req( 0x1e4 ) ;
	}
}
