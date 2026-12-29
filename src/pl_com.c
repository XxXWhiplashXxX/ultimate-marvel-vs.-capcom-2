/* The player's command checks: dashes and super jumps, the team moves (assists, tags, team hyper
   combos, counters and snapbacks), the taunt, and the readers for motion, charge and button
   commands. */
#include "player.h"
#include "vec.h"
#include "libc.h"
#include "system.h"
#include "vs_sys.h"
#include "work.h"
#include "pl_com.h"
#include "combo.h"
#include "o_sub1.h"
#include "pl_act.h"

/* each character's least height for an air dash, in 256ths of 2.142857 */
extern Sint16 air_dash_y_tbl[];

/* a command's move number, read as the low byte of com[2] */
#define COM_NO( com )	( ( Uint8 * )&( com )[2] )[0]

/* the frames more that a command's steps are waited for: the home game's option gives each side
   some, but not over the network */
#ifdef TARGET_DC
#define COM_TIME_ADD( pl_w )	( Sys->home_mode != HOME_NETWORK ? option_w.com_time[( pl_w )->pl_no] * 10 : 0 )
#else
#define COM_TIME_ADD( pl_w )	0
#endif

static Uint8 dash_cancel_ck( PLAYER_WORK *pl_w );
extern int bis_dash8( PLAYER_WORK *pl_w ) ;	/* mediums mod: s_pl26.c */
static Uint8 sjump_ukemi_ck( PLAYER_WORK *pl_w );
static Uint8 cpu_partner_sel( PLAYER_WORK *pl_w );
static Uint8 cpu_snapback_sel( PLAYER_WORK *pl_w );
static Uint8 com_nml_start( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw );
static Uint8 com_nml_lever( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw );
static Uint8 com_nml_sw( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw );
static Uint8 com_nml_sw_all( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw );
static Uint8 com_nml_04( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw );
static Uint8 com_tame_start( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw );
static Uint8 com_tame_hold( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw );
static Uint8 com_tame_release( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw );
static Uint8 com_tame_lever( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw );
static Uint8 com_tame_sw( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw );
static Uint8 com_renda_start( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw );
static Uint8 com_renda_count( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw );
static Uint8 com_renda_end( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw );
static Uint8 com_rot_start( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw );
static Uint8 com_rot_dir( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw );
static Uint8 com_rot_turn( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw );
static Uint8 com_seq_start( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw );
static Uint8 com_seq_next( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw );
static Uint8 com_seq_sw( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw );
static Uint8 com_hold_start( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw, Uint16 sw );
static Uint8 com_hold_wait( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw, Uint16 sw );
static Uint8 com_hold_release( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw, Uint16 sw );
static Uint8 com_hold_retry( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw, Uint16 sw );
static int med_pair_ck( Uint16 word, Uint16 sw );	/* mediums mod */
extern int mod_switch( int side, int which );	/* mediums mod: the port's (nl_am.c) */
extern int mod_ultimate( int type ) ;	/* mediums mod: the port's (nl_am.c), F1's ULTIMATE */
extern int mod_cmd_cancel_ok( PLAYER_WORK *pl_w ) ;	/* mediums mod: pl_act.c, F1's COMMAND CANCEL */
extern Uint8 mod_cmd_stance( PLAYER_WORK *pl_w ) ;
#define MOD_AIR_CANCEL	0x18	/* mediums mod: F1's AIR CANCEL, on the first Abyss's bit (no one picks him) */
static Uint8 com_sw_ok( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw, Uint16 sw );
static Uint8 com_ok( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw, Uint16 sw );
static Uint8 sp_ok_cut_ck( PLAYER_WORK *pl_w );
static void com_timer_set( PLAYER_WORK *pl_w, COM_WORK *cw );
static int cpu_renda_ck( PLAYER_WORK *pl_w );

/* mediums mod: F1's EASY INPUTS, for the player's own side. A mashed move takes 3 presses of one button, up to
   16 frames apart (MvC2: 4, up to 10); a button sequence (Raging Demon and its like) gets 30 frames a step */
#define EASY_INPUTS( w )	mod_switch( ( w )->pl_no, MOD_SW_EASY )
#define EASY_MASH	3
#define EASY_MASH_TIME	16
#define EASY_SEQ_TIME	30

/****************************************************************/
Uint8 pl_dash_ck( PLAYER_WORK *pl_w )
{
	COM_WORK *cw = &pl_w->dash_w ;
	Uint16 sw ;

	cw->ok_flag = 0 ;
	if( pl_w->act_st == N_GUARD || pl_w->act_st == N_AIR_GUARD ){
		if( !dash_cancel_ck( pl_w ) ) return 0 ;
	}
	if( pl_w->target_w->fly_screen_flag ) return ;	/* no value, as in the arcade build */
	if( sw_now_ck( pl_w, 0x0300, &sw, 0 ) ){
		cw->sw = pl_w->pl_sw_new ;
	} else {
		if( !cw->step ){
			sw = pl_w->pl_sw_now ;
			sw &= ( KEY_FORWARD | KEY_BACK ) ;
			if( !sw ) return 0 ;
			if( sw != pl_w->pl_sw_now ) return 0 ;
			cw->step = 1 ;
			cw->sw = sw ;
			cw->timer = 15 ;
			return 0 ;
		}
		if( -- cw->timer < 0 ){
			cw->step = 0 ;
			return 0 ;
		}
		sw = pl_w->pl_sw_now ;
		sw &= ( KEY_FORWARD | KEY_BACK ) ;
		if( !sw ) return 0 ;
		if( sw != pl_w->pl_sw_now ) return 0 ;
		if( sw != cw->sw ) return 0 ;
		if( pl_w->pl_stance == STANCE_CROUCH ) return 0 ;
	}
	cw->step = 0 ;
	cw->ok_flag = 1 ;
	cw->dir = ( cw->sw & 0x0400 ) >> 10 ;
	return 1 ;
}

/****************************************************************/
Uint8 pl_dash_set( PLAYER_WORK *pl_w )
{
	COM_WORK *cw ;
	Uint8 act ;

	if( ABYSS_CK( pl_w ) ) return 0 ;
	cw = &pl_w->dash_w ;
	if( cw->ok_flag != 1 ) return 0 ;
	cw->ok_flag = 0 ;
	if( !cw->dir ){
		act = 10 ;
	} else {
		if( pl_w->pl_type == PL_ZANGIEF ) return 0 ;
		act = 11 ;
	}
	if( pl_w->act_st != act ) return pl_act_set( pl_w, act ) ;
	return 0 ;
}

/****************************************************************/
/*			Mediums mod: F1's AIR CANCEL (mod_ultimate's		*/
/*			MOD_AIR_CANCEL, the never-picked Abyss's bit). An	*/
/*			air normal that has hit or been blocked may go on	*/
/*			into an air dash, an air jump or flight in the		*/
/*			frames a chain into the next normal would take		*/
/****************************************************************/
int mod_air_cancel_ok( PLAYER_WORK *pl_w )
{
	if( pl_w->cpu_flag || !mod_ultimate( MOD_AIR_CANCEL ) ) return 0 ;
	if( pl_w->act_st != N_NML_ATCK || pl_w->pl_stance != STANCE_AIR ) return 0 ;
	if( pl_w->routine_1 != PL_NORM ) return 0 ;
	if( pl_w->cg_atck_flag & CG_ATCK_NG || !pl_w->hit_flag ) return 0 ;
	return 1 ;
}

/****************************************************************/
Uint8 pl_air_dash_ck( PLAYER_WORK *pl_w, COM_WORK *cw )
{
	Uint16 sw ;
	Uint16 lever ;
	Float y ;

	if( pl_w->target_w->fly_screen_flag ) return 0 ;
	y = pl_w->ground_y + air_dash_y_tbl[pl_w->pl_type] * 2.142857f / 256.0f ;
	if( pl_w->pos.y < y ) return 0 ;
	if( sw_now_ck( pl_w, 0x0300, &sw, 0 ) ){
		cw->sw = pl_w->pl_sw_new ;
	} else {
		sw = 0x0800 ;
		if( DASH8_CK( pl_w ) || bis_dash8( pl_w ) ) sw = 0x3c00 ;	/* mediums mod: M. Bison */
		if( DASH2_CK( pl_w ) ) sw = 0x0c00 ;
		if( !cw->step ){
			if( cw->sw = pl_w->pl_sw_now & sw ){
				cw->timer = 15 ;
				cw->step ++ ;
			}
			return 0 ;
		}
		if( -- cw->timer <= 0 ) return cw->step = 0 ;
		if( !( lever = pl_w->pl_sw_now & sw ) ) return 0 ;
		if( lever != cw->sw ) return 0 ;
	}
	cw->step = 0 ;
	if( pl_w->pl_stance != STANCE_AIR ) return 0 ;
	if( pl_w->routine_1 ) return 0 ;
	if( pl_w->cg_atck_flag & CG_ATCK_ALL && !mod_air_cancel_ok( pl_w ) ) return 0 ;	/* mediums mod: AIR CANCEL */
	if( pl_w->jump_dash_cnt ) return 0 ;
	if( pl_w->act_st == N_AIR_DASH ) return 0 ;
	if( pl_w->act_st == N_AIR_GUARD ) return 0 ;
	if( pl_w->act_st == N_SPECIAL ) return 0 ;
	if( pl_w->act_st == N_SUPER ) return 0 ;
	if( pl_w->act_st == N_ESCAPE ) return 0 ;
	if( pl_w->act_st == N_CHANGE ) return 0 ;
	if( !pl_w->fly_flag ) pl_w->jump_dash_cnt ++ ;
	sw = 0x0800 ;
	if( DASH8_CK( pl_w ) || bis_dash8( pl_w ) ) sw = 0x3c00 ;	/* mediums mod: M. Bison */
	if( DASH2_CK( pl_w ) ) sw = 0x0c00 ;
	pl_w->dir = ( cw->sw & sw ) >> 10 ;
	return pl_act_set( pl_w, N_AIR_DASH ) ;
}

/****************************************************************/
Uint8 pl_air_dash_sw_ck( PLAYER_WORK *pl_w )
{
	Uint16 sw ;
	Float y ;

	if( pl_w->target_w->fly_screen_flag ) return 0 ;
	if( pl_w->pl_stance != STANCE_AIR ) return 0 ;
	if( pl_w->routine_1 != PL_NORM ) return 0 ;
	if( pl_w->jump_dash_cnt ) return 0 ;
	if( pl_w->act_st == N_AIR_DASH ) return 0 ;
	if( pl_w->act_st == N_AIR_GUARD ) return 0 ;
	if( pl_w->act_st == N_ESCAPE ) return 0 ;
	if( !pl_w->fly_flag ){
		y = pl_w->ground_y + air_dash_y_tbl[pl_w->pl_type] * 2.142857f / 256.0f ;
		if( pl_w->pos.y < y ) return 0 ;
	}
	if( !sw_now_ck( pl_w, 0x0300, &sw, 0 ) ) return 0 ;
	if( ( pl_w->cg_atck_flag & CG_ATCK_ALL ) && pl_w->fly_flag && !mod_air_cancel_ok( pl_w ) ) return 0 ;	/* mediums mod: AIR CANCEL */
	if( !sp_ok_ck( pl_w ) ) return 0 ;
	pl_w->dir = ( pl_w->pl_sw_new & KEY_LEVER ) >> 10 ;
	if( !pl_w->fly_flag ) pl_w->jump_dash_cnt ++ ;
	return pl_act_set( pl_w, N_AIR_DASH ) ;
}

/*==============================================================*/
/*			During a dash: both punches again end it, unless	*/
/*			guard_back_flag lets the dash go on							*/
/*==============================================================*/
static Uint8 dash_cancel_ck( PLAYER_WORK *pl_w )
{
	Uint16 sw ;

	if( pl_w->guard_back_flag > 0 ){
		if( !sw_now_ck( pl_w, 0x0300, &sw, 0 ) ) return 1 ;
		pl_w->guard_back_flag = -1 ;
	}
	memset( &pl_w->dash_w, 0, sizeof( COM_WORK ) ) ;
	return 0 ;
}

/****************************************************************/
/*			Mediums mod: any two kicks together, the super		*/
/*			jump's short way, when the player has it on			*/
/****************************************************************/
int pl_kk_jump_ck( PLAYER_WORK *pl_w )
{
	Uint16 sw ;

	if( pl_w->cpu_flag || !mod_switch( pl_w->pl_no, MOD_SW_KK_JUMP ) ) return 0 ;
	return sw_now_ck( pl_w, KEY_KICK, &sw, 0 ) ;
}

/****************************************************************/
Uint8 pl_sjump_ck( PLAYER_WORK *pl_w )
{
	COM_WORK *cw = &pl_w->sjump_w ;

	if( pl_w->routine_1 != PL_NORM ) return sjump_ukemi_ck( pl_w ) ;
	/* mediums mod: F1's UNFLY FIX (mod_ultimate's 59). An air recovery or an air hit leaves every jump attack allowed
	   (jump_atk_cnt -1), and nothing on the ground takes that back, so a flier's next flight from the ground ends in a
	   fall with every chain ("unfly mode"). Back on the ground, it's a jump's one punch and one kick again */
	if( mod_ultimate( 59 ) && pl_w->pl_stance != STANCE_AIR && pl_w->act_st != N_SJUMP ) pl_w->jump_atk_cnt = JATK_ONE ;
	if( !pl_w->hit_stop ) cw->ok_flag = 0 ;
#ifdef TARGET_DC	/* the training's dummy, set to super jump */
	if( Sys->home_mode == HOME_TRAINING && training_work.stance == 3 && training_work.side == 2 - ( pl_w->pl_index & 1 ) ){
		cw->step = 0 ;
		cw->ok_flag = 2 ;
		return 1 ;
	}
#endif
	/* mediums mod: two kicks, now or kept from the hit stop of the attack they cancel */
	if( pl_kk_jump_ck( pl_w ) && pl_w->hit_stop ) pl_w->pl_stop_now |= KEY_KK_STOP ;
	if( pl_kk_jump_ck( pl_w ) || ( pl_w->act_st == N_NML_ATCK && pl_w->pl_stop_now & KEY_KK_STOP ) ){
		cw->step = 0 ;
		cw->ok_flag = 2 ;
		return 1 ;
	}
	if( !cw->step ){
		if( pl_w->pl_sw_now & KEY_DOWN ){
			cw->step = 1 ;
			cw->timer = 15 ;
		}
		return 0 ;
	}
	if( -- cw->timer < 0 ){
		cw->step = 0 ;
		return 0 ;
	}
	if( !( pl_w->pl_sw_now & KEY_UP ) ) return 0 ;
	cw->step = 0 ;
	cw->ok_flag = 2 ;
	return 1 ;
}

/* the throw escape: back, down-back, down and a button */
static Uint16 com_ukemi[] = { 3, COM_FREE, 0, 0, KEY_BACK, KEY_DOWN | KEY_BACK, KEY_DOWN, KEY_ATCK } ;

/* mediums mod: F1's RECOVERY. EASY (mod_ultimate's MOD_RECOVER_EASY): HP or HK held techs a knockdown or a throw.
   FIGHTERZ (MOD_RECOVER_FZ): forward, back or up held on the ground techs it, and the air recovery waits for a direction
   and an attack (mod_air_recover_ok). Either way ukemi_flag is then MOD_UKEMI_STICK, and the get-up (pl_act.c) goes the
   way the stick is held */
#define MOD_RECOVER_EASY	62
#define MOD_RECOVER_FZ	60
#define MOD_EASY_CROSS	61	/* F1's EASY CROSSOVER: forward and an assist while guarding counters */
#define MOD_UKEMI_STICK	-2
#define FZ_ROLL	1	/* mod_fz_kind's: a roll, forward or back */
#define FZ_UP	2	/* the flip up off the floor */
#define FZ_LAY	3	/* lying down, down held */
#define FZ_RISE	4	/* the 15-frame get-up after lying */
#define FZ_AIR	5	/* an air recovery */
void mod_fz_set( PLAYER_WORK *pl_w, int kind, int len ) ;

static int heavy_tech_ck( PLAYER_WORK *pl_w )
{
	if( pl_w->cpu_flag ) return 0 ;
	if( mod_ultimate( MOD_RECOVER_FZ ) ){
		/* on the floor only: knocked down, or thrown and landed; down lies there (FZ_LAY) */
		if( pl_w->pl_stance != STANCE_DOWN && ( pl_w->routine_1 != PL_CAUGHT || pl_w->pos.y > pl_w->ground_y ) ) return 0 ;
		return ( pl_w->pl_sw_new & KEY_LEVER ) != 0 ;
	}
	if( !mod_ultimate( MOD_RECOVER_EASY ) ) return 0 ;
	return ( pl_w->pl_sw_new & KEY_HEAVY ) != 0 ;
}

/* mediums mod: whether a knocked-away player rights himself in the air now: always, unless F1's RECOVERY is FIGHTERZ,
   which waits for a direction and an attack held (pl_dm.c) */
int mod_air_recover_ok( PLAYER_WORK *pl_w )
{
	if( !mod_ultimate( MOD_RECOVER_FZ ) ) return 1 ;
	if( !pl_w->cpu_flag && !( pl_w->pl_sw_new & KEY_NML ) ) return 0 ;	/* an attack held; no direction keeps the momentum */
	mod_fz_set( pl_w, FZ_AIR, 20 ) ;	/* the caller rights him now */
	return 1 ;
}

/* mediums mod: FIGHTERZ's timing, FighterZ's frames over MvC2's animations, each player work's: what it does (FZ_*), the
   frame it started (Sys->game_timer0, which counts the screen's frames; the game's own ticks run twice on some) and how
   many it lasts */
Uint8 mod_fz_kind[6] ;
Sint32 mod_fz_t0[6] ;
Uint8 mod_fz_len[6] ;
extern void pl_color_set( PLAYER_WORK *pl_w, int no ) ;
/* the white flash still on, and the frame it started: taken off by the clock, whatever the player is doing by then */
static Uint8 mod_fz_white[6] ;
static Sint32 mod_fz_white_t0[6] ;

void mod_fz_set( PLAYER_WORK *pl_w, int kind, int len )
{
	mod_fz_kind[pl_w->work_no] = kind ;
	mod_fz_t0[pl_w->work_no] = Sys->game_timer0 ;
	mod_fz_len[pl_w->work_no] = len ;
	if( kind == FZ_ROLL || kind == FZ_UP || kind == FZ_AIR ){
		pl_color_set( pl_w, 8 ) ;	/* the white flash */
		mod_fz_white[pl_w->work_no] = 1 ;
		mod_fz_white_t0[pl_w->work_no] = Sys->game_timer0 ;
	}
}

/* each frame of each player (pl_main.c): the colours back 4 frames after the white flash. A recovery that lands or is
   cut off first, or a clock that steps past the 4th frame, left the player white */
void mod_fz_white_end( PLAYER_WORK *pl_w )
{
	int n = pl_w->work_no ;
	if( !mod_fz_white[n] ) return ;
	if( ( Uint32 )( Sys->game_timer0 - mod_fz_white_t0[n] ) < 4 ) return ;
	mod_fz_white[n] = 0 ;
	pl_color_set( pl_w, 1 ) ;
}

/* each frame of a get-up (pl_main.c's act_get_up): 1 when it was done here, not by the get-up itself */
int mod_fz_get_up( PLAYER_WORK *pl_w )
{
	int n = pl_w->work_no ;
	Sint32 t = Sys->game_timer0 - mod_fz_t0[n] ;
	Uint16 sw = pl_w->pl_sw_new ;

	switch( mod_fz_kind[n] ){
	case FZ_ROLL :	/* 21 frames, all invincible, then standing */
	case FZ_RISE :	/* 15 */
		pl_w->catch_ng_timer = 2 ;
		if( t < mod_fz_len[n] ) return 0 ;
		if( mod_fz_kind[n] == FZ_ROLL ) pl_color_set( pl_w, 1 ) ;
		mod_fz_kind[n] = 0 ;
		pl_w->spd.x = 0.0f ;
		pl_w->pl_stance = STANCE_STAND ;
		pl_stand_ret( pl_w ) ;
		return 1 ;
	case FZ_LAY :	/* 34 frames down; then a way recovers, down lies on up to 31 more, and anything else gets up */
		pl_w->catch_ng_timer = 2 ;
		pl_w->pl_stance = STANCE_DOWN ;
		if( t < 34 ) return 1 ;
		if( sw & ( KEY_FORWARD | KEY_BACK | KEY_UP ) ){
			mod_fz_kind[n] = 0 ;
			pl_w->ukemi_flag = MOD_UKEMI_STICK ;
			pl_act_set( pl_w, N_GET_UP ) ;
			return 1 ;
		}
		if( sw & KEY_DOWN && t < 34 + 31 ) return 1 ;
		pl_w->ukemi_flag = -1 ;
		pl_w->jump_dir = -1 ;
		pl_act_set( pl_w, N_GET_UP ) ;
		mod_fz_set( pl_w, FZ_RISE, 15 ) ;
		return 1 ;
	}
	return 0 ;
}

/* each frame of an air recovery (pl_main.c's act_air_recover): 1 while FighterZ's takes away the player's moves */
int mod_fz_air( PLAYER_WORK *pl_w )
{
	int n = pl_w->work_no ;
	Sint32 t = Sys->game_timer0 - mod_fz_t0[n] ;

	if( mod_fz_kind[n] != FZ_UP && mod_fz_kind[n] != FZ_AIR ) return 0 ;
	if( mod_fz_kind[n] == FZ_AIR && t == 0 && ( pl_w->cpu_flag || ( pl_w->pl_sw_new & KEY_LEVER ) ) ){
		/* FighterZ's: the stick sends it that way; with no direction it keeps flying the way it was knocked */
		Uint16 sw = pl_w->pl_sw_new ;
		Float fwd = pl_w->pl_dir ? 1.0f : -1.0f ;
		pl_w->acc.x = 0.0f ;
		pl_w->acc.y = -1.4732143f ;
		pl_w->spd.x = sw & KEY_FORWARD ? fwd * 6.0f : sw & KEY_BACK ? -fwd * 6.0f : 0.0f ;
		pl_w->spd.y = sw & KEY_UP ? DOT_Y( 10.0f ) : sw & KEY_DOWN ? DOT_Y( -2.0f ) : DOT_Y( 6.0f ) ;
	}
	pl_w->catch_ng_timer = 2 ;	/* invincible */
	if( t < mod_fz_len[n] ) return 1 ;
	mod_fz_kind[n] = 0 ;
	pl_color_set( pl_w, 1 ) ;
	pl_w->nml_catch_ng_timer = 8 ;	/* no throw for 8 frames more */
	return 0 ;
}

/*==============================================================*/
static Uint8 sjump_ukemi_ck( PLAYER_WORK *pl_w )
{
	if( pl_w->ukemi_flag > 0 ){
#ifdef TARGET_DC	/* the training's dummy recovers by itself */
		if( Sys->dummy_air_recover ){
			pl_w->ukemi_flag = -1 ;
			pl_w->atck_level = 1 ;
			return 0 ;
		}
#endif
		if( heavy_tech_ck( pl_w ) ){	/* mediums mod: F1's RECOVERY */
			pl_w->ukemi_flag = MOD_UKEMI_STICK ;
			return 0 ;
		}
		if( !com_nml_ck( pl_w, com_ukemi, &pl_w->sjump_w ) ) return 0 ;
		pl_w->ukemi_flag = -1 ;
		com_sw_set( pl_w, &pl_w->sjump_w ) ;
	}
	memset( &pl_w->sjump_w, 0, sizeof( COM_WORK ) ) ;
	return 0 ;
}

/****************************************************************/
Uint8 pl_sjump_set( PLAYER_WORK *pl_w )
{
	COM_WORK *cw = &pl_w->sjump_w ;
	HIT_DATA *hd ;
	PLAYER_WORK *em ;

	if( cw->ok_flag != 2 ){
		if( ( Sint8 )( pl_w->cg_atck_flag & CG_ATCK_ALL ) >= 0 ) return 0 ;
		if( !pl_w->hit_flag ) return 0 ;
		if( pl_w->hit_flag & HR_GUARD ) return 0 ;
		if( !( pl_w->pl_sw_new & KEY_UP ) ) return 0 ;
		if( 1 ) hd = &pl_w->hit_data_tbl[pl_w->atck_no & ATCK_NO_MASK] ;
		else hd = &pl_w->hit_data_tbl[pl_w->atck_no & ATCK_NO_MASK] ;
		if( !( hd->hit_flag & BLACK_COMBO ) ){
			if( hd->power <= 10 ) return 0 ;
			if( ( ( ( Uint8 )hd->vector + 3 ) & 31 ) > 5 ) return 0 ;
			em = pl_w->em_w ;
			if( em->chain_no ) em = pl_w->target_w ;
			if( em->pl_stance != STANCE_AIR ) return 0 ;
		}
	}
	if( vs_sys_work.vs_st < VS_FIGHT ) return 0 ;
	if( pl_w->pl_stance == STANCE_AIR ) return 0 ;
	if( pl_w->cg_atck_flag & CG_ATCK_ALL ){
		if( ( pl_w->cg_atck_flag & CG_ATCK_ALL ) != CG_ATCK_ON ) return 0 ;
		if( !pl_w->hit_flag || ( pl_w->hit_flag & HR_GUARD ) ) return 0 ;
	}
	if( pl_w->target_w->fly_screen_flag ) return 0 ;
	cw->ok_flag = 0 ;
	return pl_act_set( pl_w, N_SJUMP ) ;
}

/****************************************************************/
Uint8 pl_v_combi_ck( PLAYER_WORK *pl_w )
{
	Uint16 sw ;
	PLAYER_WORK *mw ;
	int lvl ;
	int i, n ;
	Uint8 bit ;

	if( pl_w->cpu_flag && pl_w->cpu_sp_flag && pl_w->cpu_sp_no == 126 ){
	} else if( !sw_on_ck( pl_w, 0x0090, &sw ) ) return 0 ;
	if( !sp_ok_ck( pl_w ) ) return 0 ;
	if( pl_w->pl_stance == STANCE_AIR ) return 0 ;
	if( vs_sys_work.vs_st >= VS_END_WAIT ) return 0 ;
	if( vs_sys_work.be_cnt[pl_w->pl_no] > 1 ) return 0 ;
	if( !( lvl = *pl_w->gauge_level ) ) return 0 ;
	if( pl_w->team_ng_timer ) return 0 ;
	if( lvl > 3 ) lvl = 3 ;
	n = 1 ;
	bit = 1 << pl_w->work_no / 2 ;
	i = 1 ;
	while( i < 3 && n < lvl ){
		mw = vs_sys_w->team_w[pl_w->pl_no][i] ;
		if( mw->vital_new > 0 && !mw->vital_red_wait ){
			n ++ ;
			bit |= 1 << mw->work_no / 2 ;
		}
		i ++ ;
	}
	pl_w->v_combi_cnt = n ;
	pl_w->hyper_team_bit = bit ;
	pl_w->change_req = 4 ;
	return 1 ;
}

/* a partner called in: 1 and 2 tag partner 1 or 2 in, 3 and 4 call them as an assist */
/*==============================================================*/
static int partner_ck( PLAYER_WORK *pl_w, Uint8 no )
{
	Uint8 idx = no ;
	Sint8 *cnt ;
	Uint16 sw ;
	Uint8 flag ;

	if( no == 1 ){
		cnt = &pl_w->change_timer[0] ;
		sw = 0x0080 ;
	} else if( no == 2 ){
		cnt = &pl_w->change_timer[1] ;
		sw = 0x0010 ;
	} else {
		if( no == 3 ){
			cnt = &pl_w->assist_timer[0] ;
			sw = 0x0080 ;
			idx -= 2 ;
		} else {
			cnt = &pl_w->assist_timer[1] ;
			sw = 0x0010 ;
			idx -= 2 ;
		}
	}
	if( pl_w->cpu_flag ) goto cpu ;
	if( !*cnt ){
		if( no < 3 ){
			if( ( pl_w->pl_now_lvbt & sw ) && !( pl_w->pl_sw_new & ( KEY_FORWARD | KEY_BACK ) ) ) *cnt = 16 ;
		} else {
			if( pl_w->pl_now_lvbt & sw ) *cnt = 16 ;
		}
		return 0 ;
	}
	else {
		if( -- *cnt ){
			if( pl_w->pl_new_lvbt & sw ) return 0 ;
			goto cpu ;
		}
		return 0 ;
	}
cpu :
#ifdef TARGET_DC
	if( pl_w->routine_1 != 0 ) return 0 ;
#else
	if( pl_w->routine_1 ) return 0 ;
#endif
	if( no <= 2 ){
		if( pl_w->pl_stance == STANCE_DOWN || pl_w->pl_stance == STANCE_AIR ) return 0 ;
	} else {
		if( pl_w->pl_stance == STANCE_DOWN || pl_w->pl_stance == STANCE_AIR && SJ_PHYS( pl_w ) ) return 0 ;
		if( pl_w->act_st == N_NML_ATCK && pl_w->atck_type == 2 && !( pl_w->sjump_flag & SJ_NORMAL ) ) return 0 ;
	}
#ifndef TARGET_DC
	if( 0 ) flag = 0 ;	/* left out of the build */
#endif
	flag = vs_sys_w->team_w[pl_w->pl_no ^ 1][0]->assist_dm_cnt ;
	flag |= vs_sys_w->team_w[pl_w->pl_no ^ 1][1]->assist_dm_cnt ;
	flag |= vs_sys_w->team_w[pl_w->pl_no ^ 1][2]->assist_dm_cnt ;
#ifdef TARGET_DC	/* the home rules: no partners, or partners at any time */
	if( !Sys->partner_free && flag ) return 0 ;
	if( vs_sys_work.vs_st >= VS_END_WAIT ) return 0 ;
	if( Sys->partner_ng ) goto ng ;
	if( !Sys->partner_free ){
		if( vs_sys_work.be_cnt[pl_w->pl_no] > 1 ) return 0 ;
	}
#else
	if( flag ) return 0 ;
	if( vs_sys_work.vs_st >= VS_END_WAIT ) return 0 ;
	if( vs_sys_work.be_cnt[pl_w->pl_no] > 1 ) return 0 ;
#endif
	if( 0 ) goto ng ;
	if( pl_w->team_ng_timer ) return 0 ;
	if( vs_sys_w->team_w[pl_w->pl_no][idx]->be_flag ) return 0 ;
	if( vs_sys_w->team_w[pl_w->pl_no][idx]->vital_red_wait ) return 0 ;
	if( !sp_ok_ck( pl_w ) ) return 0 ;
	else if( !vs_sys_w->team_w[pl_w->pl_no][idx]->vital_new ){
		no = ( ( no - 1 ) ^ 1 ) + 1 ;
		idx = ( ( idx - 1 ) ^ 1 ) + 1 ;
		if( vs_sys_w->team_w[pl_w->pl_no][idx]->be_flag ) return 0 ;
		if( vs_sys_w->team_w[pl_w->pl_no][idx]->vital_red_wait ) return 0 ;
		if( !vs_sys_w->team_w[pl_w->pl_no][idx]->vital_new ) goto ng ;
	}
	if( no < 3 ){
		pl_w->partner_no = idx ;
		act_st_set( pl_w, N_CHANGE ) ;
		pl_w->routine_2 = pl_w->routine_3 = 0 ;
		if( pl_w->pl_stance != STANCE_AIR ) pl_w->change_type = 0 ;
		else pl_w->change_type = 1 ;
	} else {
		pl_w->partner_no = idx ;
		pl_w->delay_change_flag = -1 ;
	}
	*cnt = 0 ;
	return 1 ;
ng:
	return 0 ;
}

/****************************************************************/
Uint8 pl_change_ck( PLAYER_WORK *pl_w )
{
	Uint16 sw ;
	Uint8 no ;

	if( pl_w->pl_stance == STANCE_AIR || pl_w->pl_stance == STANCE_DOWN ) return 0 ;
	if( vs_sys_w->vs_st >= VS_END_WAIT ) return 0 ;
	if( vs_sys_w->be_cnt[pl_w->pl_no] > 1 ) return 0 ;
	if( pl_w->team_ng_timer ) return 0 ;
	if( pl_w->cpu_flag ){
		if( !pl_w->cpu_sp_flag ) return 0 ;
		if( pl_w->cpu_sp_no != 122 ) return 0 ;
		no = cpu_partner_sel( pl_w ) ;
	} else {
#ifdef TARGET_DC	/* the training's dummy, set to change partners when its vital is low */
		if( Sys->no_ko_flag && training_work.side > 0 && !( training_work.side & 1 << pl_w->pl_no ) && Sys->dummy_change ){
			if( pl_w->vital_new > 20 ) return 0 ;
			no = ( Rnd() & 1 ) + 1 ;
		} else
#endif
		{
			no = 1 ;
			/* mediums mod: F1's LP+LK MOVES leaves LP+LK to moves: MP+MK brings partner 1, HP+HK partner 2 */
			if( MOD_SW_LPLK_ON( pl_w->pl_no ) ? !sw_now_ck( pl_w, KEY_MEDIUM, &sw, 0 )
					: !sw_now_ck( pl_w, 0x0240, &sw, 0 ) || ( pl_w->pl_now_lvbt & KEY_MEDIUM ) ){	/* mediums mod: real lights only */
				no = 2 ;	/* mediums mod: MP+MK as well as HP+HK */
				if( !sw_now_ck( pl_w, 0x0120, &sw, 0 ) && ( MOD_SW_LPLK_ON( pl_w->pl_no ) || !sw_now_ck( pl_w, KEY_MEDIUM, &sw, 0 ) ) ) return 0 ;
			}
		}
	}
	if( !sp_ok_ck( pl_w ) ) return 0 ;
	if( vs_sys_w->team_w[pl_w->pl_no][no]->vital_red_wait ) return 0 ;
	if( !vs_sys_w->team_w[pl_w->pl_no][no]->vital_new ){
		no ^= 3 ;
		if( vs_sys_w->team_w[pl_w->pl_no][no]->vital_red_wait ) return 0 ;
		if( !vs_sys_w->team_w[pl_w->pl_no][no]->vital_new ) return 0 ;
	}
	pl_w->partner_no = no ;
	act_st_set( pl_w, N_CHANGE ) ;
	pl_w->routine_2 = pl_w->routine_3 = 0 ;
	pl_w->change_type = 0 ;
	return 1 ;
}

/****************************************************************/
Uint8 pl_assist_ck( PLAYER_WORK *pl_w )
{
	Uint8 no ;

	if( pl_w->cpu_flag ){
		if( pl_w->cpu_sp_flag && pl_w->cpu_sp_no == 123 ){
			no = cpu_partner_sel( pl_w ) ;
			if( partner_ck( pl_w, no + 2 ) ) return 1 ;
		}
		return 0 ;
	}
	if( partner_ck( pl_w, 3 ) || partner_ck( pl_w, 4 ) ) return 1 ;
	return 0 ;
}

extern Uint8 mod_team_size[2] ;	/* mediums mod: mod_team.c */
extern void pl_hyper_scr_flash( PLAYER_WORK *pl_w ) ;
extern void clash_ef_set( VEC3 *pos, int dir ) ;

/* the variable counter: back, down-back, down and both assist buttons while guarding */
static Uint16 com_vcounter[] = { 3, COM_GROUND | COM_CUT, 0x007d, 0, KEY_BACK, KEY_DOWN | KEY_BACK, KEY_DOWN, KEY_ASSIST } ;

/*==============================================================*/
static int vcounter_ck( PLAYER_WORK *pl_w, int no )
{
	Uint8 tm ;

	if( pl_w->act_st != N_GUARD ) return 0 ;
	if( vs_sys_work.vs_st >= VS_END_WAIT ) return 0 ;
	if( vs_sys_work.team_w[pl_w->pl_no][no]->vital_red_wait ) return 0 ;
	if( vs_sys_work.be_cnt[pl_w->pl_no] != 1 ) return 0 ;
	if( !com_nml_ck( pl_w, com_vcounter, &pl_w->vcounter_w ) ){
		/* mediums mod: F1's EASY CROSSOVER, forward and an assist (its button, newly pressed, picks the partner) */
		if( pl_w->cpu_flag || !mod_ultimate( MOD_EASY_CROSS ) ) return 0 ;
		if( !( pl_w->pl_sw_new & KEY_FORWARD ) || !( pl_w->pl_sw_new & ~pl_w->pl_sw_old & KEY_ASSIST ) ) return 0 ;
		pl_w->vcounter_w.sw = pl_w->pl_sw_new & ~pl_w->pl_sw_old & KEY_ASSIST ;
	}
	if( !*pl_w->gauge_level ) return 0 ;
	if( !pl_w->guard_timer ) return 0 ;
	/* mediums mod: a character alone (TEAM SIZE 1) does its own counter move from the guard */
	if( mod_team_size[pl_w->pl_no] == 1 ){
		VEC3 pos ;

		*( VEC2 * )&pos = pl_w->guard_pos ;
		pos.z = pl_w->pos.z ;
		clash_ef_set( &pos, pl_w->disp_dir ) ;	/* the spark and sound a partner's counter has */
		pl_se_req( pl_w, 63 ) ;
		pl_w->hit_stop = 0 ;
		pl_w->routine_1 = PL_NORM ;
		pl_w->routine_2 = pl_w->routine_3 = 0 ;
		pl_w->pl_stance = STANCE_STAND ;
		pl_w->pos.y = pl_w->ground_y ;
		pl_w->spd.x = 0.0f ;
		pl_w->acc.x = 0.0f ;
		/* a hop where it stands, as long as a partner takes to arrive: the flash holds until it lands, */
		/* and the counter move starts there (act_change_zero) */
		pl_w->spd.y = DOT_Y( 7.5f ) ;
		pl_w->acc.y = -DOT_Y( 0.75f ) ;
		pl_dir_set( pl_w ) ;
		act_st_set( pl_w, N_CHANGE ) ;
		pl_w->change_type = 5 ;
		pl_w->team_type = 3 ;		/* safe while it starts, as the partner's is */
		pl_w->stop_move_flag = 255 ;
		pl_w->stop_move_timer = 16 ;
		pl_hyper_scr_flash( pl_w ) ;	/* the pause, and the bar it costs */
		score_add( pl_w, 0, 0x00700000 ) ;
		return 1 ;
	}
	if( pl_w->cpu_flag ) tm = cpu_partner_sel( pl_w ) ;
	else if( pl_w->vcounter_w.sw & 0x0080 ) tm = 1 ;
	else tm = 2 ;
	if( !vs_sys_work.team_w[pl_w->pl_no][tm]->vital_new ){
		tm ^= 3 ;
		if( vs_sys_work.team_w[pl_w->pl_no][tm]->vital_red_wait ) return 0 ;
		if( !vs_sys_work.team_w[pl_w->pl_no][tm]->vital_new ) return 0 ;
	}
	pl_w->hit_stop = 0 ;
	pl_w->partner_no = tm ;
	pl_w->change_type = 4 ;
	pl_w->routine_1 = PL_NORM ;
	pl_w->routine_2 = pl_w->routine_3 = 0 ;
	act_st_set( pl_w, N_CHANGE ) ;
	score_add( pl_w, 0, 0x00700000 ) ;
	return 1 ;
}

/****************************************************************/
Uint8 pl_vcounter_ck( PLAYER_WORK *pl_w )
{
	if( vcounter_ck( pl_w, 1 ) ) return 1 ;
	return 0 ;
}

/* the snapback: down, down-forward, forward and an assist button */
static Uint16 com_snapback[] = { 3, COM_GROUND, 0x007c, 0, KEY_DOWN, KEY_DOWN | KEY_FORWARD, KEY_FORWARD, KEY_ASSIST } ;

/****************************************************************/
int pl_snapback_ck( PLAYER_WORK *pl_w )
{
	Uint8 no ;

	if( !com_nml_ck( pl_w, com_snapback, &pl_w->snapback_w ) ) return 0 ;
	if( pl_w->pl_stance != STANCE_STAND && pl_w->pl_stance != STANCE_CROUCH ) return 0 ;
	if( pl_w->cpu_flag ) no = cpu_snapback_sel( pl_w ) ;
	else if( pl_w->snapback_w.sw & 0x0080 ) no = 1 ;
	else no = 2 ;
	pl_w->atck_level = no ;
	return 1 ;
}

/****************************************************************/
Uint8 pl_chouhatsu_ck( PLAYER_WORK *pl_w, Uint8 no )
{
	if( vs_sys_work.vs_st >= VS_END_WAIT ){ }
	if( pl_w->cpu_flag ){
		if( !pl_w->cpu_sp_flag || pl_w->cpu_sp_flag && pl_w->cpu_sp_no != no ) return 0 ;
	} else {
#ifdef TARGET_DC	/* start alone is the pause: the taunt is start and light kick */
		if( !( pl_w->pl_new_lvbt & KEY_LK ) && !mod_switch( pl_w->pl_no, MOD_SW_TAUNT ) ) return 0 ;	/* mediums mod: or the coin button alone */
#endif
		if( !( pl_w->pl_now_lvbt & KEY_START ) ) return 0 ;
	}
	if( pl_w->pl_stance != STANCE_STAND && pl_w->pl_stance != STANCE_CROUCH ){
		if( pl_w->pl_type != PL_DAN ) return 0 ;
		if( pl_w->pl_stance != STANCE_AIR || pl_w->spd.y < 0.0f ) return 0 ;
		if( !sp_ok_ck( pl_w ) ) return 0 ;
	} else {
		if( !sp_ok_ck( pl_w ) ) return 0 ;
		pl_w->pos.y = pl_w->ground_y ;
		if( pl_w->pl_type != PL_SERVBOT ) pl_w->pl_stance = STANCE_STAND ;
	}
	return 1 ;
}

/****************************************************************/
/*			Motion commands: the stick's steps in time, then	*/
/*			the buttons											*/
/****************************************************************/
Uint8 com_nml_ck( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw )
{
	static Uint8 ( *com_nml_jmp[] )( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw ) = {
		com_nml_start, com_nml_lever, com_nml_sw, com_nml_sw_all, com_nml_04,
	} ;

	if( pl_w->cpu_flag ){
		if( pl_w->cpu_sp_flag && pl_w->cpu_sp_no == COM_NO( com ) ) return com_ok( pl_w, com, cw, 0 ) ;
		return 0 ;
	}
	return com_nml_jmp[cw->step]( pl_w, com, cw ) ;
}

/*==============================================================*/
static Uint8 com_nml_start( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw )
{
	cw->cnt = 0 ;
	if( ( pl_w->pl_sw_new & KEY_LEVER ) == com[4] ){
		com_timer_set( pl_w, cw ) ;
		cw->step = 1 ;
		cw->cnt = 1 ;
	}
	return 0 ;
}

/*==============================================================*/
static Uint8 com_nml_lever( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw )
{
	if( -- cw->timer <= 0 ) return cw->step = 0 ;
	if( ( pl_w->pl_sw_new & KEY_LEVER ) == com[cw->cnt + 4] ){
		com_timer_set( pl_w, cw ) ;
		if( ++ cw->cnt == com[0] ){
			if( com[1] & COM_NO_SW ) return com_ok( pl_w, com, cw, pl_w->pl_sw_new ) ;
			cw->step = 2 ;
			cw->timer = 15 + COM_TIME_ADD( pl_w ) ;
			return com_nml_sw( pl_w, com, cw ) ;
		}
	}
	return 0 ;
}

/*==============================================================*/
static Uint8 com_nml_sw( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw )
{
	Uint16 sw ;

	if( -- cw->timer <= 0 ) return cw->step = 0 ;
	sw = ( ( pl_w->pl_sw_new ^ pl_w->pl_sw_old ) | pl_w->pl_sw_now ) & com[cw->cnt + 4] ;	/* mediums mod: | pl_sw_now, for a medium while its light is held */
	if( !sw && com[cw->cnt + 4] == ( KEY_HP | KEY_LK ) && ( pl_w->pl_sw_now & KEY_MP ) ){	/* mediums mod: MP just before LK */
		cw->step ++ ;
		return 0 ;
	}
	if( !sw ) return 0 ;
	else {
		if( ( com[1] & COM_ALL_SW ) == COM_ALL_SW ){
			if( sw == com[cw->cnt + 4] ) return com_sw_ok( pl_w, com, cw, sw ) ;
			if( med_pair_ck( ( pl_w->pl_sw_new ^ pl_w->pl_sw_old ) | pl_w->pl_sw_now, com[cw->cnt + 4] ) ) return com_sw_ok( pl_w, com, cw, com[cw->cnt + 4] ) ;	/* mediums mod */
			cw->step ++ ;
		} else if( ( com[1] & COM_SW_NOW ) == COM_SW_NOW ) return com_ok( pl_w, com, cw, sw ) ;
		else return com_sw_ok( pl_w, com, cw, sw ) ;
		return 0 ;
	}
}

/*==============================================================*/
static Uint8 com_nml_sw_all( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw )
{
	Uint16 sw ;

	cw->step = 0 ;
	if( sw_on_ck( pl_w, com[cw->cnt + 4], &sw ) ) return com_sw_ok( pl_w, com, cw, sw ) ;
	return 0 ;
}

/*==============================================================*/
static Uint8 com_nml_04( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw )
{
	return 0 ;
}

/****************************************************************/
/*			Charge commands: a direction held, then the			*/
/*			other way and the buttons							*/
/****************************************************************/
Uint8 com_tame_ck( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw )
{
	static Uint8 ( *com_tame_jmp[] )( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw ) = {
		com_tame_start, com_tame_hold, com_tame_release, com_tame_lever, com_tame_sw,
	} ;

	if( pl_w->cpu_flag ){
		if( pl_w->cpu_sp_flag && pl_w->cpu_sp_no == COM_NO( com ) ) return com_ok( pl_w, com, cw, 0 ) ;
		return 0 ;
	}
	return com_tame_jmp[cw->step]( pl_w, com, cw ) ;
}

/*==============================================================*/
static Uint8 com_tame_start( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw )
{
	if( !( pl_w->pl_sw_new & com[4] ) ) return cw->step = 0 ;
	cw->timer = com[0] ;
	cw->cnt = pl_w->pl_dir ;
	cw->step ++ ;
	return 0 ;
}

/*==============================================================*/
static Uint8 com_tame_hold( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw )
{
	if( -- cw->timer > 0 ){
		if( !( pl_w->pl_sw_new & com[4] ) ) cw->step = 0 ;
	} else {
		cw->step ++ ;
	}
	return 0 ;
}

/*==============================================================*/
static Uint8 com_tame_release( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw )
{
	if( pl_w->pl_sw_new & com[4] ) return 0 ;
	if( com[4] != 0x1000 && com[4] != 0x2000 && cw->cnt != pl_w->pl_dir ){
		return cw->step = 0 ;
	}
	cw->step ++ ;
	cw->timer = 15 + COM_TIME_ADD( pl_w ) ;
	return com_tame_lever( pl_w, com, cw ) ;
}

/*==============================================================*/
static Uint8 com_tame_lever( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw )
{
	if( -- cw->timer <= 0 ) return cw->step = 0 ;
	if( com[5] == 0x0800 ){
		if( pl_w->pl_sw_new != com[5] ) return 0 ;
	} else {
		if( !( pl_w->pl_sw_new & com[5] ) ) return 0 ;
	}
	cw->step ++ ;
	cw->timer = 15 + COM_TIME_ADD( pl_w ) ;
	return com_tame_sw( pl_w, com, cw ) ;
}

/*==============================================================*/
static Uint8 com_tame_sw( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw )
{
	if( -- cw->timer <= 0 ) return cw->step = 0 ;
	if( pl_w->pl_sw_new & com[6] ) return com_ok( pl_w, com, cw, pl_w->pl_sw_new & com[6] ) ;
	return 0 ;
}

/****************************************************************/
/*			Mashing commands: a button pressed com[0] times,	*/
/*			each within com[1] frames							*/
/****************************************************************/
Uint8 com_renda_ck( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw )
{
	static Uint8 ( *com_renda_jmp[] )( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw ) = {
		com_renda_start, com_renda_count, com_renda_end,
	} ;

	if( pl_w->cpu_flag ){
		if( pl_w->cpu_sp_flag && pl_w->cpu_sp_no == COM_NO( com ) ) return com_ok( pl_w, com, cw, 0 ) ;
		return 0 ;
	}
	return com_renda_jmp[cw->step]( pl_w, com, cw ) ;
}

/*==============================================================*/
static Uint8 com_renda_start( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw )
{
	if( !( pl_w->pl_sw_now & com[4] ) ) return cw->step = 0 ;
	cw->sw = pl_w->pl_sw_now & com[4] ;
	cw->cnt = 1 ;
	cw->step ++ ;
	cw->timer = EASY_INPUTS( pl_w ) ? EASY_MASH_TIME : com[1] ;
	if( com[0] == cw->cnt ){
		cw->step = 2 ;
		cw->timer = 14 + COM_TIME_ADD( pl_w ) ;
		return com_renda_end( pl_w, com, cw ) ;
	}
	return 0 ;
}

/*==============================================================*/
static Uint8 com_renda_count( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw )
{
	if( -- cw->timer <= 0 ) return cw->step = 0 ;
	if( !( pl_w->pl_sw_now & com[4] ) ) return 0 ;
	if( ( pl_w->pl_sw_now & com[4] ) != cw->sw ) return 0 ;
	cw->cnt ++ ;
	cw->timer = EASY_INPUTS( pl_w ) ? EASY_MASH_TIME : com[1] ;
	if( com[0] == cw->cnt || ( EASY_INPUTS( pl_w ) && cw->cnt >= EASY_MASH ) ){
		cw->step = 2 ;
		cw->timer = 14 + COM_TIME_ADD( pl_w ) ;
		return com_renda_end( pl_w, com, cw ) ;
	}
	return 0 ;
}

/*==============================================================*/
static Uint8 com_renda_end( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw )
{
	if( -- cw->timer <= 0 ) return cw->step = 0 ;
	if( ( pl_w->pl_sw_now & com[4] ) == cw->sw ) return 1 ;
	return 0 ;
}

/****************************************************************/
/*			Turns of the stick: com[0] quarter turns either		*/
/*			way, then the buttons as for a motion				*/
/****************************************************************/
Uint8 com_rot_ck( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw )
{
	static Uint8 ( *com_rot_jmp[] )( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw ) = {
		com_rot_start, com_rot_dir, com_rot_turn, com_nml_sw, com_nml_sw_all, com_nml_04,
	} ;

	if( pl_w->cpu_flag ){
		if( pl_w->cpu_sp_flag && pl_w->cpu_sp_no == COM_NO( com ) ) return com_ok( pl_w, com, cw, 0 ) ;
		return 0 ;
	}
	return com_rot_jmp[cw->step]( pl_w, com, cw ) ;
}

/* the stick's four ways in turning order: up, forward, down, back */
static Uint8 rot_tbl[4] = { 0x08, 0x02, 0x04, 0x01 } ;

/*==============================================================*/
static Uint8 com_rot_start( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw )
{
	Uint16 lever ;
	Uint8 dir ;

	lever = pl_w->pl_sw_new & KEY_LEVER ;
	if( !lever ) return cw->step = 0 ;
	if( lever != KEY_UP && lever != KEY_DOWN && lever != KEY_FORWARD && lever != KEY_BACK ) return cw->step = 0 ;
	if( lever == KEY_UP ) dir = 0 ;
	if( lever == KEY_FORWARD ) dir = 1 ;
	if( lever == KEY_DOWN ) dir = 2 ;
	if( lever == KEY_BACK ) dir = 3 ;
	cw->step ++ ;
	cw->cnt = com[0] - 1 ;
	cw->rot_dir = dir ;
	com_timer_set( pl_w, cw ) ;
	return 0 ;
}

/*==============================================================*/
static Uint8 com_rot_dir( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw )
{
	Uint16 lever ;

	if( -- cw->timer <= 0 ) return cw->step = 0 ;
	if( !( lever = ( pl_w->pl_sw_new & KEY_LEVER ) >> 10 ) ) return 0 ;
	if( lever == rot_tbl[( cw->rot_dir + 1 ) & 3] ) cw->dir = 1 ;
	else if( lever == rot_tbl[( cw->rot_dir - 1 ) & 3] ) cw->dir = -1 ;
	else return 0 ;
	cw->step ++ ;
	cw->cnt -- ;
	cw->rot_dir = ( cw->rot_dir + cw->dir ) & 3 ;
	com_timer_set( pl_w, cw ) ;
	return 0 ;
}

/*==============================================================*/
static Uint8 com_rot_turn( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw )
{
	Uint16 lever ;

	if( -- cw->timer <= 0 ) return cw->step = 0 ;
	if( !( lever = ( pl_w->pl_sw_new & KEY_LEVER ) >> 10 ) ) return 0 ;
	if( lever != rot_tbl[( cw->rot_dir + cw->dir ) & 3] ) return 0 ;
	if( !-- cw->cnt ){
		pl_w->sjump_w.step = 0 ;
		cw->step ++ ;
		cw->timer = 15 + COM_TIME_ADD( pl_w ) ;
		cw->cnt = 0 ;
		return com_nml_sw( pl_w, com, cw ) ;
	}
	cw->rot_dir = ( cw->rot_dir + cw->dir ) & 3 ;
	com_timer_set( pl_w, cw ) ;
	return 0 ;
}

/****************************************************************/
/*			Button sequences: com[0] presses of stick and		*/
/*			buttons, in order, then the buttons					*/
/****************************************************************/
Uint8 com_seq_ck( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw )
{
	static Uint8 ( *com_seq_jmp[] )( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw ) = {
		com_seq_start, com_seq_next, com_seq_sw, com_nml_sw_all, com_nml_04,
	} ;

	if( pl_w->cpu_flag ){
		if( pl_w->cpu_sp_flag && pl_w->cpu_sp_no == COM_NO( com ) ) return com_ok( pl_w, com, cw, 0 ) ;
		return 0 ;
	}
	return com_seq_jmp[cw->step]( pl_w, com, cw ) ;
}

/*==============================================================*/
static Uint8 com_seq_start( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw )
{
	cw->cnt = 0 ;
	if( ( pl_w->pl_sw_now & ( KEY_LEVER | KEY_ATCK ) ) == com[4] ){
		com_timer_set( pl_w, cw ) ;
		if( EASY_INPUTS( pl_w ) ) cw->timer = EASY_SEQ_TIME ;	/* mediums mod */
		cw->step = 1 ;
		cw->cnt = 1 ;
	}
	return 0 ;
}

/*==============================================================*/
static Uint8 com_seq_next( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw )
{
	if( -- cw->timer <= 0 ) return cw->step = 0 ;
	if( ( pl_w->pl_sw_now & ( KEY_LEVER | KEY_ATCK ) ) == com[cw->cnt + 4] ){
		com_timer_set( pl_w, cw ) ;
		if( EASY_INPUTS( pl_w ) ) cw->timer = EASY_SEQ_TIME ;	/* mediums mod */
		if( ++ cw->cnt == com[0] ){
			cw->step = 2 ;
			cw->timer = EASY_INPUTS( pl_w ) ? EASY_SEQ_TIME : 15 + COM_TIME_ADD( pl_w ) ;
		}
	}
	return 0 ;
}

/*==============================================================*/
static Uint8 com_seq_sw( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw )
{
	Uint16 sw ;

	if( -- cw->timer <= 0 ) return cw->step = 0 ;
	sw = pl_w->pl_sw_now & com[cw->cnt + 4] & ( KEY_LEVER | KEY_ATCK ) ;
	if( !sw ) return 0 ;
	else {
		if( ( com[1] & COM_ALL_SW ) == COM_ALL_SW ){
			if( sw == com[cw->cnt + 4] ) return com_sw_ok( pl_w, com, cw, sw ) ;
			if( med_pair_ck( pl_w->pl_sw_now, com[cw->cnt + 4] ) ) return com_sw_ok( pl_w, com, cw, com[cw->cnt + 4] ) ;	/* mediums mod */
			cw->step ++ ;
		} else if( ( com[1] & COM_SW_NOW ) == COM_SW_NOW ) return com_ok( pl_w, com, cw, sw ) ;
		else return com_sw_ok( pl_w, com, cw, sw ) ;
		return 0 ;
	}
}

/****************************************************************/
/*			A button held and let go							*/
/****************************************************************/
Uint8 com_hold_ck( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw )
{
	static Uint8 ( *com_hold_jmp[] )( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw, Uint16 sw ) = {
		com_hold_start, com_hold_wait, com_hold_release, com_hold_retry,
	} ;

	if( pl_w->cpu_flag ){
		if( pl_w->cpu_sp_flag && pl_w->cpu_sp_no == COM_NO( com ) ) pl_w->cpu_hold_sw = ~com[4] ;
		return com_hold_jmp[cw->step]( pl_w, com, cw, pl_w->cpu_hold_sw ) ;
	}
	return com_hold_jmp[cw->step]( pl_w, com, cw, pl_w->pl_sw_new ) ;
}

/*==============================================================*/
static Uint8 com_hold_start( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw, Uint16 sw )
{
	if( !( com[4] & sw ) ) return cw->step = 0 ;
	cw->timer = com[0] ;
	cw->step ++ ;
	return 0 ;
}

/*==============================================================*/
static Uint8 com_hold_wait( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw, Uint16 sw )
{
	if( -- cw->timer > 0 ){
		if( !( com[4] & sw ) ) cw->step = 0 ;
		return 0 ;
	}
	cw->step ++ ;
	return 0 ;
}

/*==============================================================*/
static Uint8 com_hold_release( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw, Uint16 sw )
{
	Uint16 now ;

	if( ( now = com[4] & sw ) != 0 ) return 0 ;
	if( com_ok( pl_w, com, cw, now ) ){
		cw->step = 0 ;
		return 1 ;
	} else {
		cw->step ++ ;
		cw->timer = 10 ;
	}
	return 0 ;
}

/*==============================================================*/
static Uint8 com_hold_retry( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw, Uint16 sw )
{
	if( !-- cw->timer ) return cw->step = 0 ;
	if( !com_ok( pl_w, com, cw, sw ) ) return 0 ;
	cw->step = 0 ;
	return 1 ;
}

/*==============================================================*/
/*			The buttons that finish a command: a punch or		*/
/*			kick pair needs time left on the clock				*/
/*==============================================================*/
static Uint8 com_sw_ok( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw, Uint16 sw )
{
	if( sw & KEY_HEAVY ){
		if( cw->timer - COM_TIME_ADD( pl_w ) - 4 >= 0 ) return com_ok( pl_w, com, cw, sw ) ;
		if( !( com[1] & ( COM_ALL_SW | 0x0600 ) ) ) sw &= ~KEY_HEAVY ;
	}
	if( ( sw & ( KEY_LIGHT | KEY_ASSIST ) ) && cw->timer - COM_TIME_ADD( pl_w ) - 2 >= 0 ) return com_ok( pl_w, com, cw, sw ) ;
	cw->step = 0 ;
	return 0 ;
}

/*==============================================================*/
/*			A command done: check the move may start now		*/
/*==============================================================*/
static Uint8 com_ok( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw, Uint16 sw )
{
	Uint16 attr = com[1] ;
	Uint8 stance ;

	if( !( attr & COM_FREE ) ){
		if( ( attr & COM_ATCK_NG ) && ( pl_w->cg_atck_flag & CG_ATCK_ALL ) ) return 0 ;
		if( attr & COM_CUT ){
			if( !sp_ok_cut_ck( pl_w ) ) return 0 ;
		} else if( attr & COM_HYPER ){
			if( !sp_ok_hyper_ck( pl_w ) ) return 0 ;
		} else {
			if( !sp_ok_ck( pl_w ) ) return 0 ;
		}
	}
	/* mediums mod: a hop is in the air for a command normal's cancel, whatever its stance says */
	stance = pl_w->pl_stance ;
	if( mod_cmd_cancel_ok( pl_w ) ) stance = mod_cmd_stance( pl_w ) ;
	if( ( attr & COM_AIR ) && stance != STANCE_AIR ) return 0 ;
	if( ( attr & COM_GROUND ) && stance == STANCE_AIR ) return 0 ;
	pl_w->pl_stance = stance ;
	cw->step = 0 ;
	cw->sw = sw ;
	return 1 ;
}

/* the acts a special move can't start from */
static Uint8 sp_ng_act_tbl[35] = {
	0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 0, 1, 0, 0, 0, 0, 1, 1,
	0, 0, 0, 1, 1, 1, 1, 1, 1, 0, 0,
} ;

/* the frames allowed for each step of a command, picked at random */
static Sint8 com_time_tbl[32] = {
	12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 13, 13, 13, 13,
	13, 13, 13, 13, 14, 14, 14, 14, 14, 14, 15, 15, 15, 16, 16, 17,
} ;

/****************************************************************/
Uint8 sp_ok_ck( PLAYER_WORK *pl_w )
{
	if( pl_w->sp_ng_timer ) return 0 ;
	if( pl_w->atck_ng_timer ) return 0 ;
	if( ( pl_w->act_st == N_GUARD || pl_w->act_st == N_AIR_GUARD ) && pl_w->guard_timer ) return 0 ;
	if( pl_w->cg_atck_flag & CG_ATCK_NG && !mod_cmd_cancel_ok( pl_w ) ) return 0 ;	/* mediums mod: COMMAND CANCEL */
	if( pl_w->routine_1 != PL_NORM ) return 0 ;
	if( pl_w->act_st == N_SPECIAL ) return 0 ;
	if( pl_w->act_st == N_CHANGE ) return 0 ;
	if( pl_w->target_w->fly_screen_flag ) return 0 ;
	if( ( mod_cmd_cancel_ok( pl_w ) ? mod_cmd_stance( pl_w ) : pl_w->pl_stance ) == STANCE_AIR ){	/* mediums mod */
		if( !( pl_w->pos.y > pl_w->ground_y ) ) return 0 ;
		if( !( pl_w->pos.y < scr_work.stage_top + -DOT_Y( 32.0f ) ) ) return 0 ;
	}
	if( sp_ng_act_tbl[pl_w->act_st] ) return 0 ;
	return 1 ;
}

/*==============================================================*/
/*			Sp_ok_ck without the timers: for the moves that		*/
/*			may cut into another								*/
/*==============================================================*/
static Uint8 sp_ok_cut_ck( PLAYER_WORK *pl_w )
{
	if( pl_w->routine_1 != PL_NORM ) return 0 ;
	if( pl_w->act_st == N_SPECIAL ) return 0 ;
	if( pl_w->act_st == N_CHANGE ) return 0 ;
	if( pl_w->target_w->fly_screen_flag ) return 0 ;
	if( pl_w->pl_stance == STANCE_AIR ){
		if( !( pl_w->pos.y > pl_w->ground_y ) ) return 0 ;
		if( !( pl_w->pos.y < scr_work.stage_top + -DOT_Y( 32.0f ) ) ) return 0 ;
	}
	if( sp_ng_act_tbl[pl_w->act_st] ) return 0 ;
	return 1 ;
}

/****************************************************************/
/*			Sp_ok_ck for a hyper combo: from a special move		*/
/*			only while it may still be cancelled				*/
/****************************************************************/
Uint8 sp_ok_hyper_ck( PLAYER_WORK *pl_w )
{
	if( pl_w->sp_ng_timer ) return 0 ;
	if( pl_w->atck_ng_timer ) return 0 ;
	if( ( pl_w->act_st == N_GUARD || pl_w->act_st == N_AIR_GUARD ) && pl_w->guard_timer ) return 0 ;
	if( pl_w->cg_atck_flag & CG_ATCK_NG && !mod_cmd_cancel_ok( pl_w ) ) return 0 ;	/* mediums mod: COMMAND CANCEL */
	if( pl_w->routine_1 != PL_NORM ) return 0 ;
	if( pl_w->act_st == N_SUPER ) return 0 ;
	if( pl_w->act_st == N_CHANGE ) return 0 ;
	if( pl_w->act_st == N_SPECIAL ){
		if( pl_w->cancel_timer < 0 ){
			if( ( pl_w->cg_atck_flag & CG_ATCK_ALL ) != CG_ATCK_ON ) return 0 ;
		} else if( !pl_w->cancel_timer ) return 0 ;
	}
	if( pl_w->target_w->fly_screen_flag ) return 0 ;
	if( ( mod_cmd_cancel_ok( pl_w ) ? mod_cmd_stance( pl_w ) : pl_w->pl_stance ) == STANCE_AIR ){	/* mediums mod */
		if( !( pl_w->pos.y > pl_w->ground_y ) ) return 0 ;
		if( !( pl_w->pos.y < scr_work.stage_top + -DOT_Y( 32.0f ) ) ) return 0 ;
	}
	if( sp_ng_act_tbl[pl_w->act_st] ) return 0 ;
	return 1 ;
}

/*==============================================================*/
static void com_timer_set( PLAYER_WORK *pl_w, COM_WORK *cw )
{
#ifdef TARGET_DC
	if( Sys->home_mode == HOME_NETWORK ) cw->timer = com_time_tbl[Rnd() & 31] ;
	else cw->timer = com_time_tbl[Rnd() & 31] + option_w.com_time[pl_w->pl_no] * 10 ;
#else
	cw->timer = com_time_tbl[Rnd() & 31] ;
#endif
}

/****************************************************************/
void com_sw_set( PLAYER_WORK *pl_w, COM_WORK *cw )
{
	if( pl_w->cpu_flag ){
		pl_w->atck_pk = pl_w->cpu_atck_pk ;
		pl_w->atck_level = pl_w->cpu_atck_level ;
		pl_w->atck_lever = pl_w->cpu_atck_lever ;
		return ;
	}
	if( cw->sw & 0x0240 ) pl_w->atck_level = 0 ;
	if( cw->sw & 0x0120 ) pl_w->atck_level = 1 ;
	if( cw->sw & 0x0300 ) pl_w->atck_pk = 0 ;
	if( cw->sw & 0x0060 ) pl_w->atck_pk = 1 ;
}

/*==============================================================*/
/*			Mediums mod: the pairs with a medium that stand		*/
/*			for the asked pair: L+M for two punches or two		*/
/*			kicks, and MP+LK for HP+LK. Those with a heavy		*/
/*			need nothing, as a medium has its light's bit		*/
/*==============================================================*/
static int med_pair_ck( Uint16 word, Uint16 sw )
{
	Uint16 pair ;

	if( sw == KEY_PUNCH ) pair = KEY_LP_REAL | KEY_MP ;
	else if( sw == KEY_KICK ) pair = KEY_LK_REAL | KEY_MK ;
	else if( sw == ( KEY_HP | KEY_LK ) ) pair = KEY_MP | KEY_LK_REAL ;
	else return 0 ;
	return ( word & pair ) == pair ;
}

/****************************************************************/
/*			Buttons pressed together: each of sw newly down		*/
/*			this frame or the one before						*/
/****************************************************************/
Uint8 sw_on_ck( PLAYER_WORK *pl_w, Uint16 sw, Uint16 *now )
{
	if( ( *now = ( ( pl_w->pl_old_lvbt ^ pl_w->pl_last_lvbt ) | ( pl_w->pl_new_lvbt ^ pl_w->pl_last_lvbt ) ) & sw ) == sw ) return 1 ;
	if( med_pair_ck( ( pl_w->pl_old_lvbt ^ pl_w->pl_last_lvbt ) | ( pl_w->pl_new_lvbt ^ pl_w->pl_last_lvbt ), sw ) ){ *now = sw ; return 1 ; }	/* mediums mod */
	return 0 ;
}

/****************************************************************/
Uint8 sw_now_ck( PLAYER_WORK *pl_w, Uint16 sw, Uint16 *now, Uint8 no )
{
	if( pl_w->cpu_flag ){
		if( pl_w->cpu_sp_flag && pl_w->cpu_sp_no == no ) return 1 ;
		return 0 ;
	}
	if( ( *now = pl_w->pl_now_lvbt & sw ) == sw ) return 1 ;
	if( med_pair_ck( pl_w->pl_now_lvbt, sw ) ){ *now = sw ; return 1 ; }	/* mediums mod */
	return 0 ;
}

/****************************************************************/
int lever_gacha_ck( PLAYER_WORK *pl_w )
{
	if( pl_w->team_no ) return 0 ;
	if( pl_w->cpu_flag ) return cpu_renda_ck( pl_w ) ;
	else if( pl_w->pl_now_lvbt & KEY_LEVER ) return 1 ;
	return 0 ;
}

/* mediums mod: the buttons that count for mashing. With EASY INPUTS, letting an attack button go counts as a press
   too, so each tap counts twice */
Uint16 mod_mash_sw( PLAYER_WORK *pl_w )
{
	Uint16 sw = pl_w->pl_now_lvbt ;

	if( !pl_w->cpu_flag && EASY_INPUTS( pl_w ) ) sw |= pl_w->pl_sw_old & ~pl_w->pl_sw_new & KEY_NML ;
	return sw ;
}

/****************************************************************/
int sw_renda_ck( PLAYER_WORK *pl_w )
{
	if( pl_w->team_no ) return 0 ;
	if( pl_w->cpu_flag ) return cpu_renda_ck( pl_w ) ;
	else if( mod_mash_sw( pl_w ) & KEY_NML ){	/* mediums mod: was KEY_ATCK */
		pl_w->mash_kept = 2 ;	/* counted */
		return 1 ;
	} else if( pl_w->mash_kept == 1 && !pl_w->hit_stop && EASY_INPUTS( pl_w ) ){	/* mediums mod: a press made during the hit stop */
		pl_w->mash_kept = 0 ;
		return 1 ;
	}
	return 0 ;
}

/****************************************************************/
int lever_sw_renda_ck( PLAYER_WORK *pl_w )
{
	if( pl_w->team_no ) return 0 ;
	if( pl_w->cpu_flag ) return cpu_renda_ck( pl_w ) ;
	else if( pl_w->pl_now_lvbt & ( KEY_LEVER | KEY_NML ) ) return 1 ;	/* mediums mod: was KEY_ATCK */
	return 0 ;
}

/* the computer's mashing: a chance by the game's level */
static Uint32 cpu_renda_tbl[] = {
	0x00000001, 0x00000003, 0x00000003, 0x00000007, 0x00000007, 0x0000000f, 0x0000001f, 0x0000001f,
	0x0000003f, 0x0000003f, 0x0000007f, 0x0000007f, 0x0000007f, 0x000000ff, 0x000000ff, 0x000000ff,
	0x000001ff, 0x000001ff, 0x000001ff, 0x000003ff, 0x000003ff, 0x000003ff, 0x000007ff, 0x000007ff,
	0x000007ff, 0x00000fff, 0x00000fff, 0x00000fff, 0x00001fff, 0x00001fff, 0x00003fff, 0x00003fff,
} ;

#ifdef HOST_PORT
/* a level reads the word 32 on from the last, so past level 0 it reads the data after the table: the board's words */
static const Uint32 cpu_renda_past[8] = {
#ifdef TARGET_DC
	0x00000001, 0x10101010, 0x8c05828e, 0x8c057d6c, 0x8c0583ae, 0xfa000000, 0x08080408, 0xffe40680,
#else
	0x00000001, 0x10101010, 0x0c04a006, 0x0c049ae4, 0x0c04a124, 0xfa000000, 0x08080408, 0xffe40680,
#endif
} ;
#endif

/*==============================================================*/
static int cpu_renda_ck( PLAYER_WORK *pl_w )
{
	Uint32 bit ;
	Sint8 lv ;

	if( pl_w->team_no ) return 0 ;
	if( vs_sys_w->vs_st != VS_FIGHT ) return 0 ;
	bit = 1 << ( Rnd() & 31 ) ;
	lv = Sys->cpu_renda_level ;
#ifdef HOST_PORT
	if( bit & cpu_renda_past[lv] ) return 1 ;
#else
	if( bit & cpu_renda_tbl[lv * 32] ) return 1 ;
#endif
	return 0 ;
}

/* the computer's chance out of 32, by its level, of calling the partner with less vitality */
static Uint8 cpu_partner_tbl[32] = {
	16, 16, 16, 16, 18, 18, 20, 20, 20, 20, 22, 22, 22, 24, 24, 24,
	24, 24, 24, 24, 26, 26, 26, 26, 26, 26, 28, 28, 28, 30, 30, 30,
} ;

/*==============================================================*/
static Uint8 cpu_partner_sel( PLAYER_WORK *pl_w )
{
	PLAYER_WORK *p1, *p2, *t ;
	Uint8 rnd ;

	p1 = vs_sys_w->team_w[pl_w->pl_no][1] ;
	p2 = vs_sys_w->team_w[pl_w->pl_no][2] ;
	if( p1->vital_new < p2->vital_new ){
		t = p1 ;
		p1 = p2 ;
		p2 = t ;
	}
	rnd = Rnd() & 31 ;
	if( rnd > cpu_partner_tbl[cpu_level_work.level] ) p1 = p2 ;
	return p1->team_no ;
}

/* the same for the opponent's partner a snapback brings in, by the vitality each has lost */
static Uint8 cpu_snapback_tbl[32] = {
	16, 16, 16, 16, 18, 18, 20, 20, 20, 20, 22, 22, 22, 24, 24, 24,
	24, 24, 24, 24, 26, 26, 26, 26, 26, 26, 28, 28, 28, 30, 30, 30,
} ;

/*==============================================================*/
static Uint8 cpu_snapback_sel( PLAYER_WORK *pl_w )
{
	PLAYER_WORK *p1, *p2, *t ;
	Uint8 rnd ;

	p1 = vs_sys_w->team_w[pl_w->pl_no ^ 1][1] ;
	p2 = vs_sys_w->team_w[pl_w->pl_no ^ 1][2] ;
	if( p1->vital_red - p1->vital_new < p2->vital_red - p2->vital_new ){
		t = p1 ;
		p1 = p2 ;
		p2 = t ;
	}
	rnd = Rnd() & 31 ;
	if( rnd > cpu_snapback_tbl[cpu_level_work.level] ) p1 = p2 ;
	return p1->team_no ;
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "pl_com.c" End of File	*/
