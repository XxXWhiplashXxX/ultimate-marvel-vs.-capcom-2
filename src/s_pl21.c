/* Charlie (character 21): command checks, normal attacks, appearance, win and lose poses, special
   moves and hyper combos, throws and the partner moves. */
#include "player.h"
#include "vec.h"
#include "scr.h"
#include "flashing.h"
extern void hitmark_set( VEC3 *pos, Uint16 dir, int no, Uint8 b ) ;
extern void nage_seikou( VEC3 *pos ) ;	/* nage.c: a throw's sparks */
#include "vs_sys.h"
#include "work.h"
#include "sound.h"
#include "hit.h"
#include "effect.h"
#include "pl_com.h"
#include "pl_dmg.h"
#include "combo.h"
#include "pl_sub.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_char.h"
#include "pl_color.h"
#include "pl21_def.h"
#include "mod_sfa3.h"
#include "burst_ef.h"

/* speeds for a jump that starts straight up */
typedef struct SMR_SPD {
	Float	spd_x, spd_y, acc_y;
} SMR_SPD;

/* speeds for a jump */
typedef struct JUMP_SPD {
	Float	spd_x, acc_x, spd_y, acc_y;
} JUMP_SPD;

void pl21_main( PLAYER_WORK *pl_w );
void pl21_com_ck( PLAYER_WORK *pl_w );
void pl21_atck_set( PLAYER_WORK *pl_w );
void pl21_atck( PLAYER_WORK *pl_w );
void pl21_dash( PLAYER_WORK *pl_w );
void pl21_noki( PLAYER_WORK *pl_w );
void pl21_appear( PLAYER_WORK *pl_w );
void pl21_win( PLAYER_WORK *pl_w );
void pl21_sp_atck( PLAYER_WORK *pl_w );
PLAYER_WORK *pl21_catch_ck( PLAYER_WORK *pl_w );
void pl21_catch_set( PLAYER_WORK *pl_w );
void pl21_catch( PLAYER_WORK *pl_w );
void pl21_hold( PLAYER_WORK *pl_w );
int pl21_delay_ck( PLAYER_WORK *pl_w );
void pl21_t_kick( PLAYER_WORK *pl_w );
void pl21_upper( PLAYER_WORK *pl_w );
void pl21_sp_unison( PLAYER_WORK *pl_w );
void pl21_sp_gattai( PLAYER_WORK *pl_w );
void pl21_sp_assist( PLAYER_WORK *pl_w );
void pl21_sp_zero( PLAYER_WORK *pl_w );
#define FM_SPARKS 52	/* mediums mod: the white screen's sparks, a hit each */
#define FM_FALL 58		/* they come into sight, falling */
#define FM_LAND 103		/* and the blast as they land */
#define FM_DONE ( FM_LAND + 26 )	/* and the move's end */
#define FM_CATCH	3
static void fm_place( PLAYER_WORK *em, PLAYER_WORK *pl_w ) ;

/* each attack's table: standing and crouching, jumping, super jumping */
static Sint8 lp_tbl[4] = {  1,  2,  1,  2 } ;
static Sint8 mp_tbl[4] = { -1,  2, -1,  2 } ;
static Sint8 hp_tbl[4] = { -1, -1, -1, -1 } ;
static Sint8 lk_tbl[4] = {  1,  2,  1,  2 } ;
static Sint8 mk_tbl[4] = { -1,  2, -1,  2 } ;
static Sint8 hk_tbl[4] = { -1, -1, -1, -1 } ;
static Sint8 j_lp_tbl[4] = {  1,  2,  1,  2 } ;
static Sint8 j_mp_tbl[4] = { -1,  2, -1,  2 } ;
static Sint8 j_hp_tbl[4] = { -1, -1, -1, -1 } ;
static Sint8 j_lk_tbl[4] = {  1,  2,  1,  2 } ;
static Sint8 j_mk_tbl[4] = { -1,  2, -1,  2 } ;
static Sint8 j_hk_tbl[4] = { -1, -1, -1, -1 } ;
static Sint8 sj_lp_tbl[4] = {  1,  2,  0,  2 } ;
static Sint8 sj_mp_tbl[4] = { -1,  2,  1,  2 } ;
static Sint8 sj_hp_tbl[4] = { -1, -1, -1,  2 } ;
static Sint8 sj_lk_tbl[4] = {  1,  2,  1,  2 } ;
static Sint8 sj_mk_tbl[4] = { -1,  2, -1,  2 } ;
static Sint8 sj_hk_tbl[4] = { -1, -1, -1, -1 } ;

extern int mod_ultimate( int type ) ;			/* mediums mod: the port's (nl_am.c) */
extern int mod_switch( int side, int which ) ;

/*==============================================================*/
/* mediums mod: his ultimate version's own moves, and whether the medium buttons are on */
static int ch_own( PLAYER_WORK *pl_w )
{
	return !pl_w->cpu_flag && mod_ultimate( PL_CHARLIE ) ;
}

/* was the button just pressed a medium one? */
static int ch_med_btn( PLAYER_WORK *pl_w )
{
	Uint16 sw = ( pl_w->pl_sw_new ^ pl_w->pl_sw_old ) | pl_w->pl_sw_now ;

	return ch_own( pl_w ) && !mod_switch( pl_w->pl_no, MOD_SW_NO_MED )
		&& ( sw & ( KEY_MP | KEY_MK ) ) && !( sw & ( KEY_LP_REAL | KEY_LK_REAL ) ) ;
}

/* a special pressed with a medium button takes the heavy one's way, marked as the medium one: kept in his own work,
   so a rollback takes it back too */
static void ch_med_set( PLAYER_WORK *pl_w )
{
	PL21_LOCAL_W *lw = ( PL21_LOCAL_W * )pl_w->tlocal ;

	lw->med_flag = !pl_w->atck_level && ch_med_btn( pl_w ) ;
	if( lw->med_flag ) pl_w->atck_level = 1 ;
}

/* an assist's or a counter's special: the medium one */
static void ch_partner_med( PLAYER_WORK *pl_w )
{
	PL21_LOCAL_W *lw = ( PL21_LOCAL_W * )pl_w->tlocal ;

	lw->med_flag = mod_ultimate( PL_CHARLIE ) ;
}

static int ch_med( PLAYER_WORK *pl_w )
{
	return (( PL21_LOCAL_W * )pl_w->tlocal )->med_flag && pl_w->atck_level ;
}

/* commands: time or steps, kind, the special move, then the stick and buttons */
static Uint16 com_sonic[] = { 40, COM_GROUND, pl21_sp_sonic, 0, KEY_BACK, KEY_FORWARD, KEY_PUNCH } ;	/* Sonic Boom */
static Uint16 com_smr[] = { 40, COM_GROUND, pl21_sp_smr, 0, KEY_DOWN, KEY_UP, KEY_KICK } ;	/* Somersault Shell */
static Uint16 com_moonsault[] = { 3, COM_AIR, pl21_sp_moonsault, 0, KEY_UP, KEY_UP | KEY_FORWARD, KEY_FORWARD, KEY_KICK } ;	/* Moonsault Slash */
static Uint16 com_break[] = { 3, COM_GROUND | COM_HYPER | COM_ALL_SW, pl21_sp_break, 0, KEY_DOWN, KEY_DOWN | KEY_FORWARD, KEY_FORWARD, KEY_PUNCH } ;	/* Sonic Break (hyper) */
static Uint16 com_blitz[] = { 3, COM_GROUND | COM_HYPER | COM_ALL_SW, pl21_sp_blitz, 0, KEY_DOWN, KEY_DOWN | KEY_FORWARD, KEY_FORWARD, KEY_KICK } ;	/* Crossfire Blitz (hyper) */
static Uint16 com_mission[] = { 3, COM_GROUND | COM_HYPER | COM_ALL_SW, pl21_sp_mission, 0, KEY_DOWN, KEY_DOWN | KEY_BACK, KEY_BACK, KEY_PUNCH } ;	/* mediums mod: Final Mission (hyper) */
static Uint16 com_justice[] = { 3, COM_GROUND | COM_HYPER | COM_ALL_SW, pl21_sp_justice, 0, KEY_DOWN, KEY_DOWN | KEY_BACK, KEY_BACK, KEY_KICK } ;	/* Somersault Justice (hyper) */

static void ( *pl21_tbl[28])( PLAYER_WORK *pl_w ) = {
	pl21_main,
	pl21_com_ck,
	pl21_atck_set,
	pl21_atck,
	pl21_dash,
	pl21_noki,
	pl21_appear,
	pl21_win,
	pl21_sp_atck,
	( void (*)( PLAYER_WORK *pl_w ) )pl21_catch_ck,	/* returns a value */
	pl21_catch_set,
	pl21_catch,
	pl21_hold,
	( void ( * )( PLAYER_WORK *pl_w ) )pl21_delay_ck,
	pl21_t_kick,
	pl21_upper,
	pl21_sp_unison,
	pl21_sp_gattai,
	pl21_sp_assist,
	pl21_sp_zero,
} ;

static Uint8 sonic_ck( PLAYER_WORK *pl_w );
static Uint8 smr_ck( PLAYER_WORK *pl_w );
static Uint8 moonsault_ck( PLAYER_WORK *pl_w );
static Uint8 break_ck( PLAYER_WORK *pl_w );
static Uint8 blitz_ck( PLAYER_WORK *pl_w );
static Uint8 justice_ck( PLAYER_WORK *pl_w );
static Uint8 mission_ck( PLAYER_WORK *pl_w );	/* mediums mod */
static int snapback_ck( PLAYER_WORK *pl_w );
static int chouhatsu_ck( PLAYER_WORK *pl_w );
static int justice_delay_ck( PLAYER_WORK *pl_w );
static int blitz_delay_ck( PLAYER_WORK *pl_w );
static int break_delay_ck( PLAYER_WORK *pl_w );

/****************************************************************/
void pl21_tbl_set( PLAYER_WORK *pl_w )
{
	int i ;
	void ( **tbl )( PLAYER_WORK *pl_w ) = pl_w->pl_tbl ;

	for( i = 0 ; i < 28 ; i++ ) tbl[i] = pl21_tbl[i] ;
}

/****************************************************************/
/*			Commands											*/
/****************************************************************/
void pl21_com_ck( PLAYER_WORK *pl_w )
{
	if( pl_v_combi_ck( pl_w ) ) return ;
	if( pl_assist_ck( pl_w ) ) return ;
	if( pl_change_ck( pl_w ) ) return ;
	if( pl_vcounter_ck( pl_w ) ) return ;
	if( mission_ck( pl_w ) ) return ;	/* mediums mod */
	if( justice_ck( pl_w ) ) return ;
	if( blitz_ck( pl_w ) ) return ;
	if( sonic_ck( pl_w ) ) return ;
	if( smr_ck( pl_w ) ) return ;
	if( moonsault_ck( pl_w ) ) return ;
	if( break_ck( pl_w ) ) return ;
	if( snapback_ck( pl_w ) ) return ;
	if( chouhatsu_ck( pl_w ) ) return ;
	pl_dash_ck( pl_w ) ;
	pl_sjump_ck( pl_w ) ;
}

/*==============================================================*/
static Uint8 sonic_ck( PLAYER_WORK *pl_w )
{
	PL21_LOCAL_W *lw = ( PL21_LOCAL_W * )pl_w->tlocal ;

	if( !com_tame_ck( pl_w, com_sonic, &pl_w->com_w0 ) ) return 0 ;
	if( lw->shot_flag ) return 0 ;
	com_sw_set( pl_w, &pl_w->com_w0 ) ;
	ch_med_set( pl_w ) ;	/* mediums mod */
	pl_w->routine_1 = PL_NORM ;
	pl_w->routine_2 = pl_w->routine_3 = 0 ;
	pl_w->pl_sp_type = pl21_sp_sonic ;
	act_st_set( pl_w, N_SPECIAL ) ;
	return 1 ;
}

/*==============================================================*/
static Uint8 smr_ck( PLAYER_WORK *pl_w )
{
	if( !com_tame_ck( pl_w, com_smr, &pl_w->com_w1 ) ) return 0 ;
	com_sw_set( pl_w, &pl_w->com_w1 ) ;
	ch_med_set( pl_w ) ;	/* mediums mod */
	pl_w->routine_1 = PL_NORM ;
	pl_w->routine_2 = pl_w->routine_3 = 0 ;
	pl_w->pl_sp_type = pl21_sp_smr ;
	act_st_set( pl_w, N_SPECIAL ) ;
	return 1 ;
}

/*==============================================================*/
/*			In the air, once a jump unless it is a super		*/
/*			jump												*/
/*==============================================================*/
static Uint8 moonsault_ck( PLAYER_WORK *pl_w )
{
	if( !com_nml_ck( pl_w, com_moonsault, &pl_w->com_w2 ) ) return 0 ;
	com_sw_set( pl_w, &pl_w->com_w2 ) ;
	ch_med_set( pl_w ) ;	/* mediums mod */
	if( pl_w->jump_com_cnt && !pl_w->sjump_flag ) return 0 ;
	pl_w->jump_com_cnt ++ ;
	pl_w->routine_1 = PL_NORM ;
	pl_w->routine_2 = pl_w->routine_3 = 0 ;
	pl_w->pl_sp_type = pl21_sp_moonsault ;
	act_st_set( pl_w, N_SPECIAL ) ;
	return 1 ;
}

/*==============================================================*/
static Uint8 break_ck( PLAYER_WORK *pl_w )
{
	if( !com_nml_ck( pl_w, com_break, &pl_w->com_w3 ) ) return 0 ;
	if( !*pl_w->gauge_level ) return 0 ;
	com_sw_set( pl_w, &pl_w->com_w3 ) ;
	pl_w->routine_1 = PL_NORM ;
	pl_w->routine_2 = pl_w->routine_3 = 0 ;
	pl_w->pl_sp_type = pl21_sp_break ;
	act_st_set( pl_w, N_SUPER ) ;
	return 1 ;
}

/*==============================================================*/
static Uint8 blitz_ck( PLAYER_WORK *pl_w )
{
	if( !com_nml_ck( pl_w, com_blitz, &pl_w->com_w4 ) ) return 0 ;
	if( !*pl_w->gauge_level ) return 0 ;
	com_sw_set( pl_w, &pl_w->com_w4 ) ;
	pl_w->routine_1 = PL_NORM ;
	pl_w->routine_2 = pl_w->routine_3 = 0 ;
	pl_w->pl_sp_type = pl21_sp_blitz ;
	act_st_set( pl_w, N_SUPER ) ;
	return 1 ;
}

/*==============================================================*/
static Uint8 mission_ck( PLAYER_WORK *pl_w )	/* mediums mod: all three levels */
{
	if( !ch_own( pl_w ) ) return 0 ;
	if( !com_nml_ck( pl_w, com_mission, &pl_w->com_w6 ) ) return 0 ;
	if( *pl_w->gauge_level < 3 ) return 0 ;
	com_sw_set( pl_w, &pl_w->com_w6 ) ;
	pl_w->routine_1 = PL_NORM ;
	pl_w->routine_2 = pl_w->routine_3 = 0 ;
	pl_w->pl_sp_type = pl21_sp_mission ;
	act_st_set( pl_w, N_SUPER ) ;
	return 1 ;
}

/*==============================================================*/
static Uint8 justice_ck( PLAYER_WORK *pl_w )
{
	if( !com_nml_ck( pl_w, com_justice, &pl_w->com_w5 ) ) return 0 ;
	if( !*pl_w->gauge_level ) return 0 ;
	com_sw_set( pl_w, &pl_w->com_w5 ) ;
	pl_w->routine_1 = PL_NORM ;
	pl_w->routine_2 = pl_w->routine_3 = 0 ;
	pl_w->pl_sp_type = pl21_sp_justice ;
	act_st_set( pl_w, N_SUPER ) ;
	return 1 ;
}

/*==============================================================*/
static int snapback_ck( PLAYER_WORK *pl_w )
{
	if( !pl_snapback_ck( pl_w ) ) return 0 ;
	if( !*pl_w->gauge_level ) return 0 ;
	pl_w->pl_sp_type = pl21_sp_snapback ;
	pl_w->routine_1 = PL_NORM ;
	act_st_set( pl_w, N_SUPER ) ;
	pl_w->routine_2 = pl_w->routine_3 = 0 ;
	return 1 ;
}

/*==============================================================*/
static int chouhatsu_ck( PLAYER_WORK *pl_w )
{
	if( !pl_chouhatsu_ck( pl_w, 7 ) ) return 0 ;
	pl_w->pl_sp_type = pl21_sp_chouhatsu ;
	pl_w->routine_1 = PL_NORM ;
	act_st_set( pl_w, N_SPECIAL ) ;
	pl_w->routine_2 = pl_w->routine_3 = 0 ;
	return 1 ;
}

/****************************************************************/
/*			Hyper combos entered during another move, done		*/
/*			when it ends										*/
/****************************************************************/
int pl21_delay_ck( PLAYER_WORK *pl_w )
{
	if( justice_delay_ck( pl_w ) || blitz_delay_ck( pl_w ) || break_delay_ck( pl_w ) ) return 1 ;
	return 0 ;
}

/*==============================================================*/
static int justice_delay_ck( PLAYER_WORK *pl_w )
{
	if( !com_nml_ck( pl_w, com_justice, &pl_w->com_w5 ) ) return 0 ;
	if( !*pl_w->gauge_level ) return 0 ;
	pl_w->delay_sp_type = 3 ;
	return 1 ;
}

/*==============================================================*/
static int blitz_delay_ck( PLAYER_WORK *pl_w )
{
	if( !com_nml_ck( pl_w, com_blitz, &pl_w->com_w4 ) ) return 0 ;
	if( !*pl_w->gauge_level ) return 0 ;
	pl_w->delay_sp_type = 4 ;
	return 1 ;
}

/*==============================================================*/
static int break_delay_ck( PLAYER_WORK *pl_w )
{
	if( !com_nml_ck( pl_w, com_break, &pl_w->com_w3 ) ) return 0 ;
	if( !*pl_w->gauge_level ) return 0 ;
	pl_w->delay_sp_type = 2 ;
	return 1 ;
}

/****************************************************************/
void pl21_main( PLAYER_WORK *pl_w )
{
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
void pl21_atck_set( PLAYER_WORK *pl_w )
{
	static void ( *atck_set_jmp[])( PLAYER_WORK *pl_w ) = {
		nml_atck, jump_atck_ck, jump_atck, nml_atck,
	} ;

	atck_set_jmp[pl_w->atck_type]( pl_w ) ;
}

/*==============================================================*/
static void nml_atck( PLAYER_WORK *pl_w )
{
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
		pl_se_req( pl_w, SE_SWING_M ) ;
		pl_w->chain_tbl = mp_tbl ;
		pl_w->nml_level = 1 ;
		break ;
	case 2:
		pl_w->char_no.b.no = 2 ;
		pl_w->atck_no = ATCK_STAND_HP ;
		if( pl_w->atck_lever & KEY_FORWARD ){
			pl_w->char_no.b.no = 3 ;
			pl_w->atck_no = pl21_at_fwd_hp ;
		}
		pl_se_req( pl_w, SE_SWING_H ) ;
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
		pl_se_req( pl_w, SE_SWING_M ) ;
		pl_w->chain_tbl = mp_tbl ;
		pl_w->nml_level = 1 ;
		break ;
	case 2:
		pl_w->char_no.b.no = 2 ;
		pl_w->atck_no = ATCK_CROUCH_HP ;
		pl_se_req( pl_w, SE_SWING_H ) ;
		pl_w->chain_tbl = hp_tbl ;
		pl_w->nml_level = 2 ;
		break ;
	}
	HIT_RESET( pl_w ) ;
	pl_char_set( pl_w, Char_Crouch_P, pl_w->char_no.b.no ) ;
}

/*==============================================================*/
/*			The heavy kick has two forms with the stick held	*/
/*			forward or back										*/
/*==============================================================*/
static void stand_kick( PLAYER_WORK *pl_w )
{
	switch( pl_w->nml_no ){
	case 0:
		pl_w->char_no.b.no = 0 ;
		pl_w->atck_no = ATCK_STAND_LK ;
		pl_se_req( pl_w, SE_SWING_L ) ;
		if( ( pl_w->atck_lever & ( KEY_FORWARD | KEY_BACK ) ) && ch_own( pl_w ) ){	/* mediums mod: Knee Bazooka */
			pl_w->routine_2 = 1 ;
			pl_w->routine_3 = 0 ;
			pl_w->char_no.b.no = CH21_EXT_KNEE ;
			pl_w->atck_no = pl21_at_knee ;
		}
		pl_w->chain_tbl = lk_tbl ;
		pl_w->nml_level = 0 ;
		break ;
	case 1:
		pl_w->char_no.b.no = 1 ;
		pl_w->atck_no = ATCK_STAND_MK ;
		pl_se_req( pl_w, SE_SWING_M ) ;
		pl_w->chain_tbl = mk_tbl ;
		pl_w->nml_level = 1 ;
		break ;
	case 2:
		if( pl_w->atck_lever & KEY_FORWARD ){
			pl_w->routine_2 = 2 ;
			pl_w->char_no.b.no = 4 ;
			pl_w->atck_no = pl21_at_fwd_hk ;
			pl_w->spd.x = pl_w->pl_dir ? DOT_X( 4.0f ) : -DOT_X( 4.0f ) ;
			pl_w->acc.x = 0.0f ;
		} else if( pl_w->atck_lever & KEY_BACK ){
			pl_w->routine_2 = 1 ;
			pl_w->char_no.b.no = 3 ;
			pl_w->atck_no = pl21_at_back_hk ;
		} else {
			pl_w->char_no.b.no = 2 ;
			pl_w->atck_no = ATCK_STAND_HK ;
		}
		pl_se_req( pl_w, SE_SWING_H ) ;
		pl_w->chain_tbl = hk_tbl ;
		pl_w->nml_level = 2 ;
		break ;
	}
	HIT_RESET( pl_w ) ;
	pl_char_set( pl_w, pl_w->atck_no == pl21_at_knee ? 20 : Char_Stand_K, pl_w->char_no.b.no ) ;	/* mediums mod: 20: Knee Bazooka */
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
		pl_se_req( pl_w, SE_SWING_H ) ;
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
	if( ( pl_w->atck_pk == 0 && ( pl_w->jump_atk_cnt & JATK_P_MASK ) )
	 || ( pl_w->atck_pk != 0 && ( pl_w->jump_atk_cnt & JATK_K_MASK ) ) ) jump_atck( pl_w ) ;
}

/*==============================================================*/
static void jump_atck( PLAYER_WORK *pl_w )
{
	if( pl_w->atck_pk == 1 ) jump_kick( pl_w ) ;
	else jump_punch( pl_w ) ;
}

/*==============================================================*/
static void jump_punch( PLAYER_WORK *pl_w )
{
	switch( pl_w->nml_no ){
	case 0:
		pl_w->char_no.b.no = 0 ;
		pl_w->atck_no = ATCK_JUMP_LP ;
		pl_se_req( pl_w, SE_SWING_L ) ;
		if( !pl_w->sjump_flag ) pl_w->chain_tbl = j_lp_tbl ;
		else pl_w->chain_tbl = sj_lp_tbl ;
		pl_w->nml_level = 0 ;
		break ;
	case 1:
		pl_w->char_no.b.no = 1 ;
		pl_w->atck_no = ATCK_JUMP_MP ;
		pl_se_req( pl_w, SE_SWING_M ) ;
		if( !pl_w->sjump_flag ) pl_w->chain_tbl = j_mp_tbl ;
		else pl_w->chain_tbl = sj_mp_tbl ;
		pl_w->nml_level = 1 ;
		break ;
	case 2:
		pl_w->char_no.b.no = 2 ;
		pl_w->atck_no = ATCK_JUMP_HP ;
		pl_se_req( pl_w, SE_SWING_H ) ;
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
static void jump_kick( PLAYER_WORK *pl_w )
{
	switch( pl_w->nml_no ){
	case 0:
		if( pl_w->atck_lever & KEY_DOWN ){
			pl_w->char_no.b.no = 0 ;
			pl_w->atck_no = pl21_at_jdown_lk ;
		} else {
			pl_w->char_no.b.no = 3 ;
			pl_w->atck_no = ATCK_JUMP_LK ;
		}
		pl_se_req( pl_w, SE_SWING_L ) ;
		if( !pl_w->sjump_flag ) pl_w->chain_tbl = j_lk_tbl ;
		else pl_w->chain_tbl = sj_lk_tbl ;
		pl_w->nml_level = 0 ;
		break ;
	case 1:
		pl_w->char_no.b.no = 4 ;
		pl_w->atck_no = ATCK_JUMP_MK ;
		pl_se_req( pl_w, SE_SWING_M ) ;
		if( !pl_w->sjump_flag ) pl_w->chain_tbl = j_mk_tbl ;
		else pl_w->chain_tbl = sj_mk_tbl ;
		pl_w->nml_level = 1 ;
		break ;
	case 2:
		pl_w->char_no.b.no = 5 ;
		pl_w->atck_no = ATCK_JUMP_HK ;
		pl_se_req( pl_w, SE_SWING_H ) ;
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
static void lever_atck1( PLAYER_WORK *pl_w );
static void lever_atck1_start( PLAYER_WORK *pl_w );
static void lever_atck1_jump( PLAYER_WORK *pl_w );
static void lever_atck1_land( PLAYER_WORK *pl_w );
static void lever_atck2( PLAYER_WORK *pl_w );
static void knee_move( PLAYER_WORK *pl_w );

/****************************************************************/
void pl21_atck( PLAYER_WORK *pl_w )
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
static void stand_punch_move( PLAYER_WORK *pl_w )
{
	switch( pl_w->nml_no ){
	case 0:
	case 1:
	case 2:
		if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
		break ;
	}
}

/*==============================================================*/
static void crouch_punch_move( PLAYER_WORK *pl_w )
{
	switch( pl_w->nml_no ){
	case 0:
	case 1:
	case 2:
		if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
		break ;
	}
}

/*==============================================================*/
/*			The heavy kick held back hops, held forward			*/
/*			slides												*/
/*==============================================================*/
static void stand_kick_move( PLAYER_WORK *pl_w )
{
	switch( pl_w->nml_no ){
	case 2:
		switch( pl_w->routine_2 ){
		case 1:
			lever_atck1( pl_w ) ;
			break ;
		default:
			if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
			else if( pl_w->routine_2 == 2 ) lever_atck2( pl_w ) ;
			break ;
		}
		break ;
	case 0:
		if( pl_w->routine_2 ){
			knee_move( pl_w ) ;	/* mediums mod */
			break ;
		}
	case 1:
		if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
		break ;
	}
}

/*==============================================================*/
/* mediums mod: Knee Bazooka, Alpha 3's: three steps of 20 dots, then a hop of 4 a frame forward, 4.5 up and 0.5 down */
static void knee_move( PLAYER_WORK *pl_w )
{
	Float step ;

	if( pl_w->routine_2 == 3 ){
		if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
		return ;
	}
	pl_char_move( pl_w ) ;
	if( pl_w->routine_2 == 1 ){
		if( pl_w->cg_type == SFA_STEP || pl_w->cg_type == SFA_LEAP ){
			step = DOT_X( 20.0f ) ;
			pl_w->pos.x += pl_w->pl_dir ? step : -step ;
			if( pl_w->cg_type == SFA_LEAP ){
				pl_w->routine_2 ++ ;
				pl_w->spd.x = pl_w->pl_dir ? DOT_X( 4.0f ) : -DOT_X( 4.0f ) ;
				pl_w->acc.x = 0.0f ;
				pl_w->spd.y = DOT_Y( 4.5f ) ;
				pl_w->acc.y = -DOT_Y( 0.5f ) ;
			}
			pl_w->cg_type = 0 ;
		}
	} else if( pl_w->pos.y < pl_w->ground_y ){
		pl_w->routine_2 ++ ;
		pl_w->pos.y = pl_w->ground_y ;
		pl_w->spd.x = pl_w->spd.y = 0.0f ;
		pl_w->acc.x = pl_w->acc.y = 0.0f ;
		pl_land_ef_set( pl_w ) ;
		pl_char_set( pl_w, 20, CH21_EXT_KNEE_LAND ) ;
	}
}

/*==============================================================*/
static void lever_atck1( PLAYER_WORK *pl_w )
{
	static void ( *lever_atck1_jmp[])( PLAYER_WORK *pl_w ) = {
		lever_atck1_start, lever_atck1_jump, lever_atck1_land,
	} ;

	lever_atck1_jmp[pl_w->routine_3]( pl_w ) ;
}

/*==============================================================*/
static void lever_atck1_start( PLAYER_WORK *pl_w )
{
	pl_char_move( pl_w ) ;
	if( pl_w->cg_type ){
		pl_w->routine_3 ++ ;
		pl_w->cg_type = 0 ;
		pl_w->spd.x = pl_w->pl_dir ? 5.0f : -5.0f ;
		pl_w->acc.x = 0.0f ;
		pl_w->spd.y = DOT_Y( 4.0f ) ;
		pl_w->acc.y = -1.0044643f ;
	}
}

/*--------------------------------------------------------------*/
static void lever_atck1_jump( PLAYER_WORK *pl_w )
{
	if( !pl_w->cg_type ) pl_char_move( pl_w ) ;
	if( pl_w->pos.y <= pl_w->ground_y ){
		pl_w->routine_3 ++ ;
		pl_w->pos.y = pl_w->ground_y ;
		pl_w->sjump_flag = 0 ;
		pl_w->air_guard_cnt = 0 ;
		pl_w->spd.x = 0.0f ;
		pl_w->spd.y = 0.0f ;
		pl_w->acc.x = 0.0f ;
		pl_w->acc.y = 0.0f ;
	}
}

/*--------------------------------------------------------------*/
static void lever_atck1_land( PLAYER_WORK *pl_w )
{
	if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
}

/*==============================================================*/
/*			The slide stops when the animation says				*/
/*==============================================================*/
static void lever_atck2( PLAYER_WORK *pl_w )
{
	if( pl_w->cg_type ){
		pl_w->routine_2 = 0 ;
		pl_w->spd.x = 0.0f ;
	}
}

/*==============================================================*/
static void crouch_kick_move( PLAYER_WORK *pl_w )
{
	switch( pl_w->nml_no ){
	case 0:
	case 1:
	case 2:
		if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
		break ;
	}
}

/*==============================================================*/
static void sjump_move( PLAYER_WORK *pl_w )
{
	pl_jump_hit_ck( pl_w ) ;
	pl_sjump_ctrl( pl_w ) ;
	jump_move( pl_w ) ;
}

/*==============================================================*/
static void jump_move( PLAYER_WORK *pl_w )
{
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
	if( pl_char_move( pl_w ) < 0 ) pl_jump_ret( pl_w ) ;
}

/****************************************************************/
/*			The launcher										*/
/****************************************************************/
void pl21_upper( PLAYER_WORK *pl_w )
{
	if( !pl_w->routine_2 ){
		pl_brake_set( pl_w ) ;
		pl_w->routine_2 ++ ;
		pl_w->pl_stance = STANCE_CROUCH ;
		pl_char_set( pl_w, Char_Extra, 8 ) ;
		pl_w->atck_no = pl21_at_upper ;
		HIT_RESET( pl_w ) ;
		pl_se_req( pl_w, SE_SWING_H ) ;
		pl_gauge_add( pl_w, 5 ) ;
	}
	if( pl_w->atck_type == 3 ) pl_smoke_set( pl_w ) ;
	pl_w->pos.x += pl_w->spd.x ;
	pl_w->spd.x += pl_w->acc.x ;
	pl_w->pos.y += pl_w->spd.y ;
	pl_w->spd.y += pl_w->acc.y ;
	pl_brake_stop( pl_w ) ;
	if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
}

static void dash_init( PLAYER_WORK *pl_w );
static void dash_move( PLAYER_WORK *pl_w );
static void dash_end( PLAYER_WORK *pl_w );

/****************************************************************/
void pl21_dash( PLAYER_WORK *pl_w )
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
		pl_w->spd.x = 0.0f ;
		pl_w->spd.y = 0.0f ;
		pl_w->acc.x = 0.0f ;
		pl_w->acc.y = 0.0f ;
		pl_w->spd.x = pl_w->pl_dir ? DOT_X( 9.5f ) : -DOT_X( 9.5f ) ;
		pl_w->acc.x = pl_w->pl_dir ? -DOT_X( 0.25f ) : DOT_X( 0.25f ) ;
	}
}

/*--------------------------------------------------------------*/
static void dash_move( PLAYER_WORK *pl_w )
{
	pl_w->pos.x += pl_w->spd.x ;
	pl_w->spd.x += pl_w->acc.x ;
	pl_w->pos.y += pl_w->spd.y ;
	pl_w->spd.y += pl_w->acc.y ;
	if( pl_char_move( pl_w ) >= 0 ){
		pl_smoke_set( pl_w ) ;
	} else {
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
	if( pl_char_move( pl_w ) < 0 ){
		pl_w->spd.x = 0.0f ;
		pl_w->spd.y = 0.0f ;
		pl_w->acc.x = 0.0f ;
		pl_w->acc.y = 0.0f ;
		pl_stand_ret( pl_w ) ;
	}
}

static void noki_init( PLAYER_WORK *pl_w );
static void noki_jump( PLAYER_WORK *pl_w );
static void noki_land( PLAYER_WORK *pl_w );

/****************************************************************/
/*			The back dash, a hop								*/
/****************************************************************/
void pl21_noki( PLAYER_WORK *pl_w )
{
	static void ( *noki_jmp[])( PLAYER_WORK *pl_w ) = {
		noki_init, noki_jump, noki_land,
	} ;

	noki_jmp[pl_w->routine_2]( pl_w ) ;
}

/*==============================================================*/
static void noki_init( PLAYER_WORK *pl_w )
{
	pl_char_move( pl_w ) ;
	if( !pl_w->cg_type ){
		pl_w->routine_2 ++ ;
		pl_w->spd.x = pl_w->pl_dir ? -DOT_X( 9.5f ) : DOT_X( 9.5f ) ;
		pl_w->acc.x = pl_w->pl_dir ? DOT_X( 0.375f ) : -DOT_X( 0.375f ) ;
		pl_w->spd.y = 5.0f ;
		pl_w->acc.y = -DOT_X( 0.5f ) ;
	}
}

/*--------------------------------------------------------------*/
static void noki_jump( PLAYER_WORK *pl_w )
{
	pl_w->pos.x += pl_w->spd.x ;
	pl_w->spd.x += pl_w->acc.x ;
	pl_w->pos.y += pl_w->spd.y ;
	pl_w->spd.y += pl_w->acc.y ;
	pl_char_move( pl_w ) ;
	if( pl_w->pos.y <= pl_w->ground_y ){
		pl_w->routine_2 ++ ;
		pl_w->pos.y = pl_w->ground_y ;
		pl_w->pl_stance = STANCE_STAND ;
		pl_w->spd.y = 0.0f ;
		pl_w->acc.y = 0.0f ;
		pl_char_set( pl_w, Char_Dash, 3 ) ;
	}
}

/*--------------------------------------------------------------*/
static void noki_land( PLAYER_WORK *pl_w )
{
	if( pl_char_move( pl_w ) < 0 ){
		pl_w->spd.x = 0.0f ;
		pl_w->spd.y = 0.0f ;
		pl_w->acc.x = 0.0f ;
		pl_w->acc.y = 0.0f ;
		pl_stand_ret( pl_w ) ;
		return ;
	}
	if( pl_w->cg_type ){
		pl_smoke_set( pl_w ) ;
		pl_w->pos.x += pl_w->spd.x ;
		pl_w->spd.x += pl_w->acc.x ;
		pl_w->pos.y += pl_w->spd.y ;
		pl_w->spd.y += pl_w->acc.y ;
	}
}

static void appear_init( PLAYER_WORK *pl_w );
static void appear_move( PLAYER_WORK *pl_w );
static void win_time_ko( PLAYER_WORK *pl_w );
static void win_ko_init( PLAYER_WORK *pl_w );
static void win_ko_move( PLAYER_WORK *pl_w );
static void win_time( PLAYER_WORK *pl_w );
static void lose_time_ko( PLAYER_WORK *pl_w );
static void draw_time( PLAYER_WORK *pl_w );

/****************************************************************/
void pl21_appear( PLAYER_WORK *pl_w )
{
	static void ( *appear_jmp[])( PLAYER_WORK *pl_w ) = {
		appear_init,
		appear_move,
	} ;

	appear_jmp[ pl_w->routine_2 ]( pl_w ) ;
}

/*==============================================================*/
static void appear_init( PLAYER_WORK *pl_w )
{
	pl_w -> routine_2 ++ ;
	pl_w -> disp_flag = 1 ;
	pl_char_set( pl_w, Char_Appear, 0 ) ;
}

/*--------------------------------------------------------------*/
static void appear_move( PLAYER_WORK *pl_w )
{
	if( pl_char_move( pl_w ) < 0 ){
		pl_w -> routine_1 ++ ;
	}
}

/****************************************************************/
void pl21_win( PLAYER_WORK *pl_w )
{
	static void ( *win_jmp[])( PLAYER_WORK *pl_w ) = {
		win_time_ko,
		lose_time_ko,
		win_time,
		lose_time_ko,
		draw_time,
	} ;

	if( pl_win_end_ck( pl_w ) ){
		pl_stand_ret( pl_w ) ;
	}else{
		win_jmp[ pl_w->type ]( pl_w ) ;
	}
}

/*==============================================================*/
static void win_time_ko( PLAYER_WORK *pl_w )
{
	static void ( *win_ko_jmp[])( PLAYER_WORK *pl_w ) = {
		win_ko_init,
		win_ko_move,
	} ;

	win_ko_jmp[ pl_w->routine_2]( pl_w ) ;
}

/*==============================================================*/
/*			Won by KO: one of four poses						*/
/*==============================================================*/
static void win_ko_init( PLAYER_WORK *pl_w )
{
	pl_w -> routine_2 ++ ;
	pl_w -> timer0 = Rnd() & 0x3 ;

	switch( pl_w -> timer0 ){
	case 0 :
		pl_char_set( pl_w, Char_Win, CH21_WIN_KO0 ) ;
		break ;
	case 1 :
		pl_char_set( pl_w, Char_Win, CH21_WIN_KO1 ) ;
		break ;
	case 2 :
		pl_char_set( pl_w, Char_Win, CH21_WIN_KO2 ) ;
		break ;
	case 3 :
		pl_char_set( pl_w, Char_Win, CH21_WIN_KO3 ) ;
		break ;
	}
}

/*--------------------------------------------------------------*/
static void win_ko_move( PLAYER_WORK *pl_w )
{
	pl_char_move( pl_w ) ;
}

/*==============================================================*/
static void win_time( PLAYER_WORK *pl_w )
{
	if( !pl_w -> routine_2 ){
		pl_w -> routine_2 ++ ;
		pl_char_set( pl_w, Char_Win, CH21_WIN_TIME ) ;
	}else{
		pl_char_move( pl_w ) ;
	}
}

/*==============================================================*/
static void lose_time_ko( PLAYER_WORK *pl_w )
{
	if( !pl_w -> routine_2 ){
		pl_w -> routine_2 ++ ;
		pl_char_set( pl_w, Char_Win, CH21_LOSE ) ;
	}else{
		pl_char_move( pl_w ) ;
	}
}

/*==============================================================*/
static void draw_time( PLAYER_WORK *pl_w )
{
	if( !pl_w -> routine_2 ){
		pl_w -> routine_2 ++ ;
		pl_char_set( pl_w, Char_Win, CH21_TM_DRAW ) ;
	}else{
		pl_char_move( pl_w ) ;
	}
}

static void sp_sonic( PLAYER_WORK *pl_w );
static void sp_smr( PLAYER_WORK *pl_w );
static void sp_break( PLAYER_WORK *pl_w );
static void sp_justice( PLAYER_WORK *pl_w );
static void sp_blitz( PLAYER_WORK *pl_w );
static void sp_moonsault( PLAYER_WORK *pl_w );
static void sp_chouhatsu( PLAYER_WORK *pl_w );
static void sp_snapback( PLAYER_WORK *pl_w );

/****************************************************************/
/*==============================================================*/
/*			mediums mod: Final Mission, Shadow's in Marvel		*/
/*			Super Heroes vs. Street Fighter: a lunge with		*/
/*			Charlie's low fierce, which on a hit takes them		*/
/*			up and blows them up. Its lengths and its way are	*/
/*			that game's											*/
/*==============================================================*/
static void fm_keep( PLAYER_WORK *pl_w )
{
	pl_w->delay_timer = 2 ;
	pl_w->hyper_bg_tm = 5 ;
}

/* the held one's place, from what is in the fight's state */
static void fm_place( PLAYER_WORK *em, PLAYER_WORK *pl_w )
{
	PL21_LOCAL_W *lw = ( PL21_LOCAL_W * )pl_w->tlocal ;
	Float edge ;

	em->pos.x = pl_w->pos.x + ( pl_w->pl_dir ? lw->fm_dx : -lw->fm_dx ) ;
	em->pos.y = pl_w->ground_y + lw->fm_dy ;
	edge = scr_work.eye[0].x + ( em->pos.x > scr_work.eye[0].x ? 200.0f : -200.0f ) ;
	if( ( em->pos.x > scr_work.eye[0].x + 200.0f || em->pos.x < scr_work.eye[0].x - 200.0f ) ){	/* in the corner he stands back: they lie wide, and must stay in the picture */
		pl_w->pos.x += edge - em->pos.x ;
		em->pos.x = edge ;
	}
}

static void fm_hold( PLAYER_WORK *pl_w, Float dx, Float dy )
{
	PL21_LOCAL_W *lw = ( PL21_LOCAL_W * )pl_w->tlocal ;

	pl_w->catch_flag = 1 ;
	pl_w->catch_ng_timer = 2 ;
	pl_w->push_ng_timer = 2 ;
	lw->fm_dx = dx ;
	lw->fm_dy = dy ;
	fm_place( pl_w->catch_w, pl_w ) ;
}

static void fm_init( PLAYER_WORK *pl_w, PL21_LOCAL_W *lw )
{
	if( pl_w->team_type == 6 ){
		pl_w->stop_move_flag = 0xff ;
		pl_w->stop_move_timer = 16 ;
	}
	pl_w->routine_2 ++ ;
	pl_w->atck_no = pl21_at_mission ;
	HIT_RESET( pl_w ) ;
	pl_dir_set( pl_w ) ;
	pl_w->spd.x = pl_w->spd.y = pl_w->acc.x = pl_w->acc.y = 0.0f ;
	pl_w->pos.y = pl_w->ground_y ;
	pl_w->pl_stance = STANCE_STAND ;
	pl_sp_ef_set( pl_w ) ;
	pl_char_set( pl_w, 20, CH21_EXT_FM ) ;
}

static void fm_wait( PLAYER_WORK *pl_w, PL21_LOCAL_W *lw )
{
	VEC3 ofs ;

	fm_keep( pl_w ) ;
	pl_w->stop_move_timer = ( pl_w->team_type == 6 ) ? 2 : 0 ;
	pl_char_move( pl_w ) ;
	if( pl_w->cg_type == 1 ){
		pl_w->routine_2 ++ ;
		pl_w->cg_type = 0 ;
		lw->fm_t = 0 ;
		pl_w->stop_move_flag = 0 ;
		pl_w->stop_move_timer = 0 ;
		ofs.x = DOT_X( 19.0f ) ;
		ofs.y = DOT_Y( 76.0f ) ;
		ofs.z = 0.0f ;
		pl_hyper_start( pl_w, &ofs, 3 ) ;
	}
}

static void fm_lunge( PLAYER_WORK *pl_w, PL21_LOCAL_W *lw )
{
	PLAYER_WORK *em ;
	Float spd ;
	int end ;

	fm_keep( pl_w ) ;
	end = pl_char_move( pl_w ) < 0 ;
	if( ++ lw->fm_t == 5 ){	/* the punch: its shout and whoosh, after the flash's sound */
		pl_voice_req( pl_w, 3 ) ;
		pl_se_req( pl_w, SE_SWING_H ) ;
	}
	spd = DOT_X( ( Float )( Uint8 )pl_w->cg_prm ) ;
	pl_w->pos.x += pl_w->pl_dir ? spd : -spd ;
	pl_wall_ck( pl_w ) ;
	if( pl_w->hit_flag && pl_sp_catch_ck( pl_w ) ){
		em = pl_w->em_w ;
		pl_w->catch_no = 0xc0 | FM_CATCH ;	/* it can't be broken */
		pl_sp_catch_set( pl_w, em ) ;
		em->pl_dir = em->disp_dir = pl_w->pl_dir ^ 1 ;
		pl_w->routine_2 ++ ;
		lw->fm_t = 0 ;
		pl_w->spd.x = pl_w->pl_dir ? DOT_X( 2.0f ) : -DOT_X( 2.0f ) ;
		pl_w->spd.y = DOT_Y( 13.0f ) ;
		pl_w->acc.y = -DOT_Y( 0.5f ) ;
		fm_hold( pl_w, DOT_X( 30.0f ), DOT_Y( 16.0f ) ) ;
		pl_char_set( pl_w, 1, 6 ) ;	/* up they go */
		return ;
	}
	if( end ) pl_stand_ret( pl_w ) ;
}

static void fm_rise( PLAYER_WORK *pl_w, PL21_LOCAL_W *lw )
{
	Float dx ;

	fm_keep( pl_w ) ;
	pl_char_move( pl_w ) ;
	pl_w->pos.x += pl_w->spd.x ;
	pl_w->pos.y += pl_w->spd.y ;
	pl_w->spd.y += pl_w->acc.y ;
	pl_wall_ck( pl_w ) ;
	lw->fm_t ++ ;
	dx = DOT_X( 30.0f - ( Float )lw->fm_t ) ;
	fm_hold( pl_w, dx, pl_w->pos.y - pl_w->ground_y + DOT_Y( 16.0f ) ) ;
	if( lw->fm_t < 20 ) return ;
	pl_w->routine_2 ++ ;
	lw->fm_t = 0 ;
	pl_w->pos.y = pl_w->ground_y ;
	pl_w->spd.x = pl_w->spd.y = pl_w->acc.y = 0.0f ;
	mod_white_bg_tm = 2 ;
	mod_white_pl = 0 ;
	pl_char_set( pl_w, 19, 2 ) ;	/* the charge, which nothing here played */
}

/* the white screen's hit sparks, the game's own, with their sounds: where
   each one is from between the two, how high, and which. Each is a hit */
static void fm_sparks( PLAYER_WORK *pl_w, PLAYER_WORK *em, int t )
{
	static const struct { Sint16 x, y ; Uint8 no, se ; } tbl[] = {
		{ -20, 90, 0, 2 }, { 80, 40, 4, 1 }, { -90, 150, 4, 0 }, { 40, 130, 5, 2 },
		{ 110, 110, 7, 3 }, { -60, 50, 4, 1 }, { 10, 170, 5, 0 }, { -120, 90, 0, 2 },
		{ 60, 80, 9, 1 }, { -30, 120, 6, 3 }, { 130, 160, 4, 0 }, { -10, 40, 0, 2 },
		{ 70, 140, 0, 1 }, { -100, 120, 7, 3 }, { 20, 80, 6, 0 }, { 100, 60, 0, 2 },
	} ;
	VEC3 pos ;
	int i ;

	if( t & 3 ) return ;
	i = ( t >> 2 ) & 15 ;
	pos.x = pl_w->pos.x + ( pl_w->pl_dir ? DOT_X( 30.0f ) : -DOT_X( 30.0f ) ) + DOT_X( ( Float )tbl[i].x ) ;
	pos.y = pl_w->ground_y + DOT_Y( ( Float )tbl[i].y ) ;
	pos.z = pl_w->pos.z ;
	hitmark_set( &pos, pl_w->disp_dir ^ ( i & 1 ), tbl[i].no, ( i * 5 ) & 31 ) ;
	pl_se_req( em, tbl[i].se ) ;
	em->dm_hit_w = pl_w ;
	em->atck_no = pl21_at_mission_spark ;
	catch_damage( pl_w ) ;
	combo_add( em, pl_w, 1 ) ;	/* each counts */
}

/* the blast as they land, the game's own explosion (Captain America's Final
   Justice), which is the last hit. No fire on them: Shadow's is his psycho
   power, and Charlie isn't brainwashed */
static void fm_burst( PLAYER_WORK *pl_w, PLAYER_WORK *em )
{
	VEC3 pos = em->pos ;

	pos.y = pl_w->ground_y ;
	burst_pos_set( &pos, 1 ) ;
	burst_set( em, &pos, 4, 126 ) ;
	pl_se_req( em, 74 ) ;
}

/* up over the screen's top in Final Mission: the camera stays on him (scr.c) */
int pl21_fm_over( PLAYER_WORK *em )
{
	PLAYER_WORK *pl_w = em->catch_w ;

	if( em->routine_1 != PL_CAUGHT || !pl_w || pl_w->pl_type != PL_CHARLIE ) return 0 ;
	if( ( pl_w->catch_no & CATCH_NO_MASK ) != FM_CATCH || pl_w->routine_2 != 4 ) return 0 ;
	return (( PL21_LOCAL_W * )pl_w->tlocal )->fm_t < FM_LAND ;
}

static void fm_lie( PLAYER_WORK *pl_w )
{
	fm_hold( pl_w, DOT_X( 60.0f ), 0.0f ) ;
}

/* done: they get up from the floor as anyone knocked down does */
static void fm_end( PLAYER_WORK *pl_w, PL21_LOCAL_W *lw )
{
	PLAYER_WORK *em = pl_w->catch_w ;

	if( ( pl_w->catch_no & CATCH_NO_MASK ) == FM_CATCH && em->vital_new ){
		pl_w->catch_flag = 0 ;
		pl_w->catch_no = 0 ;
		pl_color_set( em, PC_DEFAULT ) ;
		em->pl_stance = STANCE_AIR ;
		pl_act_set( em, N_DOWN ) ;
	}
	pl_w->delay_flag = 0 ;
	pl_w->delay_timer = 0 ;
	pl_w->hyper_bg = 0 ;
	pl_w->hyper_bg_tm = 0 ;
	pl_stand_ret( pl_w ) ;
}

/* a white screen full of hit sparks, then on the hyper's backdrop he taunts
   while they fall head first, and it goes off as they land */
static void fm_blast( PLAYER_WORK *pl_w, PL21_LOCAL_W *lw )
{
	PLAYER_WORK *em = pl_w->catch_w ;
	Float t, y ;

	pl_w->delay_timer = 2 ;
	lw->fm_t ++ ;
	if( lw->fm_t == FM_FALL ){	/* his taunt, with its line, as they fall */
		lw->fm_said = 0 ;
		pl_char_set( pl_w, Char_Extra, 2 ) ;
	}
	if( lw->fm_t < FM_FALL ) pl_char_move( pl_w ) ;
	else if( !lw->fm_said && pl_char_move( pl_w ) < 0 ) lw->fm_said = 1 ;
	if( lw->fm_t <= FM_SPARKS ){	/* white while the sparks last */
		mod_white_bg_tm = 2 ;
		mod_white_pl = 0 ;
		fm_sparks( pl_w, em, lw->fm_t - 1 ) ;
	}
	if( lw->fm_t < FM_LAND ){
		pl_w->hyper_bg_tm = 5 ;	/* after the white, the hyper's backdrop as he charges and they fall */
	}
	else {
		pl_w->hyper_bg = 0 ;	/* the stage from the landing on */
		pl_w->hyper_bg_tm = 0 ;
	}
	if( lw->fm_t <= FM_LAND ){
		t = lw->fm_t < FM_FALL ? 0.0f : ( Float )( lw->fm_t - FM_FALL ) / ( Float )( FM_LAND - FM_FALL ) ;
		y = DOT_Y( 330.0f ) * ( 1.0f - t * t ) ;	/* from over the top of the screen */
		fm_hold( pl_w, DOT_X( 60.0f ), y ) ;
		em->disp_flag = lw->fm_t >= FM_FALL ;
		if( lw->fm_t >= FM_FALL && lw->fm_t < FM_LAND ){	/* they tumble over onto their head: the game's blown-away poses */
			pl_char_set( em, Char_Damage, lw->fm_t < FM_FALL + 24 ? 16 + ( lw->fm_t - FM_FALL ) / 8 : 19 ) ;
			em->rot[2] = 0 ;
		}
		if( lw->fm_t < FM_LAND ) return ;
		fm_burst( pl_w, em ) ;
		em->dm_hit_w = pl_w ;
		em->pl_dir = pl_w->pl_dir ^ 1 ;
		em->atck_no = pl21_at_mission_end ;
		catch_damage( pl_w ) ;
		combo_add( em, pl_w, 1 ) ;
		em->rot[2] = 0 ;
		pl_char_set( em, Char_Damage, 31 ) ;	/* flat on the floor, and still: the game's lying pose, not stepped */
		em->hit_stop = 0 ;
		if( !em->vital_new ) dm_ko_set( em ) ;	/* knocked out: theirs to fall now */
		return ;
	}
	if( em->vital_new ) fm_lie( pl_w ) ;
	if( lw->fm_t >= FM_DONE ) fm_end( pl_w, lw ) ;
}

static void sp_mission( PLAYER_WORK *pl_w )
{
	static void ( *mission_jmp[])( PLAYER_WORK *pl_w, PL21_LOCAL_W *lw ) = {
		fm_init, fm_wait, fm_lunge, fm_rise, fm_blast,
	} ;

	mission_jmp[pl_w->routine_2]( pl_w, ( PL21_LOCAL_W * )pl_w->tlocal ) ;
}

void	pl21_sp_atck( PLAYER_WORK *pl_w )
{
	static void (*pl_sp_tbl[])( PLAYER_WORK *pl_w ) ={
		sp_sonic,				/* 00 Sonic Boom */
		sp_smr,					/* 01 Somersault Shell */
		sp_break,					/* 02 Sonic Break (hyper) */
		sp_justice,					/* 03 Somersault Justice (hyper) */
		sp_blitz,					/* 04 Crossfire Blitz (hyper) */
		sp_sonic,				/* 05 */
		sp_moonsault,					/* 06 Moonsault Slash */
		sp_chouhatsu,					/* 07 Taunt */
		sp_sonic,				/* 08 */
		sp_sonic,				/* 09 */
		sp_sonic,				/* 0a */
		sp_snapback,					/* 0b Snapback */
		sp_mission,					/* 0c mediums mod: Final Mission (hyper) */
	} ;

	pl_sp_tbl[ pl_w->pl_sp_type ]( pl_w ) ;
}

static void sp_mission( PLAYER_WORK *pl_w );	/* mediums mod */
static void sonic_init( PLAYER_WORK *pl_w );
static void sonic_move( PLAYER_WORK *pl_w );
static void sonic_end( PLAYER_WORK *pl_w );

/*==============================================================*/
/*			Sonic Boom											*/
/*==============================================================*/
static void sp_sonic( PLAYER_WORK *pl_w )
{
	static void ( *sonic_jmp[])( PLAYER_WORK *pl_w ) = {
		sonic_init, sonic_move, sonic_end,
	} ;

	sonic_jmp[pl_w->routine_2]( pl_w ) ;
}

/*==============================================================*/
static void sonic_init( PLAYER_WORK *pl_w )
{
	pl_w->routine_2 ++ ;
	pl_w->atck_no = pl21_at_sonic ;
	HIT_RESET( pl_w ) ;
	pl_gauge_add( pl_w, 5 ) ;
	pl_dir_set( pl_w ) ;
	pl_w->spd.x = 0.0f ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.x = 0.0f ;
	pl_w->acc.y = 0.0f ;
	pl_w->pos.y = pl_w->ground_y ;
	pl_w->pl_stance = STANCE_STAND ;
	pl_voice_req( pl_w, 21 ) ;
	shl21_00_set( pl_w, 1, 0 ) ;
	pl_sp_ef_set( pl_w ) ;
	pl_char_set( pl_w, Char_Special, 0 ) ;
}

/*==============================================================*/
/*			The boom leaves when the animation says				*/
/*==============================================================*/
static void sonic_move( PLAYER_WORK *pl_w )
{
	if( pl_char_move( pl_w ) >= 0 ){
		if( HI_BYTE( pl_w->cg_rival ) & 1 ){
			HI_BYTE( pl_w->cg_rival ) &= ~1 ;
			pl_voice_req( pl_w, 30 ) ;
			shl21_00_set( pl_w, 0, 0 ) ;
		}
	} else {
		pl_w->routine_2 ++ ;
		pl_char_set( pl_w, Char_Special, 1 ) ;
	}
}

/*--------------------------------------------------------------*/
static void sonic_end( PLAYER_WORK *pl_w )
{
	if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
}

static void smr_init( PLAYER_WORK *pl_w );
static void smr_start( PLAYER_WORK *pl_w );
static void smr_jump( PLAYER_WORK *pl_w );
static void smr_fall( PLAYER_WORK *pl_w );
static void smr_land( PLAYER_WORK *pl_w );

/*==============================================================*/
/*			Somersault Shell									*/
/*==============================================================*/
static void sp_smr( PLAYER_WORK *pl_w )
{
	static void ( *smr_jmp[])( PLAYER_WORK *pl_w ) = {
		smr_init, smr_start, smr_jump, smr_fall, smr_land,
	} ;

	smr_jmp[pl_w->routine_2]( pl_w ) ;
}

/* its speeds for each strength */
static SMR_SPD smr_spd[2] = {
	{ DOT_X( 2.5f ), DOT_Y( 9.0f ), -DOT_Y( 0.5f ) },
	{ 5.0f, DOT_Y( 13.0f ), -DOT_Y( 0.5f ) },
} ;

/*==============================================================*/
static void smr_init( PLAYER_WORK *pl_w )
{
	pl_w->routine_2 ++ ;
	if( pl_w->team_type == 3 ){
		pl_w->atck_no = pl21_at_smr_counter ;
		HIT_RESET( pl_w ) ;
	} else {
		pl_w->atck_no = pl_w->atck_level ? 0x35 : 0x33 ;
		if( ch_med( pl_w ) ) pl_w->atck_no = pl21_at_smr_med ;	/* mediums mod */
		HIT_RESET( pl_w ) ;
		pl_gauge_add( pl_w, 10 ) ;
	}
	pl_dir_set( pl_w ) ;
	pl_w->pos.y = pl_w->ground_y ;
	pl_w->pl_stance = STANCE_STAND ;
	pl_w->spd.x = pl_w->pl_dir ? smr_spd[pl_w->atck_level].spd_x : -smr_spd[pl_w->atck_level].spd_x ;
	pl_w->spd.y = smr_spd[pl_w->atck_level].spd_y ;
	pl_w->acc.y = smr_spd[pl_w->atck_level].acc_y ;
	pl_w->acc.x = 0.0f ;
	if( ch_med( pl_w ) ){	/* mediums mod: halfway between the light's and the heavy's */
		pl_w->spd.x = pl_w->pl_dir ? ( smr_spd[0].spd_x + smr_spd[1].spd_x ) * 0.5f : -( smr_spd[0].spd_x + smr_spd[1].spd_x ) * 0.5f ;
		pl_w->spd.y = ( smr_spd[0].spd_y + smr_spd[1].spd_y ) * 0.5f ;
	}
	shl21_00_set( pl_w, 2, 0 ) ;
	pl_sp_ef_set( pl_w ) ;
	pl_w->char_no.b.no = ch_med( pl_w ) ? 3 : pl_w->atck_level ? 4 : 2 ;
	pl_char_set( pl_w, Char_Special, pl_w->char_no.b.no ) ;
}

/*--------------------------------------------------------------*/
static void smr_start( PLAYER_WORK *pl_w )
{
	pl_char_move( pl_w ) ;
	if( HI_BYTE( pl_w->cg_rival ) & 1 ){
		pl_w->routine_2 ++ ;
		pl_air_set( pl_w ) ;
		shl21_00_set( pl_w, 7, 0 ) ;
	}
}

/*--------------------------------------------------------------*/
static void smr_jump( PLAYER_WORK *pl_w )
{
	pl_w->pos.x += pl_w->spd.x ;
	pl_w->spd.x += pl_w->acc.x ;
	pl_w->pos.y += pl_w->spd.y ;
	pl_w->spd.y += pl_w->acc.y ;
	if( HI_BYTE( pl_w->cg_rival ) >= 0 ){
		pl_char_move( pl_w ) ;
		if( pl_w->cg_type ){
			pl_w->cg_type = 0 ;
			if( pl_w->team_type == 3 ){
				pl_w->atck_no = pl21_at_smr_counter_2 ;
				HIT_RESET( pl_w ) ;
			} else {
				pl_w->atck_no = pl21_at_smr_2 ;
				HIT_RESET( pl_w ) ;
			}
		}
	}
	if( pl_w->spd.y < 0.0f ){
		pl_w->routine_2 ++ ;
		pl_char_set( pl_w, Char_Special, 5 ) ;
	}
}

/*--------------------------------------------------------------*/
static void smr_fall( PLAYER_WORK *pl_w )
{
	pl_w->pos.x += pl_w->spd.x ;
	pl_w->spd.x += pl_w->acc.x ;
	pl_w->pos.y += pl_w->spd.y ;
	pl_w->spd.y += pl_w->acc.y ;
	if( HI_BYTE( pl_w->cg_rival ) >= 0 ) pl_char_move( pl_w ) ;
	if( pl_w->pos.y <= pl_w->ground_y ){
		pl_w->routine_2 ++ ;
		pl_w->pos.y = pl_w->ground_y ;
		pl_w->pl_stance = STANCE_STAND ;
		pl_land_ef_set( pl_w ) ;
		pl_char_set( pl_w, Char_Special, 6 ) ;
	}
}

/*--------------------------------------------------------------*/
static void smr_land( PLAYER_WORK *pl_w )
{
	if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
}

static void break_init( PLAYER_WORK *pl_w, PL21_LOCAL_W *lw );
static void break_wait( PLAYER_WORK *pl_w, PL21_LOCAL_W *lw );
static void break_move( PLAYER_WORK *pl_w, PL21_LOCAL_W *lw );
static void break_end( PLAYER_WORK *pl_w, PL21_LOCAL_W *lw );
static void break_shot( PLAYER_WORK *pl_w, Uint8 no );

/*==============================================================*/
/*			A hyper combo: a run of Sonic Booms, more for		*/
/*			each button pressed									*/
/*==============================================================*/
static void sp_break( PLAYER_WORK *pl_w )
{
	static void ( *break_jmp[])( PLAYER_WORK *pl_w, PL21_LOCAL_W *lw ) = {
		break_init, break_wait, break_move, break_end,
	} ;

	break_jmp[pl_w->routine_2]( pl_w, ( PL21_LOCAL_W * )pl_w->tlocal ) ;
}

/*==============================================================*/
static void break_init( PLAYER_WORK *pl_w, PL21_LOCAL_W *lw )
{
	if( pl_w->team_type == 6 ){
		pl_w->stop_move_flag = 0xff ;
		pl_w->stop_move_timer = 16 ;
	}
	pl_w->routine_2 ++ ;
	pl_w->atck_no = pl21_at_break ;
	HIT_RESET( pl_w ) ;
	pl_dir_set( pl_w ) ;
	pl_w->spd.x = 0.0f ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.x = 0.0f ;
	pl_w->acc.y = 0.0f ;
	pl_w->pos.y = pl_w->ground_y ;
	pl_w->pl_stance = STANCE_STAND ;
	pl_w->timer0 = 0 ;
	pl_w->timer1 = 2 ;
	lw->renda_cnt = 14 ;
	pl_sp_ef_set( pl_w ) ;
	pl_char_set( pl_w, Char_Special, 25 ) ;
}

/*--------------------------------------------------------------*/
static void break_wait( PLAYER_WORK *pl_w, PL21_LOCAL_W *lw )
{
	VEC3 ofs ;

	pl_w->delay_timer = 2 ;
	pl_w->hyper_bg_tm = 5 ;
	pl_w->stop_move_timer = ( pl_w->team_type == 6 ) ? 2 : 0 ;
	pl_char_move( pl_w ) ;
	if( pl_w->cg_type ){
		pl_w->routine_2 ++ ;
		pl_w->cg_type = 0 ;
		pl_w->stop_move_flag = 0 ;
		pl_w->stop_move_timer = 0 ;
		ofs.x = DOT_X( 53.0f ) ;
		ofs.y = DOT_Y( 76.0f ) ;
		ofs.z = 0.0f ;
		pl_hyper_start( pl_w, &ofs, 1 ) ;
	}
}

/*--------------------------------------------------------------*/
static void break_move( PLAYER_WORK *pl_w, PL21_LOCAL_W *lw )
{
	pl_w->delay_timer = 2 ;
	pl_w->hyper_bg_tm = 5 ;
	/* each eighth press adds a boom */
	if( lw->renda_cnt ){
		if( sw_renda_ck( pl_w ) || pl_w->team_type == 5 || pl_w->team_type == 4 ){
			lw->renda_cnt -- ;
			if( !( lw->renda_cnt & 7 ) ) pl_w->timer1 ++ ;
		}
	}
	if( pl_char_move( pl_w ) < 0 ){
		pl_w->routine_2 ++ ;
		pl_w->delay_flag = 0 ;
		pl_w->delay_timer = 0 ;
		pl_w->hyper_bg = 0 ;
		pl_w->hyper_bg_tm = 0 ;
		break_shot( pl_w, 1 ) ;
		return ;
	}
	if( HI_BYTE( pl_w->cg_rival ) & 1 ){
		HI_BYTE( pl_w->cg_rival ) &= ~1 ;
		pl_voice_req( pl_w, 30 ) ;
		shl21_00_set( pl_w, 11, 0 ) ;
		shl21_00_set( pl_w, 11, 1 ) ;
		shl21_00_set( pl_w, 11, 2 ) ;
	}
	if( ( Uint8 )HI_BYTE( pl_w->cg_rival ) == 0xfe ){
		if( pl_w->timer1 ){
			HI_BYTE( pl_w->cg_rival ) = 0xfc ;
			pl_w->cg_ctr = 32 ;
		} else {
			HI_BYTE( pl_w->cg_rival ) = 0xfa ;
		}
	}
	if( ( Uint8 )HI_BYTE( pl_w->cg_rival ) == 0xfc ){
		pl_w->timer1 -- ;
		pl_w->timer0 = ( pl_w->timer0 + 1 ) & 3 ;
		break_shot( pl_w, 0 ) ;
	}
}

/*--------------------------------------------------------------*/
static void break_end( PLAYER_WORK *pl_w, PL21_LOCAL_W *lw )
{
	if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
}

/*==============================================================*/
/*			A boom, and the punch that throws it				*/
/*==============================================================*/
static void break_shot( PLAYER_WORK *pl_w, Uint8 no )
{
	static int break_char[8] = {
		7, 8, 9, 10, 11, 12, 13, 14,
	} ;

	shl21_00_set( pl_w, pl_w->timer0 + 3, 0 ) ;
	pl_w->char_no.b.no = break_char[pl_w->timer0 * 2 + no] ;
	pl_char_set( pl_w, Char_Special, pl_w->char_no.b.no ) ;
}

static void justice_init( PLAYER_WORK *pl_w );
static void justice_wait( PLAYER_WORK *pl_w );
static void justice_move( PLAYER_WORK *pl_w );
static void justice_up( PLAYER_WORK *pl_w );
static void justice_air( PLAYER_WORK *pl_w );
static void justice_fall( PLAYER_WORK *pl_w );
static void justice_land( PLAYER_WORK *pl_w );
static void justice_hit( PLAYER_WORK *pl_w );

/*==============================================================*/
/*			A hyper combo: a rush with several hits, then a		*/
/*			Somersault Shell									*/
/*==============================================================*/
static void sp_justice( PLAYER_WORK *pl_w )
{
	static void ( *justice_jmp[])( PLAYER_WORK *pl_w ) = {
		justice_init, justice_wait, justice_move, justice_move, justice_up, justice_air, justice_fall, justice_land,
	} ;

	justice_jmp[pl_w->routine_2]( pl_w ) ;
}

/*==============================================================*/
static void justice_init( PLAYER_WORK *pl_w )
{
	if( pl_w->team_type == 6 ){
		pl_w->stop_move_flag = 0xff ;
		pl_w->stop_move_timer = 16 ;
	}
	pl_w->routine_2 ++ ;
	pl_w->atck_no = pl21_at_justice_1 ;
	HIT_RESET( pl_w ) ;
	pl_dir_set( pl_w ) ;
	pl_w->pos.y = pl_w->ground_y ;
	pl_w->pl_stance = STANCE_STAND ;
	pl_w->spd.x = 0.0f ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.x = 0.0f ;
	pl_w->acc.y = 0.0f ;
	pl_w->timer0 = 0 ;
	pl_w->spd.x = pl_w->pl_dir ? DOT_X( 5.0f ) : -DOT_X( 5.0f ) ;
	pl_sp_ef_set( pl_w ) ;
	shl21_00_set( pl_w, 2, 0 ) ;
	pl_char_set( pl_w, Char_Special, 18 ) ;
}

/*--------------------------------------------------------------*/
static void justice_wait( PLAYER_WORK *pl_w )
{
	VEC3 ofs ;

	pl_w->delay_timer = 2 ;
	pl_w->hyper_bg_tm = 5 ;
	pl_w->stop_move_timer = ( pl_w->team_type == 6 ) ? 2 : 0 ;
	pl_char_move( pl_w ) ;
	if( pl_w->cg_type ){
		pl_w->routine_2 ++ ;
		pl_w->cg_type = 0 ;
		pl_w->stop_move_flag = 0 ;
		pl_w->stop_move_timer = 0 ;
		ofs.x = -DOT_X( 4.0f ) ;
		ofs.y = DOT_Y( 59.0f ) ;
		ofs.z = 0.0f ;
		pl_hyper_start( pl_w, &ofs, 1 ) ;
	}
}

/*--------------------------------------------------------------*/
static void justice_move( PLAYER_WORK *pl_w )
{
	pl_w->delay_timer = 2 ;
	pl_w->hyper_bg_tm = 5 ;
	if( pl_char_move( pl_w ) >= 0 ){
		justice_hit( pl_w ) ;
		if( HI_BYTE( pl_w->cg_rival ) & 1 ) pl_w->pos.x += pl_w->spd.x ;
		pl_w->spd.x += pl_w->acc.x ;
		pl_w->pos.y += pl_w->spd.y ;
		pl_w->spd.y += pl_w->acc.y ;
		if( pl_w->cg_flag1 ){
			pl_w->cg_flag1 = 0 ;
			shl21_00_set( pl_w, 8, 0 ) ;
		}
		return ;
	}
	if( pl_w->routine_2 == 2 ){
		pl_w->routine_2 ++ ;
		pl_w->atck_no = pl21_at_justice_1 ;
		HIT_RESET( pl_w ) ;
		pl_w->timer0 = 0 ;
		pl_w->spd.x = pl_w->pl_dir ? DOT_X( 5.0f ) : -DOT_X( 5.0f ) ;
		shl21_00_set( pl_w, 2, 0 ) ;
		pl_char_set( pl_w, Char_Special, 19 ) ;
	} else {
		pl_w->routine_2 ++ ;
		pl_w->atck_no = pl21_at_justice_2 ;
		HIT_RESET( pl_w ) ;
		pl_w->timer0 = 0 ;
		pl_w->spd.x = pl_w->pl_dir ? DOT_X( 16.0f ) : -DOT_X( 16.0f ) ;
		pl_w->acc.x = pl_w->pl_dir ? -1.25f : 1.25f ;
		pl_w->spd.y = DOT_Y( 16.0f ) ;
		pl_w->acc.y = -DOT_Y( 0.5f ) ;
		shl21_00_set( pl_w, 8, 0 ) ;
		pl_char_set( pl_w, Char_Special, 20 ) ;
	}
}

/*--------------------------------------------------------------*/
static void justice_up( PLAYER_WORK *pl_w )
{
	pl_w->delay_timer = 2 ;
	pl_w->hyper_bg_tm = 5 ;
	pl_char_move( pl_w ) ;
	justice_hit( pl_w ) ;
	if( HI_BYTE( pl_w->cg_rival ) & 1 ){
		pl_w->routine_2 ++ ;
		pl_w->pl_stance = STANCE_AIR ;
		shl21_00_set( pl_w, 8, 0 ) ;
	}
}

/*--------------------------------------------------------------*/
static void justice_air( PLAYER_WORK *pl_w )
{
	pl_w->delay_timer = 2 ;
	pl_w->hyper_bg_tm = 5 ;
	pl_w->pos.x += pl_w->spd.x ;
	pl_w->spd.x += pl_w->acc.x ;
	pl_w->pos.y += pl_w->spd.y ;
	pl_w->spd.y += pl_w->acc.y ;
	/* stop once the rush has run out */
	if( ( pl_w->pl_dir && pl_w->spd.x < 0.0f ) || ( !pl_w->pl_dir && pl_w->spd.x > 0.0f ) ){
		RATE_CLR_X( pl_w ) ;
	}
	if( HI_BYTE( pl_w->cg_rival ) >= 0 ){
		pl_char_move( pl_w ) ;
		justice_hit( pl_w ) ;
	}
	if( pl_w->spd.y < 0.0f ){
		pl_w->routine_2 ++ ;
		pl_w->delay_flag = 0 ;
		pl_w->delay_timer = 0 ;
		pl_w->hyper_bg = 0 ;
		pl_w->hyper_bg_tm = 0 ;
		RATE_CLR_X( pl_w ) ;
		pl_char_set( pl_w, Char_Special, 5 ) ;
	}
}

/*--------------------------------------------------------------*/
static void justice_fall( PLAYER_WORK *pl_w )
{
	pl_w->pos.x += pl_w->spd.x ;
	pl_w->spd.x += pl_w->acc.x ;
	pl_w->pos.y += pl_w->spd.y ;
	pl_w->spd.y += pl_w->acc.y ;
	if( HI_BYTE( pl_w->cg_rival ) >= 0 ) pl_char_move( pl_w ) ;
	if( pl_w->pos.y <= pl_w->ground_y ){
		pl_w->routine_2 ++ ;
		pl_w->pos.y = pl_w->ground_y ;
		pl_w->pl_stance = STANCE_STAND ;
		pl_w->spd.x = 0.0f ;
		pl_w->spd.y = 0.0f ;
		pl_w->acc.x = 0.0f ;
		pl_w->acc.y = 0.0f ;
		pl_land_ef_set( pl_w ) ;
		pl_char_set( pl_w, Char_Special, 6 ) ;
	}
}

/*--------------------------------------------------------------*/
static void justice_land( PLAYER_WORK *pl_w )
{
	if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
}

/*==============================================================*/
/*			Each hit of the rush, up to three					*/
/*==============================================================*/
static void justice_hit( PLAYER_WORK *pl_w )
{
	static Uint8 justice_atck[] = { 0x37, 0x37, 0x37, 0x37, 0x38, 0x38, 0x38 } ;

	if( !pl_w->cg_type ) return ;
	if( pl_w->hit_flag ) pl_w->timer0 ++ ;
	if( pl_w->timer0 >= 3 ) return ;
	pl_w->atck_no = justice_atck[pl_w->cg_type >> 1] ;
	HIT_RESET( pl_w ) ;
}

static void blitz_init( PLAYER_WORK *pl_w, PL21_LOCAL_W *lw );
static void blitz_wait( PLAYER_WORK *pl_w, PL21_LOCAL_W *lw );
static void blitz_dash( PLAYER_WORK *pl_w, PL21_LOCAL_W *lw );
static void blitz_catch( PLAYER_WORK *pl_w, PL21_LOCAL_W *lw );
static void blitz_end( PLAYER_WORK *pl_w, PL21_LOCAL_W *lw );

/*==============================================================*/
/*			A hyper combo: a dash that grabs the opponent		*/
/*==============================================================*/
static void sp_blitz( PLAYER_WORK *pl_w )
{
	static void ( *blitz_jmp[])( PLAYER_WORK *pl_w, PL21_LOCAL_W *lw ) = {
		blitz_init, blitz_wait, blitz_dash, blitz_catch, blitz_end,
	} ;

	blitz_jmp[pl_w->routine_2]( pl_w, ( PL21_LOCAL_W * )pl_w->tlocal ) ;
}

/*==============================================================*/
static void blitz_init( PLAYER_WORK *pl_w, PL21_LOCAL_W *lw )
{
	PLAYER_WORK *em ;

	if( pl_w->team_type == 6 ){
		pl_w->stop_move_flag = 0xff ;
		pl_w->stop_move_timer = 16 ;
	}
	pl_w->routine_2 ++ ;
	pl_w->atck_no = pl21_at_blitz ;
	HIT_RESET( pl_w ) ;
	pl_dir_set( pl_w ) ;
	pl_w->spd.x = 0.0f ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.x = 0.0f ;
	pl_w->acc.y = 0.0f ;
	pl_w->pos.y = pl_w->ground_y ;
	pl_w->pl_stance = STANCE_STAND ;
	em = pl_w->target_w ;
	lw->target_type = em->pl_type ;
	pl_w->timer0 = 16 ;
	pl_w->spd.x = pl_w->pl_dir ? 20.0f : -20.0f ;
	pl_sp_ef_set( pl_w ) ;
	shl21_00_set( pl_w, 6, 0 ) ;
	pl_char_set( pl_w, Char_Super, 0 ) ;
}

/*--------------------------------------------------------------*/
static void blitz_wait( PLAYER_WORK *pl_w, PL21_LOCAL_W *lw )
{
	VEC3 ofs ;

	pl_w->delay_timer = 2 ;
	pl_w->hyper_bg_tm = 5 ;
	pl_w->stop_move_timer = ( pl_w->team_type == 6 ) ? 2 : 0 ;
	pl_char_move( pl_w ) ;
	if( pl_w->cg_type ){
		pl_w->routine_2 ++ ;
		pl_w->cg_type = 0 ;
		pl_w->stop_move_flag = 0 ;
		pl_w->stop_move_timer = 0 ;
		ofs.x = DOT_X( 19.0f ) ;
		ofs.y = DOT_Y( 76.0f ) ;
		ofs.z = 0.0f ;
		pl_hyper_start( pl_w, &ofs, 1 ) ;
	}
}

/*--------------------------------------------------------------*/
static void blitz_dash( PLAYER_WORK *pl_w, PL21_LOCAL_W *lw )
{
	PLAYER_WORK *em ;

	pl_w->delay_timer = 2 ;
	pl_w->hyper_bg_tm = 5 ;
	pl_w->pos.x += pl_w->spd.x ;
	pl_w->spd.x += pl_w->acc.x ;
	pl_w->pos.y += pl_w->spd.y ;
	pl_w->spd.y += pl_w->acc.y ;
	pl_char_move( pl_w ) ;
	if( pl_w->hit_flag ){
		/* caught: pull the opponent in front */
		if( pl_sp_catch_ck( pl_w ) ){
			pl_w->routine_2 ++ ;
			em = pl_w->em_w ;
			em->pos.x = pl_w->pos.x + ( pl_w->pl_dir ? 100.0f : -100.0f ) ;
			em->pos.y = pl_w->pos.y ;
			em->pl_stance = STANCE_STAND ;
			pl_w->spd.x /= 8.0f ;
			pl_char_set( pl_w, Char_Super, 3 ) ;
			return ;
		}
		pl_w->timer0 = 1 ;
	}
	if( -- pl_w->timer0 ) return ;
	pl_w->routine_2 = 4 ;
	pl_w->spd.x /= 8.0f ;
	pl_char_set( pl_w, Char_Super, 1 ) ;
}

/*--------------------------------------------------------------*/
static void blitz_catch( PLAYER_WORK *pl_w, PL21_LOCAL_W *lw )
{
	PLAYER_WORK *em ;

	pl_w->delay_timer = 2 ;
	pl_w->hyper_bg_tm = 5 ;
	em = pl_w->target_w ;
	if( em->pl_type != lw->target_type ){
		pl_w->spd.x = 0.0f ;
		pl_w->spd.y = 0.0f ;
		pl_w->acc.x = 0.0f ;
		pl_w->acc.y = 0.0f ;
		pl_stand_ret( pl_w ) ;
		return ;
	}
	if( pl_w->routine_3 == 0 ){
		pl_w->pos.x += pl_w->spd.x ;
		pl_w->spd.x += pl_w->acc.x ;
		pl_w->pos.y += pl_w->spd.y ;
		pl_w->spd.y += pl_w->acc.y ;
		pl_char_move( pl_w ) ;
		if( pl_w->cg_type ){
			pl_w->routine_3 ++ ;
			pl_w->cg_type = 0 ;
			pl_w->spd.x /= 4.0f ;
			pl_w->spd.y = DOT_Y( 8.0f ) ;
			pl_w->acc.y = -2.142857f ;
		}
		if( pl_w->cg_flag1 ){
			pl_w->atck_no = pl_w->cg_flag1 ;
			HIT_RESET( pl_w ) ;
			pl_w->cg_flag1 = 0 ;
		}
	} else {
		pl_w->pos.x += pl_w->spd.x ;
		pl_w->spd.x += pl_w->acc.x ;
		pl_w->pos.y += pl_w->spd.y ;
		pl_w->spd.y += pl_w->acc.y ;
		if( !pl_w->cg_type ) pl_char_move( pl_w ) ;
		if( pl_w->cg_flag1 ){
			pl_w->atck_no = pl_w->cg_flag1 ;
			HIT_RESET( pl_w ) ;
			pl_w->cg_flag1 = 0 ;
		}
		if( pl_w->pos.y <= pl_w->ground_y ){
			pl_w->routine_2 ++ ;
			pl_w->pos.y = pl_w->ground_y ;
			pl_w->pl_stance = STANCE_STAND ;
			pl_w->delay_flag = 0 ;
			pl_w->delay_timer = 0 ;
			pl_w->hyper_bg = 0 ;
			pl_w->hyper_bg_tm = 0 ;
			pl_w->spd.x = 0.0f ;
			pl_w->spd.y = 0.0f ;
			pl_w->acc.x = 0.0f ;
			pl_w->acc.y = 0.0f ;
			pl_land_ef_set( pl_w ) ;
			pl_char_set( pl_w, Char_Jump, 3 ) ;
		}
	}
}

/*--------------------------------------------------------------*/
static void blitz_end( PLAYER_WORK *pl_w, PL21_LOCAL_W *lw )
{
	pl_w->pos.x += pl_w->spd.x ;
	pl_w->spd.x += pl_w->acc.x ;
	pl_w->pos.y += pl_w->spd.y ;
	pl_w->spd.y += pl_w->acc.y ;
	if( pl_char_move( pl_w ) < 0 ){
		pl_w->spd.x = 0.0f ;
		pl_w->spd.y = 0.0f ;
		pl_w->acc.x = 0.0f ;
		pl_w->acc.y = 0.0f ;
		pl_stand_ret( pl_w ) ;
	}
}

static void moonsault_init( PLAYER_WORK *pl_w );
static void moonsault_move( PLAYER_WORK *pl_w );
static void moonsault_leap( PLAYER_WORK *pl_w );	/* mediums mod */

/*==============================================================*/
/*			A jumping attack, farther for the strong button		*/
/*==============================================================*/
static void sp_moonsault( PLAYER_WORK *pl_w )
{
	static void ( *moonsault_jmp[])( PLAYER_WORK *pl_w ) = {
		moonsault_init, moonsault_move, moonsault_leap,	/* mediums mod */
	} ;

	moonsault_jmp[pl_w->routine_2]( pl_w ) ;
}

static JUMP_SPD moonsault_spd[2] = {
	{ DOT_X( 4.0f ), -0.0f, 0.0f, -2.142857f },
	{ DOT_X( 8.0f ), -0.0f, 0.0f, -2.142857f },
} ;

/*==============================================================*/
static void moonsault_init( PLAYER_WORK *pl_w )
{
	/* mediums mod: as his assist or counter he starts on the ground, and the
	   move is for the air: he jumps first */
	if( mod_ultimate( PL_CHARLIE ) && pl_w->pos.y <= pl_w->ground_y ){
		pl_w->routine_2 = 2 ;
		pl_dir_set( pl_w ) ;
		pl_w->pl_stance = STANCE_AIR ;
		pl_w->spd.x = pl_w->pl_dir ? DOT_X( 1.0f ) : -DOT_X( 1.0f ) ;
		pl_w->acc.x = 0.0f ;
		pl_w->spd.y = DOT_Y( 9.0f ) ;
		pl_w->acc.y = -DOT_Y( 0.5f ) ;
		pl_char_set( pl_w, Char_Jump, 1 ) ;
		return ;
	}
	pl_w->routine_2 = 1 ;
	pl_w->atck_no = pl_w->atck_level ? 72 : 70 ;
	if( ch_med( pl_w ) ) pl_w->atck_no = pl21_at_moonsault_med ;	/* mediums mod */
	HIT_RESET( pl_w ) ;
	pl_gauge_add( pl_w, 5 ) ;
	pl_dir_set( pl_w ) ;
	pl_w->pl_stance = STANCE_AIR ;
	pl_w->spd.x = pl_w->pl_dir ? moonsault_spd[pl_w->atck_level].spd_x : -moonsault_spd[pl_w->atck_level].spd_x ;
	pl_w->acc.x = pl_w->pl_dir ? moonsault_spd[pl_w->atck_level].acc_x : -moonsault_spd[pl_w->atck_level].acc_x ;
	pl_w->spd.y = moonsault_spd[pl_w->atck_level].spd_y ;
	pl_w->acc.y = moonsault_spd[pl_w->atck_level].acc_y ;
	if( ch_med( pl_w ) ) pl_w->spd.x = pl_w->pl_dir ? ( moonsault_spd[0].spd_x + moonsault_spd[1].spd_x ) * 0.5f : -( moonsault_spd[0].spd_x + moonsault_spd[1].spd_x ) * 0.5f ;
	shl21_00_set( pl_w, 9, 0 ) ;
	pl_w->char_no.b.no = ch_med( pl_w ) ? 22 : pl_w->atck_level ? 23 : 21 ;
	pl_char_set( pl_w, Char_Special, pl_w->char_no.b.no ) ;
}

/*--------------------------------------------------------------*/
static void moonsault_leap( PLAYER_WORK *pl_w )	/* mediums mod: the jump before it */
{
	pl_char_move( pl_w ) ;
	pl_w->pos.x += pl_w->spd.x ;
	pl_w->pos.y += pl_w->spd.y ;
	pl_w->spd.y += pl_w->acc.y ;
	pl_wall_ck( pl_w ) ;
	if( pl_w->spd.y <= 0.0f ) moonsault_init( pl_w ) ;	/* at the top */
}

/*--------------------------------------------------------------*/
static void moonsault_move( PLAYER_WORK *pl_w )
{
	if( !pl_w->cg_type ){
		pl_w->pos.x += pl_w->spd.x ;
		pl_w->spd.x += pl_w->acc.x ;
		pl_w->pos.y += pl_w->spd.y ;
		pl_w->spd.y += pl_w->acc.y ;
		if( ( pl_w->pl_dir && pl_w->spd.x < 0.0f ) || ( !pl_w->pl_dir && pl_w->spd.x > 0.0f ) ){
			RATE_CLR_X( pl_w ) ;
		}
		if( pl_w->pos.y <= pl_w->ground_y ) pl_w->pos.y = pl_w->ground_y ;
	}
	if( pl_char_move( pl_w ) < 0 ){
		RATE_CLR_X( pl_w ) ;
		pl_jump_ret( pl_w ) ;
		return ;
	}
	if( pl_w->cg_flag1 ){
		pl_w->cg_flag1 = 0 ;
		pl_w->atck_no = pl21_at_moonsault_2 ;
		HIT_RESET( pl_w ) ;
	}
}

static void snapback_init( PLAYER_WORK *pl_w );
static void snapback_wait( PLAYER_WORK *pl_w );
static void snapback_jump( PLAYER_WORK *pl_w );
static void snapback_air( PLAYER_WORK *pl_w );
static void snapback_end( PLAYER_WORK *pl_w );

/*==============================================================*/
/*			The snapback: a flash, then a short leap forward	*/
/*==============================================================*/
static void sp_snapback( PLAYER_WORK *pl_w )
{
	static void ( *snapback_jmp[])( PLAYER_WORK *pl_w ) = {
		snapback_init, snapback_wait, snapback_jump, snapback_air, snapback_end,
	} ;

	snapback_jmp[pl_w->routine_2]( pl_w ) ;
}

/*==============================================================*/
static void snapback_init( PLAYER_WORK *pl_w )
{
	pl_w->routine_2 ++ ;
	pl_w->spd.x = 0.0f ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.x = 0.0f ;
	pl_w->acc.y = 0.0f ;
	pl_w->pos.y = pl_w->ground_y ;
	pl_w->pl_stance = STANCE_STAND ;
	pl_color_set( pl_w, PC_DEFAULT ) ;
	pl_dir_set( pl_w ) ;
	pl_sp_ef_set( pl_w ) ;
	pl_w->atck_no = pl21_at_snapback ;
	HIT_RESET( pl_w ) ;
	pl_char_set( pl_w, Char_Special, 24 ) ;
}

/*--------------------------------------------------------------*/
static void snapback_wait( PLAYER_WORK *pl_w )
{
	VEC3 ofs ;

	if( pl_char_move( pl_w ) < 0 ){
		pl_stand_ret( pl_w ) ;
		return ;
	}
	if( pl_w->cg_type & 1 ){
		pl_w->cg_type = 0 ;
		ofs.x = 25.0f ;
		ofs.y = DOT_Y( 88.0f ) ;
		ofs.z = 0.0f ;
		pl_snap_flash( pl_w, &ofs ) ;
	}
}

/*--------------------------------------------------------------*/
static void snapback_jump( PLAYER_WORK *pl_w )
{
	pl_char_move( pl_w ) ;
	if( pl_w->cg_type ){
		pl_w->routine_2 ++ ;
		pl_w->cg_type = 0 ;
		pl_w->spd.x = pl_w->pl_dir ? 5.0f : -5.0f ;
		pl_w->acc.x = 0.0f ;
		pl_w->spd.y = DOT_Y( 4.0f ) ;
		pl_w->acc.y = -1.0044643f ;
		pl_se_req( pl_w, SE_SWING_M ) ;
	}
}

/*--------------------------------------------------------------*/
static void snapback_air( PLAYER_WORK *pl_w )
{
	if( !pl_w->cg_type ) pl_char_move( pl_w ) ;
	pl_w->pos.x += pl_w->spd.x ;
	pl_w->spd.x += pl_w->acc.x ;
	pl_w->pos.y += pl_w->spd.y ;
	pl_w->spd.y += pl_w->acc.y ;
	if( pl_w->pos.y <= pl_w->ground_y ){
		pl_w->routine_2 ++ ;
		pl_w->pos.y = pl_w->ground_y ;
		pl_w->pl_stance = STANCE_STAND ;
		pl_w->spd.x = 0.0f ;
		pl_w->spd.y = 0.0f ;
		pl_w->acc.x = 0.0f ;
		pl_w->acc.y = 0.0f ;
	}
}

/*--------------------------------------------------------------*/
static void snapback_end( PLAYER_WORK *pl_w )
{
	if( pl_char_move( pl_w ) < 0 ) pl_stand_ret( pl_w ) ;
}

/*==============================================================*/
/*			A special move: a pose that ends standing			*/
/*==============================================================*/
static void sp_chouhatsu( PLAYER_WORK *pl_w )
{
	if( !pl_w->routine_2 ){
		pl_w->routine_2 ++ ;
		pl_w->pl_stance = STANCE_STAND ;
		pl_w->pos.y = pl_w->ground_y ;
		pl_char_set( pl_w, Char_Extra, 2 ) ;
	} else if( pl_char_move( pl_w ) < 0 ){
		pl_color_set( pl_w, PC_DEFAULT ) ;
		pl_w->spd.x = 0.0f ;
		pl_w->spd.y = 0.0f ;
		pl_w->acc.x = 0.0f ;
		pl_w->acc.y = 0.0f ;
		pl_stand_ret( pl_w ) ;
	}
}

static void t_kick_init( PLAYER_WORK *pl_w );
static void t_kick_move( PLAYER_WORK *pl_w );
static void t_kick_land( PLAYER_WORK *pl_w );

/****************************************************************/
/*			A kick that leaps off the wall						*/
/****************************************************************/
void	pl21_t_kick( PLAYER_WORK *pl_w )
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
	pl_w->pos.y += DOT_Y( 48.0f ) ;
	pl_w->spd.x = DOT_X( 16.0f ) ;
	if( !pl_w->pl_dir ) pl_w->spd.x = -pl_w->spd.x ;
	pl_w->acc.x = 0.0f ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.y = -DOT_Y( 0.25f ) ;
	pl_w->atck_no = pl21_at_t_kick ;
	HIT_RESET( pl_w ) ;
	pl_char_set( pl_w, Char_Extra, 3 ) ;
}

/*--------------------------------------------------------------*/
static void t_kick_move( PLAYER_WORK *pl_w )
{
	pl_char_move( pl_w ) ;
	pl_w->pos.x += pl_w->spd.x ;
	pl_w->spd.x += pl_w->acc.x ;
	pl_w->pos.y += pl_w->spd.y ;
	pl_w->spd.y += pl_w->acc.y ;
	if( pl_land_ck( pl_w ) ){
		pl_w->routine_2 ++ ;
		pl_land_ef_set( pl_w ) ;
		pl_char_set( pl_w, Char_Extra, 4 ) ;
	}
}

/*--------------------------------------------------------------*/
static void t_kick_land( PLAYER_WORK *pl_w )
{
	if( pl_char_move( pl_w ) < 0 ) pl_stop_stand_ret( pl_w ) ;
	else if( pl_w->cg_type ) pl_w->cg_type = 0 ;
}

static PLAYER_WORK *nml_catch_ck( PLAYER_WORK *pl_w );
static PLAYER_WORK *crouch_catch_ck( PLAYER_WORK *pl_w );
static PLAYER_WORK *jump_catch_ck( PLAYER_WORK *pl_w );

/****************************************************************/
/*			Can a throw start?									*/
/****************************************************************/
PLAYER_WORK *pl21_catch_ck( PLAYER_WORK *pl_w )
{
	static PLAYER_WORK *( *catch_ck_jmp[])( PLAYER_WORK *pl_w ) = {
		nml_catch_ck, crouch_catch_ck, jump_catch_ck, nml_catch_ck,
	} ;

	return catch_ck_jmp[pl_w->pl_stance]( pl_w ) ;
}

/*==============================================================*/
static PLAYER_WORK *nml_catch_ck( PLAYER_WORK *pl_w )
{
	PLAYER_WORK *em ;

	if( !( pl_w->dir = ( pl_w->atck_lever & ( KEY_FORWARD | KEY_BACK ) ) >> 10 ) ) return 0 ;
	if( pl_w->atck_pk == 0 && ( pl_w->atck_level == 1 || ch_med_btn( pl_w ) ) ){	/* mediums mod: MP too */
		if( ( em = pl_catch_ck( pl_w ) ) ){
			pl_w->catch_no = 0 ;
			return em ;
		}
		return 0 ;
	}
	if( pl_w->atck_pk == 1 && ( pl_w->atck_level == 1 || ch_med_btn( pl_w ) ) ){	/* mediums mod: MK too */
		if( ( em = pl_catch_ck( pl_w ) ) ){
			pl_w->catch_no = 1 ;
			return em ;
		}
		return 0 ;
	}
	return 0 ;
}

/*==============================================================*/
static PLAYER_WORK *crouch_catch_ck( PLAYER_WORK *pl_w )
{
	return 0 ;
}

/*==============================================================*/
static PLAYER_WORK *jump_catch_ck( PLAYER_WORK *pl_w )
{
	PLAYER_WORK *em ;

	if( !( pl_w->dir = ( pl_w->atck_lever & ( KEY_FORWARD | KEY_BACK ) ) >> 10 ) ) return 0 ;
	if( pl_w->atck_pk == 0 && ( pl_w->atck_level == 1 || ch_med_btn( pl_w ) ) && pl_w->pos.y > DOT_Y( 64.0f ) ){	/* mediums mod: MP too */
		if( ( em = pl_catch_ck( pl_w ) ) ){
			pl_w->catch_no = 2 ;
			return em ;
		}
		return 0 ;
	}
	return 0 ;
}

static void nml_p_set( PLAYER_WORK *pl_w );
static void nml_k_set( PLAYER_WORK *pl_w );
static void jump_p_set( PLAYER_WORK *pl_w );

/****************************************************************/
/*			Start the throw that pl21_catch_ck chose			*/
/****************************************************************/
void	pl21_catch_set( PLAYER_WORK *pl_w )
{
	static void ( *catch_set_jmp[])( PLAYER_WORK *pl_w ) = {
		nml_p_set, nml_k_set, jump_p_set,
	} ;

	catch_gauge_add( pl_w ) ;
	catch_set_jmp[pl_w->catch_no & CATCH_NO_MASK]( pl_w ) ;
}

/*==============================================================*/
static void nml_p_set( PLAYER_WORK *pl_w )
{
	VEC3 ofs ;

	pl_w->catch_w->pl_dir = pl_w->catch_w->disp_dir = pl_w->pl_dir ^ 1 ;
	if( pl_w->dir & 1 ){
		pl_w->pl_dir = pl_w->disp_dir = pl_w->pl_dir ^ 1 ;
		pl_w->catch_w->pl_dir = pl_w->catch_w->disp_dir = pl_w->pl_dir ^ 1 ;
	}
	ofs.x = DOT_X( 20.0f ) ;
	ofs.y = 195.0f ;
	ofs.z = 0.0f ;
	nage_hit_set( pl_w, &ofs ) ;
	pl_w->hit_stop = 10 ;
	scr_excep_set( pl_w, 5, 5 ) ;
	pl_char_set( pl_w, Char_Catch, 0 ) ;
}

/*==============================================================*/
static void nml_k_set( PLAYER_WORK *pl_w )
{
	VEC3 ofs ;

	pl_w->catch_w->pl_dir = pl_w->catch_w->disp_dir = pl_w->pl_dir ^ 1 ;
	ofs.x = -80.0f ;
	ofs.y = DOT_Y( 86.0f ) ;
	ofs.z = 0.0f ;
	nage_hit_set( pl_w, &ofs ) ;
	pl_w->hit_stop = 10 ;
	scr_excep_set( pl_w, 5, 5 ) ;
	pl_char_set( pl_w, Char_Catch, 1 ) ;
}

/*==============================================================*/
static void jump_p_set( PLAYER_WORK *pl_w )
{
	VEC3 ofs ;

	pl_w->catch_w->pl_dir = pl_w->catch_w->disp_dir = pl_w->pl_dir ^ 1 ;
	ofs.x = -DOT_X( 14.0f ) ;
	ofs.y = DOT_Y( 107.0f ) ;
	ofs.z = 0.0f ;
	nage_hit_set( pl_w, &ofs ) ;
	pl_w->hit_stop = 10 ;
	scr_excep_set( pl_w, 5, 5 ) ;
	pl_char_set( pl_w, Char_Catch, 2 ) ;
}

static void nml_p_catch( PLAYER_WORK *pl_w );
static void nml_k_catch( PLAYER_WORK *pl_w );
static void jump_p_catch( PLAYER_WORK *pl_w );

/****************************************************************/
/*			A throw in progress									*/
/****************************************************************/
void	pl21_catch( PLAYER_WORK *pl_w )
{
	static void ( *catch_jmp[])( PLAYER_WORK *pl_w ) = {
		nml_p_catch, nml_k_catch, jump_p_catch,
	} ;

	pl_w->catch_flag = 1 ;
	catch_jmp[pl_w->catch_no & CATCH_NO_MASK]( pl_w ) ;
}

/*==============================================================*/
static void nml_p_catch( PLAYER_WORK *pl_w )
{
	PLAYER_WORK *em ;

	if( pl_char_move( pl_w ) >= 0 ){
		if( pl_w->cg_type ){
			pl_w->cg_type = 0 ;
			em = pl_w->catch_w ;
			em->dm_hit_w = pl_w ;
			em->catch_type = 11 ;
			em->atck_no = pl21_at_throw_p ;
			SCR_EXCEP_SET ;
			catch_se_req( pl_w ) ;
		}
		return ;
	}
	pl_stand_ret( pl_w ) ;
}

/*==============================================================*/
static void nml_k_catch( PLAYER_WORK *pl_w )
{
	PLAYER_WORK *em ;
	VEC3 ofs ;

	if( pl_char_move( pl_w ) >= 0 ){
		if( pl_w->cg_type < 0 ){
			pl_w->cg_type = 0 ;
			em = pl_w->catch_w ;
			em->atck_no = pl21_at_throw_k_hit ;
			catch_damage( pl_w ) ;
			ofs.x = -DOT_X( 32.0f ) ;
			ofs.y = DOT_Y( 32.0f ) ;
			ofs.z = 0.0f ;
			hit_mark_set( pl_w, &ofs, 1 ) ;
			pl_voice_req( pl_w, 3 ) ;
			pl_se_req( pl_w, 0 ) ;
		} else if( pl_w->cg_type > 0 ){
			pl_w->cg_type = 0 ;
			em = pl_w->catch_w ;
			em->dm_hit_w = pl_w ;
			em->catch_type = 1 ;
			em->atck_no = pl21_at_throw_k ;
			SCR_EXCEP_SET ;
		}
		return ;
	}
	pl_stand_ret( pl_w ) ;
}

/*==============================================================*/
static void jump_p_catch( PLAYER_WORK *pl_w )
{
	PLAYER_WORK *em ;
	VEC3 ofs ;

	if( pl_w->routine_2 == 0 ){
		pl_w->pos.x += pl_w->spd.x ;
		pl_w->spd.x += pl_w->acc.x ;
		pl_w->pos.y += pl_w->spd.y ;
		pl_w->spd.y += pl_w->acc.y ;
		if( !pl_w->cg_type ) pl_char_move( pl_w ) ;
		if( pl_w->routine_3 == 0 && pl_w->pos.y <= DOT_Y( 160.0f ) ){
			pl_w->routine_3 ++ ;
			pl_voice_req( pl_w, 5 ) ;
		}
		if( pl_w->pos.y <= pl_w->ground_y ){
			pl_w->routine_2 ++ ;
			pl_char_set( pl_w, Char_Catch, 3 ) ;
			catch_se_req( pl_w ) ;
		}
	} else {
		if( pl_char_move( pl_w ) >= 0 ){
			if( pl_w->cg_type < 0 ){
				pl_w->cg_type = 0 ;
				em = pl_w->catch_w ;
				em->atck_no = pl21_at_air_throw_hit ;
				catch_damage( pl_w ) ;
				ofs.x = -DOT_X( 32.0f ) ;
				ofs.y = DOT_Y( 32.0f ) ;
				ofs.z = 0.0f ;
				hit_mark_set( pl_w, &ofs, 1 ) ;
			} else if( pl_w->cg_type > 0 ){
				pl_w->cg_type = 0 ;
				em = pl_w->catch_w ;
				em->dm_hit_w = pl_w ;
				em->catch_type = 1 ;
				em->atck_no = pl21_at_air_throw ;
			}
			return ;
		}
		pl_stand_ret( pl_w ) ;
	}
}

/****************************************************************/
/*			Holding the opponent								*/
/****************************************************************/
void	pl21_hold( PLAYER_WORK *pl_w )
{
	if( ( pl_w->catch_no & CATCH_NO_MASK ) == FM_CATCH ){	/* mediums mod: Final Mission: his own routine places them */
		if( (( PL21_LOCAL_W * )pl_w->tlocal )->fm_t < FM_LAND ) catch_pos_set( pl_w->catch_w, pl_w ) ;	/* their pose, until they are on the floor */
		fm_place( pl_w, pl_w->catch_w ) ;
		return ;
	}
	catch_pos_set( pl_w->catch_w, pl_w ) ;
}

/****************************************************************/
/*			The moves done with a partner: a team hyper			*/
/*			combo, a combined hyper and an assist				*/
/****************************************************************/
void	pl21_sp_unison( PLAYER_WORK *pl_w )
{
	pl_w->routine_2 = pl_w->routine_3 = pl_w->routine_1 = PL_NORM ;
	switch( pl_w->pl_personal ){
	case 0:
		pl_w->pl_sp_type = pl21_sp_break ;
		break ;
	case 1:
		pl_w->pl_sp_type = pl21_sp_justice ;
		break ;
	case 2:
		pl_w->pl_sp_type = pl21_sp_break ;
		break ;
	}
	act_st_set( pl_w, N_SUPER ) ;
}

/****************************************************************/
void	pl21_sp_gattai( PLAYER_WORK *pl_w )
{
	pl_w->routine_2 = pl_w->routine_3 = pl_w->routine_1 = PL_NORM ;
	switch( pl_w->pl_personal ){
	case 0:
		pl_w->pl_sp_type = pl21_sp_break ;
		break ;
	case 1:
		pl_w->pl_sp_type = pl21_sp_justice ;
		break ;
	case 2:
		pl_w->pl_sp_type = pl21_sp_break ;
		break ;
	}
	act_st_set( pl_w, N_SUPER ) ;
}

/****************************************************************/
void	pl21_sp_assist( PLAYER_WORK *pl_w )
{
	pl_w->routine_2 = pl_w->routine_3 = pl_w->routine_1 = PL_NORM ;
	switch( pl_w->pl_personal ){
	case 0:
		pl_w->pl_sp_type = pl21_sp_sonic ;
		pl_w->atck_level = 1 ;
		ch_partner_med( pl_w ) ;	/* mediums mod */
		break ;
	case 1:
		pl_w->pl_sp_type = pl21_sp_smr ;
		pl_w->atck_level = 1 ;
		ch_partner_med( pl_w ) ;	/* mediums mod */
		break ;
	case 2:
		pl_w->pl_sp_type = mod_ultimate( PL_CHARLIE ) ? pl21_sp_moonsault : pl21_sp_sonic ;	/* mediums mod */
		pl_w->atck_level = 1 ;
		ch_partner_med( pl_w ) ;	/* mediums mod */
		break ;
	}
	act_st_set( pl_w, N_SPECIAL ) ;
}

/****************************************************************/
void	pl21_sp_zero( PLAYER_WORK *pl_w )
{
	pl_w->routine_1 = PL_NORM ;
	pl_w->routine_2 = pl_w->routine_3 = 0 ;
	switch( pl_w->pl_personal ){
	case 0:
		pl_w->pl_sp_type = pl21_sp_sonic ;
		pl_w->atck_level = 1 ;
		ch_partner_med( pl_w ) ;	/* mediums mod */
		break ;
	case 1:
		pl_w->pl_sp_type = pl21_sp_smr ;
		pl_w->atck_level = 1 ;
		ch_partner_med( pl_w ) ;	/* mediums mod */
		break ;
	case 2:
		pl_w->pl_sp_type = mod_ultimate( PL_CHARLIE ) ? pl21_sp_moonsault : pl21_sp_smr ;	/* mediums mod */
		pl_w->atck_level = 1 ;
		ch_partner_med( pl_w ) ;	/* mediums mod */
		break ;
	}
	act_st_set( pl_w, N_SPECIAL ) ;
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "s_pl21.c" End of File	*/
