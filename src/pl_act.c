/* The player's shared acts: the returns to standing and jumping that every character's moves end
   in, the checks that start a walk, a jump or an attack from them, throws, landing and act_st_set. */
#include "player.h"
#include "vec.h"
#include "libc.h"
#include "scr.h"
#include "vs_sys.h"
#include "work.h"
#include "sound.h"
#include "em_play.h"
#include "effect.h"
#include "pl_dmg.h"
#include "combo.h"
#include "pl_sub.h"
#include "o_sub1.h"
#include "pl_char.h"
#include "pl_color_old.h"
#include "pl_act.h"

static void jump_ret_set( PLAYER_WORK *pl_w );
static void atck_type_set( PLAYER_WORK *pl_w );
static Uint8 jump_atck_ck( PLAYER_WORK *pl_w );
static void nml_atck_set( PLAYER_WORK *pl_w );
static Uint8 pl_air_guard_req_ck( PLAYER_WORK *pl_w );
static Uint8 em_atck_out_ck( Uint8 pl_no );
Uint8 pl_guard_req_ck( PLAYER_WORK *pl_w );
Uint8 pl_guard_req_now_ck( PLAYER_WORK *pl_w );
Uint8 pl_guard_ok( PLAYER_WORK *pl_w );
Uint8 pl_nml_atck_ck( PLAYER_WORK *pl_w );
void pl_sp_catch_no_set( PLAYER_WORK *pl_w, PLAYER_WORK *em_w, Uint8 no );
Uint8 pl_guard_dir_ck( PLAYER_WORK *pl_w );
Uint8 pl_crouch_now_ck( PLAYER_WORK *pl_w );
int pl_crouch_end_ck( PLAYER_WORK *pl_w );
Uint8 pl_fall_ck( PLAYER_WORK *pl_w );
int pl_stand_ck( PLAYER_WORK *pl_w );
void pl_change_in_set( PLAYER_WORK *pl_w );
void pl_change_in_set2( PLAYER_WORK *pl_w );
void pl_assist_in_set( PLAYER_WORK *pl_w );

extern Uint8 mod_team_size[2] ;	/* mediums mod: mod_team.c */
extern void pl_hyper_lvup_flash( PLAYER_WORK *pl_w ) ;

/* tables by character, kept with the character data */
extern Uint16 cmd_atck_sw_tbl[];		/* the buttons of its down-forward attack */
extern Sint16 change_in_ofs_tbl[][3];	/* how far in a partner lands, by pl_personal */
extern Sint16 brake_acc_tbl[];		/* the ground brake on acc.x */

extern void pl_tlocal_init( PLAYER_WORK *pl_w );
extern int mod_switch( int side, int which );	/* mediums mod: the port's (nl_am.c) */
extern int mod_ultimate( int type ) ;	/* mediums mod: the port's (nl_am.c), F1's ULTIMATE */
extern void mod_fz_set( PLAYER_WORK *pl_w, int kind, int tm ) ;	/* mediums mod: pl_com.c, F1's RECOVERY at FIGHTERZ */

/****************************************************************/
/*			Back to standing, or on into whatever the stick		*/
/*			and buttons start									*/
/****************************************************************/
void pl_stand_ret( PLAYER_WORK *pl_w )
{
	pl_w->disp_flag = 1 ;
	if( pl_w->pl_stance != STANCE_AIR && pl_w->pos.y > pl_w->ground_y ){
		pl_w->pl_stance = STANCE_AIR ;
		pl_w->acc.y = -DOT_Y( 0.375f ) ;
	}
	if( pl_w->fly_flag ){
		pl_act_set( pl_w, N_FLY ) ;
		return ;
	}
	pl_w->disp_dir = pl_w->pl_dir ;
	if( pl_turn_ck( pl_w ) ) return ;
	if( pl_guard_req_ck( pl_w ) ) return ;
	if( pl_w->pl_stance != STANCE_AIR && pl_w->pl_sw_new & KEY_UP ){
		pl_act_set( pl_w, N_JUMP ) ;
		return ;
	}
	if( pl_w->pl_stance == STANCE_CROUCH ){
		if( pl_w->pl_sw_new & KEY_DOWN ) pl_act_set( pl_w, N_CROUCHING ) ;
		else pl_act_set( pl_w, N_STAND_UP ) ;
		return ;
	}
	if( pl_w->pl_stance == STANCE_STAND && pl_w->pl_sw_new & KEY_DOWN ){
		pl_act_set( pl_w, N_CROUCH ) ;
		return ;
	}
	if( pl_w->pl_sw_new & ( KEY_FORWARD | KEY_BACK ) ){
		pl_act_set( pl_w, N_WALK ) ;
		return ;
	}
	if( pl_w->pl_sw_new & ( KEY_HP | KEY_HK ) ){
		if( pl_cmd_atck_ck( pl_w ) ) return ;
	}
	if( pl_w->pl_sw_new & KEY_NML ){	/* mediums mod: was KEY_ATCK */
		if( pl_nml_atck_ck( pl_w ) ) return ;
	}
	pl_act_set( pl_w, N_STAND ) ;
}

/****************************************************************/
/*			Back into a jump's fall								*/
/****************************************************************/
void pl_jump_ret( PLAYER_WORK *pl_w )
{
	pl_dir_set( pl_w ) ;
	pl_jump_ret2( pl_w ) ;
}

/****************************************************************/
/*			The same, keeping the way the player faces			*/
/****************************************************************/
void pl_jump_ret2( PLAYER_WORK *pl_w )
{
	pl_w->disp_flag = 1 ;
	if( pl_w->fly_flag ) pl_act_set( pl_w, N_FLY ) ;
	else if( pl_w->sjump_flag ) pl_sjump_ret( pl_w ) ;
	else {
		act_st_set( pl_w, N_JUMP_AIR ) ;
		pl_w->routine_2 = 1 ;
		jump_ret_set( pl_w ) ;
	}
}

/****************************************************************/
/*			Back into a super jump's fall						*/
/****************************************************************/
void pl_sjump_ret( PLAYER_WORK *pl_w )
{
	if( pl_w->sjump_flag & SJ_NORMAL ){	/* mediums mod: SUPER JUMP OPTIONS, a normal jump's fall */
		act_st_set( pl_w, N_JUMP_AIR ) ;
		pl_w->routine_2 = 1 ;
		jump_ret_set( pl_w ) ;
		return ;
	}
	act_st_set( pl_w, N_SJUMP_AIR ) ;
	pl_w->routine_2 = 1 ;
	pl_w->sjump_flag = pl_w->spd.y > 0.0f ? 1 : 2 ;
	jump_ret_set( pl_w ) ;
}

/*==============================================================*/
/*			In the air, falling, in the jump pose for			*/
/*			jump_dir											*/
/*==============================================================*/
static void jump_ret_set( PLAYER_WORK *pl_w )
{
	pl_w->pl_stance = STANCE_AIR ;
	pl_w->acc.y = -DOT_Y( 0.375f ) ;
	pl_w->routine_1 = PL_NORM ;
	if( pl_w->jump_dir < 0 ) pl_w->char_no.b.no = 9 ;
	else if( pl_w->jump_dir == 1 ) pl_w->char_no.b.no = 11 ;
	else pl_w->char_no.b.no = 10 ;
	pl_w->jump_dir = -1 ;
	pl_char_set( pl_w, Char_Jump, pl_w->char_no.b.no ) ;
}

/****************************************************************/
/*			Stop dead, and back to standing						*/
/****************************************************************/
void pl_stop_stand_ret( PLAYER_WORK *pl_w )
{
	pl_w->spd.x = 0.0f ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.x = 0.0f ;
	pl_w->acc.y = 0.0f ;
	pl_stand_ret( pl_w ) ;
}

/****************************************************************/
/*			A walk, if the stick is held back or forward		*/
/****************************************************************/
int pl_walk_ck( PLAYER_WORK *pl_w, int now )
{
	Uint16 sw ;

	sw = now ? pl_w->pl_now_lvbt : pl_w->pl_new_lvbt ;
	if( !( sw & ( KEY_FORWARD | KEY_BACK ) ) ) return 0 ;
	pl_act_set( pl_w, N_WALK ) ;
	return 1 ;
}

/* mediums mod: what can follow the second of a light rapid fired, LP then LK: as after the first, but not a third of it,
   which the chain check knows by this being the table. So LP, LP still goes on to LK */
static Sint8 rapid_tbl[2][4] = { { 1, 2, 0, 2 }, { 1, 2, 1, 2 } } ;

/*==============================================================*/
/*			Mediums mod: whether this player's lights can be	*/
/*			rapid fired now: switched on, on the ground, and	*/
/*			with a character whose LP already goes on to LK		*/
/*==============================================================*/
extern int wolv_jab2_ck( PLAYER_WORK *pl_w ) ;	/* s_pl07.c */
extern void wolv_jab2_set( PLAYER_WORK *pl_w ) ;
extern int bone_jab2_ck( PLAYER_WORK *pl_w ) ;	/* s_pl39.c */
extern void bone_jab2_set( PLAYER_WORK *pl_w ) ;

static int rapid_ok( PLAYER_WORK *pl_w )
{
	if( pl_w->cpu_flag || pl_w->pl_stance == STANCE_AIR ) return 0 ;
	if( !mod_switch( pl_w->pl_no, MOD_SW_RAPID ) ) return 0 ;
	/* mediums mod: Cyclops's ultimate lights have their own repeats (s_pl06.c) */
	if( pl_w->pl_type == PL_CYCLOPS ) return !mod_ultimate( PL_CYCLOPS ) ;
	switch( pl_w->pl_type ){
	case PL_MORRIGAN :
	case PL_ANAKARIS :
	case PL_STRIDER :
	case PL_WOLVERINE :
	case PL_PSYLOCKE :
	case PL_ROGUE :
	case PL_RUBY_HEART :
	case PL_SONSON :
	case PL_MARROW :
	case PL_CHUN_LI :
	case PL_BB_HOOD :
	case PL_FELICIA :
	case PL_KEN :
	case PL_GAMBIT :
	case PL_STORM :
	case PL_WAR_MACHINE :
	case PL_IRON_MAN :
	case PL_THANOS :
	case PL_CAPTAIN_COMMANDO :
	case PL_BONE_WOLVERINE :
		return 1 ;
	}
	return 0 ;
}

/*==============================================================*/
/*			Mediums mod: F1's HALF-STEP CHAINS and COMMAND		*/
/*			CANCEL (mod_ultimate's, on the never-picked			*/
/*			Abysses' bits). A command normal is half a step		*/
/*			above the normal of its strength: that normal goes	*/
/*			on to it, and it goes on to what that normal would	*/
/*==============================================================*/
#define AKU_NML_DIVE	0x60	/* pl1e_def.h's */
#define MOD_HALF_STEP	0x19
#define MOD_CMD_CANCEL	0x1a

#define CN_ALWAYS	0
#define CN_BTN		1	/* in the ultimate version with the medium buttons on */
#define CN_NO_BTN	2	/* in any other */
#define CN_OWN		3	/* in the ultimate version */
#define CN_MED		4	/* with the medium buttons on: the command of the older game (cmd_nml_move), ultimate version or not */
#define CN_NO_MED	5	/* MvC2's command for the same move */
#define CN_OWN_NO_BTN	6	/* in the ultimate version with mediums off */
#define CN_ANY		0xff	/* atck: the plain normal's row */

typedef struct {
	Uint8	type, pk, no, stance ;	/* the character, 1 a kick, the button's strength */
	Uint16	lever ;
	Uint8	min_y ;		/* how high it has to be, in the game's dots */
	Uint8	atck ;		/* its row in the hit table */
	Uint8	rank ;		/* its strength: a medium's where an older game had it on a medium and MvC2 moved it to another button */
	Uint8	when ;
} CMD_NML ;

#define F	KEY_FORWARD
#define B	KEY_BACK
#define U	KEY_UP
#define D	KEY_DOWN
#define ST	STANCE_STAND
#define CR	STANCE_CROUCH
#define AI	STANCE_AIR
static const CMD_NML cmd_nml_tbl[] = {
	{ PL_RYU, 0, 1, ST, F, 0, 0x12, 1, CN_BTN }, { PL_RYU, 0, 2, ST, F, 0, 0x12, 1, CN_NO_BTN },
	{ PL_RYU, 0, 2, ST, F, 0, 0x40, 2, CN_BTN },	/* Alpha 3's elbow */
	{ PL_RYU, 1, 1, ST, F, 0, 0x14, 1, CN_BTN }, { PL_RYU, 1, 2, ST, F, 0, 0x14, 1, CN_NO_BTN },
	{ PL_ZANGIEF, 0, 1, ST, F, 0, 0x17, 1, CN_OWN }, { PL_ZANGIEF, 0, 0, ST, B, 0, 0x17, 1, CN_NO_BTN },
	{ PL_ZANGIEF, 0, 1, AI, D, 0, 0x15, 1, CN_OWN }, { PL_ZANGIEF, 0, 0, AI, D, 0, 0x15, 1, CN_NO_BTN },
	{ PL_ZANGIEF, 0, 1, AI, U, 0, 0x13, 1, CN_ALWAYS }, { PL_ZANGIEF, 0, 2, AI, F, 0, 0x12, 2, CN_ALWAYS },
	/* mediums mod: Alpha 3's headbutts, low kicks and MK knee drop; with that knee drop on MK, this game's stays on LK */
	{ PL_ZANGIEF, 0, 2, ST, F, 0, 0x2c, 2, CN_OWN }, { PL_ZANGIEF, 0, 2, AI, U, 0, 0x2d, 2, CN_OWN },
	{ PL_ZANGIEF, 1, 1, AI, D, 0, 0x2f, 1, CN_OWN },
	{ PL_ZANGIEF, 0, 2, AI, D, 0, 0x14, 2, CN_ALWAYS }, { PL_ZANGIEF, 1, 1, AI, D, 0, 0x16, 1, CN_MED },
	{ PL_ZANGIEF, 1, 0, AI, D, 0, 0x16, 1, CN_NO_MED },
	{ PL_DHALSIM, 0, 1, ST, B, 0, 0x2c, 1, CN_BTN },	/* mediums mod: Alpha 3's Yoga Shock, MP held; */
	{ PL_DHALSIM, 0, 0, ST, B, 0, 0x2c, 0, CN_OWN_NO_BTN },	/* with mediums off, LP held */
	{ PL_GUILE, 0, 2, ST, F, 0, 0x12, 2, CN_ALWAYS }, { PL_GUILE, 0, 2, ST, B, 0, 0x44, 2, CN_ALWAYS },
	{ PL_GUILE, 1, 0, ST, F | B, 0, 0x14, 0, CN_MED }, { PL_GUILE, 1, 0, ST, B, 0, 0x14, 0, CN_NO_MED },
	{ PL_GUILE, 1, 1, ST, F | B, 0, 0x13, 1, CN_MED }, { PL_GUILE, 1, 2, ST, B, 0, 0x13, 1, CN_NO_MED },
	{ PL_GUILE, 1, 2, ST, F | B, 0, 0x15, 2, CN_MED }, { PL_GUILE, 1, 2, ST, F, 0, 0x15, 2, CN_NO_MED },
	{ PL_MORRIGAN, 0, 2, CR, B, 0, 0x1c, 2, CN_ALWAYS }, { PL_MORRIGAN, 1, 2, ST, F, 0, 0x13, 2, CN_ALWAYS },
	{ PL_MORRIGAN, 1, 2, AI, D, 0, 0x12, 2, CN_ALWAYS }, { PL_MORRIGAN, 1, 1, AI, D, 0, 0x17, 1, CN_BTN },
	{ PL_ANAKARIS, 1, 0, ST, B, 0, 0x12, 0, CN_ALWAYS },
	{ PL_ANAKARIS, 1, 0, AI, D, 0, CN_ANY, 0, CN_ALWAYS }, { PL_ANAKARIS, 1, 1, AI, D, 0, CN_ANY, 1, CN_ALWAYS },
	{ PL_ANAKARIS, 1, 2, AI, D, 0, CN_ANY, 2, CN_ALWAYS }, { PL_ANAKARIS, 1, 0, AI, F, 0, 0x19, 0, CN_ALWAYS },
	{ PL_ANAKARIS, 1, 1, AI, F, 0, 0x19, 1, CN_ALWAYS }, { PL_ANAKARIS, 1, 2, AI, F, 0, 0x19, 2, CN_ALWAYS },
	{ PL_STRIDER, 1, 2, CR, F, 0, 0x12, 2, CN_ALWAYS },
	{ PL_CYCLOPS, 0, 1, AI, D, 0, 0x12, 1, CN_ALWAYS }, { PL_CYCLOPS, 0, 2, AI, D, 0, 0x13, 2, CN_ALWAYS },
	{ PL_CYCLOPS, 1, 0, AI, D, 0, 0x14, 0, CN_ALWAYS }, { PL_CYCLOPS, 1, 1, AI, D, 0, 0x15, 1, CN_ALWAYS },
	{ PL_CYCLOPS, 1, 2, AI, D, 0, 0x16, 2, CN_ALWAYS },
	{ PL_WOLVERINE, 0, 2, CR, F, 0, 0x12, 2, CN_ALWAYS },
	{ PL_WOLVERINE, 1, 1, AI, D, 112, 0x13, 1, CN_BTN }, { PL_WOLVERINE, 1, 2, AI, D, 112, 0x13, 1, CN_NO_BTN },
	{ PL_BONE_WOLVERINE, 0, 2, CR, F, 0, 0x12, 2, CN_ALWAYS },
	{ PL_BONE_WOLVERINE, 1, 1, AI, D, 112, 0x13, 1, CN_BTN }, { PL_BONE_WOLVERINE, 1, 2, AI, D, 112, 0x13, 1, CN_NO_BTN },
	{ PL_PSYLOCKE, 1, 2, ST, B, 0, 0x13, 2, CN_ALWAYS }, { PL_PSYLOCKE, 1, 1, ST, F, 0, 0x14, 1, CN_MED },
	{ PL_PSYLOCKE, 1, 2, ST, F, 0, 0x14, 1, CN_NO_MED },
	{ PL_PSYLOCKE, 1, 2, AI, U, 0, 0x12, 2, CN_ALWAYS },
	{ PL_ICEMAN, 0, 2, AI, D, 0, 0x41, 2, CN_ALWAYS }, { PL_ICEMAN, 1, 2, AI, D, 0, 0x12, 2, CN_ALWAYS },
	{ PL_ROGUE, 1, 2, AI, D, 0, CN_ANY, 2, CN_ALWAYS },
	{ PL_CAPTAIN_AMERICA, 1, 2, AI, D, 0, 0x1e, 2, CN_ALWAYS }, { PL_CAPTAIN_AMERICA, 1, 2, AI, U, 0, 0x1f, 2, CN_ALWAYS },
	{ PL_DOOM, 1, 2, AI, D, 64, ATCK_JUMP_HK, 2, CN_ALWAYS },
	{ PL_HAYATO, 0, 2, ST, F, 0, 0x13, 2, CN_ALWAYS }, { PL_HAYATO, 1, 2, AI, D, 0, 0x14, 2, CN_ALWAYS },
	{ PL_RUBY_HEART, 1, 2, CR, F, 0, CN_ANY, 2, CN_ALWAYS },	/* her launcher, which is none of her normals (pl_nml_atck_ck) */
	{ PL_SONSON, 0, 2, ST, F, 0, 0x12, 2, CN_ALWAYS }, { PL_CABLE, 1, 2, ST, F, 0, 0x12, 2, CN_ALWAYS },
	{ PL_CHUN_LI, 1, 1, CR, F, 0, 0x24, 1, CN_BTN },	/* Alpha 3's flip kick */
	{ PL_CHUN_LI, 0, 2, ST, F, 0, 0x57, 2, CN_ALWAYS }, { PL_CHUN_LI, 1, 2, CR, B, 0, 0x12, 2, CN_ALWAYS },
	{ PL_CHUN_LI, 1, 1, AI, D, 0, 0x13, 1, CN_BTN }, { PL_CHUN_LI, 1, 2, AI, D, 0, 0x13, 1, CN_NO_BTN },
	{ PL_CHUN_LI, 1, 2, AI, F, 0, 0x14, 2, CN_ALWAYS },
	{ PL_ROLL, 1, 2, AI, U, 0, 0x12, 2, CN_ALWAYS },
	{ PL_AKUMA, 0, 1, ST, F, 0, 0x12, 1, CN_MED }, { PL_AKUMA, 0, 2, ST, F, 0, 0x12, 1, CN_NO_MED },
	{ PL_AKUMA, 1, 1, ST, F, 0, 0x14, 1, CN_MED }, { PL_AKUMA, 1, 2, ST, F, 0, 0x14, 1, CN_NO_MED },
	{ PL_AKUMA, 1, 1, AI, D, 48, 0x66, 1, CN_BTN },	/* his dive, pl1e_at_dive */
	/* mediums mod: B.B. Hood's Tricky Basket and Surprise & Hop on MP and MK, as in Vampire Savior */
	{ PL_BB_HOOD, 0, 1, ST, F | B, 0, 0x12, 1, CN_BTN }, { PL_BB_HOOD, 0, 2, ST, F | B, 0, 0x12, 2, CN_NO_BTN },
	{ PL_BB_HOOD, 1, 1, ST, F | B, 0, 0x13, 1, CN_BTN }, { PL_BB_HOOD, 1, 2, ST, F, 0, 0x13, 2, CN_NO_BTN },
	{ PL_BB_HOOD, 1, 2, CR, B, 0, 0x14, 2, CN_ALWAYS },
	{ PL_FELICIA, 1, 2, ST, B, 0, 0x17, 2, CN_ALWAYS },
	{ PL_CHARLIE, 0, 2, ST, F, 0, 0x12, 2, CN_ALWAYS }, { PL_CHARLIE, 1, 2, ST, F | B, 0, 0x14, 2, CN_MED },
	{ PL_CHARLIE, 1, 2, ST, F, 0, 0x14, 2, CN_NO_MED },
	{ PL_CHARLIE, 1, 1, ST, F | B, 0, 0x13, 1, CN_MED }, { PL_CHARLIE, 1, 2, ST, B, 0, 0x13, 1, CN_NO_MED },
	{ PL_CHARLIE, 1, 0, AI, D, 0, 0x15, 0, CN_ALWAYS },
	{ PL_CHARLIE, 1, 0, ST, F | B, 0, 0x16, 0, CN_OWN },	/* Knee Bazooka */
	{ PL_SAKURA, 1, 1, ST, F, 0, 0x12, 1, CN_MED }, { PL_SAKURA, 1, 2, ST, F, 0, 0x12, 1, CN_NO_MED },
	{ PL_CAMMY, 1, 2, ST, B, 0, 0x17, 2, CN_ALWAYS },
	{ PL_DHALSIM, 0, 2, AI, D, 0, 0x12, 2, CN_ALWAYS }, { PL_DHALSIM, 1, 0, AI, D, 0, 0x13, 0, CN_ALWAYS },
	{ PL_DHALSIM, 1, 1, AI, D, 0, 0x14, 1, CN_ALWAYS }, { PL_DHALSIM, 1, 2, AI, D, 0, 0x15, 2, CN_ALWAYS },
	{ PL_KEN, 1, 1, ST, F, 0, 0x12, 1, CN_MED }, { PL_KEN, 1, 2, ST, F, 0, 0x12, 1, CN_NO_MED },
	{ PL_KEN, 1, 2, ST, F, 0, 0x53, 2, CN_BTN },	/* Alpha 3's step kick */
	{ PL_JUGGERNAUT, 0, 2, ST, F, 0, 0x12, 2, CN_ALWAYS },
	{ PL_STORM, 0, 1, AI, U | D, 0, CN_ANY, 1, CN_ALWAYS }, { PL_MAGNETO, 1, 0, AI, D, 0, 0x12, 0, CN_ALWAYS },
	{ PL_SHUMA_GORATH, 0, 2, AI, U, 0, 0x13, 2, CN_ALWAYS }, { PL_SHUMA_GORATH, 1, 1, AI, D, 88, 0x12, 1, CN_MED },
	{ PL_SHUMA_GORATH, 1, 2, AI, D, 88, 0x12, 1, CN_NO_MED },
	{ PL_WAR_MACHINE, 0, 2, AI, U, 0, 0x12, 2, CN_ALWAYS }, { PL_WAR_MACHINE, 0, 2, AI, D, 0, 0x13, 2, CN_ALWAYS },
	{ PL_WAR_MACHINE, 1, 2, AI, U, 0, 0x14, 2, CN_ALWAYS }, { PL_WAR_MACHINE, 1, 1, AI, D, 64, 0x15, 1, CN_MED },
	{ PL_WAR_MACHINE, 1, 2, AI, D, 64, 0x15, 1, CN_NO_MED },
	{ PL_IRON_MAN, 0, 2, AI, U, 0, 0x12, 2, CN_ALWAYS }, { PL_IRON_MAN, 0, 2, AI, D, 0, 0x13, 2, CN_ALWAYS },
	{ PL_IRON_MAN, 1, 2, AI, U, 0, 0x14, 2, CN_ALWAYS }, { PL_IRON_MAN, 1, 1, AI, D, 64, 0x15, 1, CN_MED },
	{ PL_IRON_MAN, 1, 2, AI, D, 64, 0x15, 1, CN_NO_MED },
	{ PL_SPIRAL, 0, 1, AI, D, 0, 0x12, 1, CN_ALWAYS }, { PL_SPIRAL, 0, 2, AI, D, 0, 0x13, 2, CN_ALWAYS },
	{ PL_SPIRAL, 1, 1, AI, U, 0, 0x14, 1, CN_ALWAYS }, { PL_COLOSSUS, 0, 2, AI, F, 0, 0x12, 2, CN_ALWAYS },
	{ PL_COLOSSUS, 0, 2, ST, F, 0, 0x13, 2, CN_OWN },
	{ PL_THANOS, 1, 2, ST, B, 0, 0x13, 2, CN_ALWAYS }, { PL_THANOS, 1, 2, AI, D, 80, 0x12, 2, CN_ALWAYS },
	{ PL_JIN, 1, 2, AI, D, 64, 0x12, 2, CN_ALWAYS },
} ;
#undef F
#undef B
#undef U
#undef D
#undef ST
#undef CR
#undef AI

/* each character's chains on the ground, in a jump and in a super jump, as its own tables have them: L a light into anything
   stronger and no more, S any stronger, P also a light or medium punch into its kick, Z also the heavy punch into HK */
static const char chain_kind_tbl[59][4] = {
	"SSZ", "LLS", "SSZ", "ZZZ", "PSZ", "ZZZ", "PSZ", "PPP", "ZZZ", "SSZ",	/* 00 to 09 */
	"ZSZ", "SSZ", "SPP", "LSZ", "LLP", "SSP", "LLZ", "SSZ", "SSZ", "ZZZ",	/* 0a to 13 */
	"ZZZ", "LLZ", "PSZ", "SSZ", "SSS", "SSS", "SSS", "ZZZ", "SSP", "SSZ",	/* 14 to 1d */
	"SSZ", "PSZ", "ZZZ", "SSZ", "SSZ", "SSZ", "SSZ", "SSZ", "SSZ", "ZZZ",	/* 1e to 27 */
	"ZZZ", "LLZ", "ZZZ", "SZZ", "LZZ", "LLP", "ZPZ", "LLZ", "SSZ", "SSZ",	/* 28 to 31 */
	"LLZ", "ZPZ", "LLZ", "LLP", "ZZZ", "LLZ", "ZSZ", "PPP", "SSZ",			/* 32 to 3a */
} ;

/* the command normal each player is in (0 none): 1, a kick, its strength in the chain and the chain's kind. Read only in
   N_NML_ATCK, which sets it as it starts */
#define CN_ON		0x01
#define CN_KICK		0x02
#define CN_RANK( n )	( ( n ) >> 2 & 3 )
#define CN_KIND( n )	( ( n ) >> 4 & 3 )
#define CN_GROUND	0x40	/* it began on the ground */
static Uint8 cmd_nml_now[6] ;

static char chain_kind( PLAYER_WORK *pl_w )
{
	if( pl_w->pl_stance == STANCE_AIR ) return chain_kind_tbl[pl_w->pl_type][pl_w->sjump_flag || pl_w->fly_flag ? 2 : 1] ;
	if( pl_w->pl_type == PL_WOLVERINE || pl_w->pl_type == PL_BONE_WOLVERINE ){
		if( mod_ultimate( pl_w->pl_type ) ) return 'Z' ;	/* their HP goes on to HK */
	}
	return chain_kind_tbl[pl_w->pl_type][0] ;
}

/* whether a chain goes on from a punch or kick (pk) of one strength to a button of another */
static int chain_next_ok( int kind, int pk, int no, int next_pk, int next_no )
{
	if( next_no > no ) return kind != 'L' || !no ;
	if( next_no < no || pk || !next_pk ) return 0 ;
	return kind == 'Z' || ( kind == 'P' && no < 2 ) ;
}

/* whether the player's command normals are on the older games' buttons. Zangief's others move with his switch, so this one does */
static int cmd_med_ck( PLAYER_WORK *pl_w )
{
	if( pl_w->cpu_flag || mod_switch( pl_w->pl_no, MOD_SW_NO_MED ) ) return 0 ;
	return pl_w->pl_type != PL_ZANGIEF || mod_ultimate( PL_ZANGIEF ) ;
}

/* the command normal this button and stick would do, or 0; med whether by the older games' commands or MvC2's */
static const CMD_NML *cmd_nml_row( PLAYER_WORK *pl_w, int pk, int no, int stance, Uint16 lever, int med )
{
	const CMD_NML *c = cmd_nml_tbl ;
	int own, btn, i ;

	if( pl_w->cpu_flag ) return 0 ;
	own = mod_ultimate( pl_w->pl_type ) ;
	btn = own && !mod_switch( pl_w->pl_no, MOD_SW_NO_MED ) ;
	for( i = 0 ; i < sizeof( cmd_nml_tbl ) / sizeof( cmd_nml_tbl[0] ) ; i ++, c ++ ){
		if( c->type != pl_w->pl_type || c->pk != pk || c->no != no || c->stance != stance ) continue ;
		if( !( lever & c->lever ) ) continue ;
		if( c->type == PL_ANAKARIS && c->lever == KEY_FORWARD && ( lever & KEY_UP ) ) continue ;	/* his is on forward alone */
		if( c->when == CN_BTN && !btn || c->when == CN_NO_BTN && btn || c->when == CN_OWN && !own ) continue ;
		if( c->when == CN_OWN_NO_BTN && ( !own || btn ) ) continue ;
		if( c->when == CN_MED && !med || c->when == CN_NO_MED && med ) continue ;
		if( c->min_y && !( pl_w->pos.y > pl_w->ground_y + DOT_Y( ( Float )c->min_y ) ) ) continue ;
		return c ;
	}
	return 0 ;
}

static const CMD_NML *cmd_nml_find( PLAYER_WORK *pl_w, int pk, int no, int stance, Uint16 lever )
{
	return cmd_nml_row( pl_w, pk, no, stance, lever, cmd_med_ck( pl_w ) ) ;
}

/* a command normal on its older game's command (c, from cmd_nml_find) is done as MvC2's command for it, which is what the
   character's routines know; and MvC2's command does the plain normal */
static void cmd_nml_move( PLAYER_WORK *pl_w, const CMD_NML *c )
{
	const CMD_NML *o = cmd_nml_tbl ;

	if( c ){
		if( c->atck == 0x40 && c->type == PL_RYU || c->atck == 0x53 && c->type == PL_KEN || c->atck == 0x24 && c->type == PL_CHUN_LI
		 || c->type == PL_DHALSIM && c->atck == 0x2c
		 || c->type == PL_ZANGIEF && ( c->atck == 0x2c || c->atck == 0x2d || c->atck == 0x2f ) )
			pl_w->atck_lever |= KEY_SFA ;	/* mediums mod: the character's routines tell it by this */
		if( c->when != CN_MED ) return ;
		while( o->type != c->type || o->when != CN_NO_MED || o->atck != c->atck ) o ++ ;
		pl_w->nml_no = o->no ;
		pl_w->atck_level = o->no == 2 ;
		pl_w->atck_lever = pl_w->atck_lever & ~c->lever | o->lever ;
		return ;
	}
	if( !cmd_med_ck( pl_w ) ) return ;
	c = cmd_nml_row( pl_w, pl_w->atck_pk, pl_w->nml_no, pl_w->pl_stance, pl_w->atck_lever, 0 ) ;
	if( c && c->when == CN_NO_MED ) pl_w->atck_lever &= ~c->lever ;
}

/* the command normal under way (CN_), or 0 */
static int cmd_nml_ck( PLAYER_WORK *pl_w )
{
	if( pl_w->cpu_flag || pl_w->act_st != N_NML_ATCK || pl_w->routine_1 != PL_NORM ) return 0 ;
	return cmd_nml_now[pl_w->work_no] ;
}

/****************************************************************/
/*			Whether the player is in a command normal that a	*/
/*			special move or hyper combo may cancel at any time	*/
/****************************************************************/
int mod_cmd_cancel_ok( PLAYER_WORK *pl_w )
{
	if( pl_w->pl_type == PL_RUBY_HEART && pl_w->act_st == N_CMD_ATCK && !pl_w->cpu_flag && pl_w->routine_1 == PL_NORM ) return mod_ultimate( MOD_CMD_CANCEL ) ;
	return cmd_nml_ck( pl_w ) && mod_ultimate( MOD_CMD_CANCEL ) ;
}

/* whether it is one that began on the ground, which either rule keeps there for whatever it is cancelled into */
static int cmd_nml_hop_ck( PLAYER_WORK *pl_w )
{
	if( !( cmd_nml_ck( pl_w ) & CN_GROUND ) ) return 0 ;
	return mod_ultimate( MOD_HALF_STEP ) || mod_ultimate( MOD_CMD_CANCEL ) ;
}

/****************************************************************/
/*			A command normal that hits with a work of its own	*/
/*			(Chun-Li's forward and HP) has hit, for its chains	*/
/****************************************************************/
void mod_cmd_shot_hit( PLAYER_WORK *at_w )
{
	PLAYER_WORK *pl_w ;

	if( at_w->work_no >= 6 ) return ;
	pl_w = &pl_work[at_w->work_no] ;
	if( pl_w == at_w || !cmd_nml_ck( pl_w ) || !mod_ultimate( MOD_HALF_STEP ) ) return ;
	/* its own row, or hers for the heavy one: not a shot from before */
	if( ( at_w->atck_no ^ pl_w->atck_no ) & 0x7f && !( pl_w->pl_type == PL_CHUN_LI && pl_w->atck_no == 0x57 && at_w->atck_no == 0x59 ) ) return ;
	pl_w->hit_flag = at_w->hit_flag ;
}

/****************************************************************/
/*			Where the player is for a cancel: a command normal	*/
/*			that began on the ground is on the ground, though	*/
/*			it may hop											*/
/****************************************************************/
Uint8 mod_cmd_stance( PLAYER_WORK *pl_w )
{
	if( cmd_nml_ck( pl_w ) & CN_GROUND ) return STANCE_STAND ;
	if( pl_w->pl_stance == STANCE_AIR && pl_w->pos.y <= pl_w->ground_y ) return STANCE_STAND ;
	return pl_w->pl_stance ;
}

/*==============================================================*/
/*			The character's commands. From a hop that began on	*/
/*			the ground they are done from the floor under it;	*/
/*			if none starts the hop goes on						*/
/*==============================================================*/
static void mod_com_ck( PLAYER_WORK *pl_w )
{
	Uint8 stance = pl_w->pl_stance ;
	Float y = pl_w->pos.y ;
	Float sx = pl_w->spd.x, sy = pl_w->spd.y, ax = pl_w->acc.x, ay = pl_w->acc.y ;

	if( !cmd_nml_hop_ck( pl_w ) ){
		pl_w->pl_tbl[TBL_COM_CK]( pl_w ) ;
		return ;
	}
	pl_w->pl_stance = STANCE_STAND ;
	pl_w->pos.y = pl_w->ground_y ;
	pl_w->spd.x = pl_w->spd.y = pl_w->acc.x = pl_w->acc.y = 0.0f ;
	pl_w->pl_tbl[TBL_COM_CK]( pl_w ) ;
	if( pl_w->act_st != N_NML_ATCK || pl_w->routine_1 != PL_NORM ) return ;
	pl_w->pl_stance = stance ;
	pl_w->pos.y = y ;
	pl_w->spd.x = sx ;
	pl_w->spd.y = sy ;
	pl_w->acc.x = ax ;
	pl_w->acc.y = ay ;
}

/* the same button again, with the stick for its command normal: its strength in nml_no, or -1. A light on a medium counts
   where light, light gives the medium */
static int half_step_in( PLAYER_WORK *pl_w, int pk, int no )
{
	const CMD_NML *c ;
	int r = pl_w->nml_no ;
	int kind = chain_kind( pl_w ) ;
	int stance = STANCE_AIR ;

	if( r > 2 ) return -1 ;
	if( pl_w->pl_stance != STANCE_AIR ) stance = pl_w->pl_new_lvbt & KEY_DOWN ? STANCE_CROUCH : STANCE_STAND ;
	for( ; ; ){
		c = cmd_nml_find( pl_w, pk, no, stance, pl_w->pl_sw_new & KEY_LEVER ) ;
		if( c ){
			if( c->rank == r && pk == pl_w->atck_pk && ( kind != 'L' || !r ) ) return no ;
			if( chain_next_ok( kind, pl_w->atck_pk, r, pk, c->rank ) ) return no ;
		}
		if( no || r != 1 || pl_w->pad_sw.now & KEY_NO_LL ) return -1 ;
		if( pl_w->pl_type == PL_WOLVERINE || pl_w->pl_type == PL_BONE_WOLVERINE ) return -1 ;	/* the dive is on MK itself */
		no = 1 ;
	}
}

extern int hay_mk_ck( PLAYER_WORK *pl_w, const Sint8 *tbl ) ;	/* mediums mod: s_pl12.c */

/****************************************************************/
/*			A normal attack, if a button was pressed			*/
/****************************************************************/
Uint8 pl_nml_atck_ck( PLAYER_WORK *pl_w )
{
	Uint16 sw, bit ;
	Sint8 no = -1 ;	/* mediums mod: set from the start, as it is looked at before every button is */
	Sint8 *tbl ;
	PLAYER_WORK *em ;
	int second = 0 ;	/* mediums mod: the same light again */
	/* mediums mod: HALF-STEP CHAINS */
	const CMD_NML *cmd ;
	int half = 0, hop, kind, from = -1, pk, i ;
	Sint8 half_tbl[4] ;
	Uint8 old_stance = pl_w->pl_stance ;

	if( pl_w->auto_guard_timer || pl_w->atck_ng_timer ) return 0 ;
	combo_reset( pl_w ) ;
	if( pl_w->pl_stance == STANCE_AIR && pl_w->pos.y < pl_w->ground_y ) return 0 ;
	/* mediums mod: two dives that go on to no other normal unless HALF-STEP CHAINS takes them as command normals, into
	   stronger ones: Dhalsim's light one out of a plain jump, and Akuma's */
	if( pl_w->act_st == N_NML_ATCK && !pl_w->cpu_flag && !( mod_ultimate( MOD_HALF_STEP ) && cmd_nml_ck( pl_w ) ) ){
		if( pl_w->pl_type == PL_DHALSIM && pl_w->nml_no == 0x61 && !pl_w->sjump_flag && !pl_w->fly_flag && mod_ultimate( PL_DHALSIM ) ) return 0 ;
		if( pl_w->pl_type == PL_AKUMA && pl_w->nml_no == AKU_NML_DIVE ) return 0 ;
	}
	sw = pl_w->pl_now_lvbt ;
	if( pl_w->act_st == N_NML_ATCK ) sw |= pl_w->pl_stop_now ;
	if( !( sw &= KEY_NML ) ) return 0 ;	/* mediums mod: was KEY_ATCK */
	/* mediums mod: crouching looks for attacks before super jumps, so two kicks have to be seen here */
	if( pl_w->act_st != N_GUARD && !pl_w->fly_flag && pl_kk_jump_ck( pl_w ) && pl_sjump_set( pl_w ) ) return 1 ;
	kind = chain_kind( pl_w ) ;	/* mediums mod */
	hop = cmd_nml_hop_ck( pl_w ) ;
	if( pl_w->act_st == N_NML_ATCK ){
		if( mod_ultimate( MOD_HALF_STEP ) ) half = cmd_nml_ck( pl_w ) ;	/* mediums mod */
		if( half ){
			/* mediums mod: a command normal on a hit or a guard, on any of its frames, goes on as its strength's normal */
			if( !pl_w->hit_flag ) return 0 ;
			kind = "LSPZ"[CN_KIND( half )] ;
			from = CN_RANK( half ) ;
			pk = ( half & CN_KICK ) != 0 ;
			for( i = 0 ; i < 4 ; i ++ ){
				if( i & 1 ) half_tbl[i] = chain_next_ok( kind, pk, from, i >> 1, 2 ) ? 2 : -1 ;
				else if( chain_next_ok( kind, pk, from, i >> 1, 0 ) ) half_tbl[i] = 0 ;
				else half_tbl[i] = chain_next_ok( kind, pk, from, i >> 1, 1 ) ? 1 : -1 ;
			}
			tbl = half_tbl ;
			pl_w->pl_stance = mod_cmd_stance( pl_w ) ;
		} else {
		if( !pl_w->chain_tbl ) return 0 ;
		if( pl_w->cg_atck_flag & CG_ATCK_NG || !pl_w->hit_flag ) return 0 ;
		tbl = pl_w->chain_tbl ;
		from = pl_w->nml_no > 2 ? 2 : pl_w->nml_no ;
		if( hop ) pl_w->pl_stance = STANCE_STAND ;
		}
		if( sw & KEY_LP ){ no = tbl[0] ; bit = KEY_LP ; }
		if( sw & KEY_LK ){ no = tbl[2] ; bit = KEY_LK ; }
		/* mediums mod: with light, light not set to mediums, a light goes on to itself once more (rapid fire) or to nothing.
		   The computer's still gives the medium */
		if( no == 1 && ( pl_w->pad_sw.now & KEY_NO_LL ) && !pl_w->cpu_flag ){
			second = !half && !pl_w->nml_no && pl_w->atck_pk == ( bit == KEY_LK )
				&& tbl != rapid_tbl[0] && tbl != rapid_tbl[1] && rapid_ok( pl_w ) ;
			if( second && ( wolv_jab2_ck( pl_w ) || bone_jab2_ck( pl_w ) ) ) second = 0 ;	/* a Wolverine has done his second jab */
			no = second ? 0 : -1 ;
		}
		/* mediums mod: a medium goes where the light would, but never down to another light */
		if( sw & KEY_MP ){ no = tbl[0] ; bit = KEY_MP ; if( no == 0 ) no = 1 ; }
		if( sw & KEY_MK ){ no = tbl[2] ; bit = KEY_MK ; if( no == 0 ) no = 1 ; }
		if( sw & KEY_HP ){ no = tbl[1] ; bit = KEY_HP ; }
		if( sw & KEY_HK ){ no = tbl[3] ; bit = KEY_HK ; }
		/* mediums mod: in Hayato's LP, LP, LP string MK branches as HK does */
		if( ( sw & KEY_MK ) && !( sw & KEY_HK ) && !half && hay_mk_ck( pl_w, tbl ) ){ no = 3 ; bit = KEY_MK ; }
		/* mediums mod: a normal's own button and the stick go on to its command normal, unless a stronger button goes on too */
		if( !half && !pl_w->cpu_flag && mod_ultimate( MOD_HALF_STEP ) ){
			static const Uint16 half_bit[6] = { KEY_LP, KEY_LK, KEY_MP, KEY_MK, KEY_HP, KEY_HK } ;

			for( i = 0 ; i < 6 ; i ++ ){
				int n ;

				if( !( sw & half_bit[i] ) || ( no >= 0 && bit != half_bit[i] ) ) continue ;
				if( ( n = half_step_in( pl_w, i & 1, i >> 1 ) ) >= 0 ){
					no = n ;
					bit = half_bit[i] ;
					second = 0 ;
				}
			}
		}
		if( no == -1 ){
			pl_w->pl_stance = old_stance ;	/* mediums mod */
			return 0 ;
		}
		/* and a command normal goes on to a stronger one only, never round again. The Wolverines' dive takes care of its own */
		if( half && !( pl_w->pl_stance == STANCE_AIR && ( pl_w->pl_type == PL_WOLVERINE || pl_w->pl_type == PL_BONE_WOLVERINE ) ) ){
			i = STANCE_AIR ;
			if( pl_w->pl_stance != STANCE_AIR ) i = pl_w->pl_new_lvbt & KEY_DOWN ? STANCE_CROUCH : STANCE_STAND ;
			cmd = cmd_nml_find( pl_w, !( bit & ( KEY_PUNCH | KEY_MP ) ), no, i, pl_w->pl_sw_new & KEY_LEVER ) ;
			if( cmd && !chain_next_ok( kind, pk, from, !( bit & ( KEY_PUNCH | KEY_MP ) ), cmd->rank ) ){
				pl_w->pl_stance = old_stance ;
				return 0 ;
			}
		}
		/* and with the medium buttons on, a heavy never goes down to a command normal that counts as a medium */
		if( !half && !pl_w->cpu_flag && mod_ultimate( MOD_HALF_STEP ) && !mod_switch( pl_w->pl_no, MOD_SW_NO_MED ) ){
			i = STANCE_AIR ;
			if( pl_w->pl_stance != STANCE_AIR ) i = pl_w->pl_new_lvbt & KEY_DOWN ? STANCE_CROUCH : STANCE_STAND ;
			cmd = cmd_nml_find( pl_w, !( bit & ( KEY_PUNCH | KEY_MP ) ), no, i, pl_w->pl_sw_new & KEY_LEVER ) ;
			if( cmd && cmd->rank < from ) return 0 ;
		}
		if( pl_w->hit_flag ){ }
		pl_w->jump_atk_cnt |= JATK_ONE ;
		if( no ) second = 0 ;	/* mediums mod: a medium or heavy pressed with it */
	} else {
		if( sw & KEY_LP ){ no = 0 ; bit = KEY_LP ; }
		if( sw & KEY_LK ){ no = 0 ; bit = KEY_LK ; }
		if( sw & KEY_MP ){ no = 1 ; bit = KEY_MP ; }	/* mediums mod: straight to the medium */
		if( sw & KEY_MK ){ no = 1 ; bit = KEY_MK ; }
		if( sw & KEY_HP ){ no = 2 ; bit = KEY_HP ; }
		if( sw & KEY_HK ){ no = 2 ; bit = KEY_HK ; }
	}
	if( !jump_atck_ck( pl_w ) ){
		pl_w->pl_stance = old_stance ;	/* mediums mod */
		return 0 ;
	}
	pl_w->nml_no = no ;
	pl_w->atck_lever = pl_w->pl_sw_new & KEY_LEVER ;
	if( bit & ( KEY_PUNCH | KEY_MP ) ) pl_w->atck_pk = 0 ;	/* mediums mod: MP is a punch */
	else pl_w->atck_pk = 1 ;
	if( bit & ( KEY_LIGHT | KEY_MEDIUM ) ) pl_w->atck_level = 0 ;	/* mediums mod: as light, light has it: no throws */
	else pl_w->atck_level = 1 ;
	/* mediums mod: Ruby Heart's launcher in a chain, as a command normal on HK */
	if( pl_w->pl_type == PL_RUBY_HEART && bit == KEY_HK && no == 2 && pl_w->act_st == N_NML_ATCK && pl_w->pl_stance != STANCE_AIR
	 && ( pl_w->pl_sw_new & KEY_LEVER ) == ( KEY_DOWN | KEY_FORWARD ) && !pl_w->cpu_flag && mod_ultimate( MOD_HALF_STEP ) ){
		atck_type_set( pl_w ) ;
		pl_dir_set( pl_w ) ;
		pl_act_set( pl_w, N_CMD_ATCK ) ;
		return 1 ;
	}
	if( pl_w->act_st != N_DASH && pl_w->act_st != N_BACK_DASH && !pl_w->speed_up_flag ){
		if( em = pl_tbl_catch_ck( pl_w ) ){
			pl_catch_set( pl_w, em ) ;
			return 1 ;
		}
	}
	if( hop ) pl_w->spd.x = pl_w->spd.y = pl_w->acc.x = pl_w->acc.y = 0.0f ;	/* mediums mod: out of a hop */
	atck_type_set( pl_w ) ;
	if( pl_w->pl_stance != STANCE_AIR || pl_w->pl_stance == STANCE_AIR && SJ_PHYS( pl_w ) ) pl_dir_set( pl_w ) ;
	/* mediums mod: found before it starts, as the start changes what it goes by */
	cmd = cmd_nml_find( pl_w, pl_w->atck_pk, no, pl_w->pl_stance, pl_w->atck_lever ) ;
	cmd_nml_now[pl_w->work_no] = 0 ;
	cmd_nml_move( pl_w, cmd ) ;
	nml_atck_set( pl_w ) ;
	if( cmd && ( cmd->atck == CN_ANY || cmd->atck == pl_w->atck_no ) ){
		if( cmd->rank > from ) from = cmd->rank ;	/* from a stronger normal it goes on as that one */
		for( i = 0 ; "LSPZ"[i] != kind ; i ++ ) ;
		cmd_nml_now[pl_w->work_no] = CN_ON | ( pl_w->atck_pk ? CN_KICK : 0 ) | from << 2 | i << 4 ;
		if( cmd->stance != STANCE_AIR ) cmd_nml_now[pl_w->work_no] |= CN_GROUND ;
	}
	/* mediums mod */
	if( second ){
		pl_w->chain_tbl = rapid_tbl[pl_w->atck_pk] ;
		wolv_jab2_set( pl_w ) ;
		bone_jab2_set( pl_w ) ;
	}
	return 1 ;
}

/*==============================================================*/
/*			The attack's kind, from where it starts				*/
/*==============================================================*/
static void atck_type_set( PLAYER_WORK *pl_w )
{
	if( pl_w->pl_stance == STANCE_AIR ){
		if( !pl_w->sjump_flag ) pl_w->atck_type = 1 ;
		else pl_w->atck_type = 2 ;
	} else {
		pl_w->pos.y = pl_w->ground_y ;
		if( pl_w->pl_new_lvbt & KEY_DOWN ) pl_w->pl_stance = STANCE_CROUCH ;
		else pl_w->pl_stance = STANCE_STAND ;
		if( pl_w->act_st == N_DASH || pl_w->act_st == N_BACK_DASH ) pl_w->atck_type = 3 ;
		else pl_w->atck_type = 0 ;
	}
}

/****************************************************************/
/*			The attack done with down-forward and the			*/
/*			character's buttons									*/
/****************************************************************/
int pl_cmd_atck_ck( PLAYER_WORK *pl_w )
{
	Uint16 sw ;

	if( pl_w->auto_guard_timer ) return 0 ;
	if( pl_w->atck_ng_timer ) return 0 ;
	combo_reset( pl_w ) ;
	if( pl_w->pl_stance == STANCE_AIR || pl_w->pl_stance == STANCE_DOWN ) return 0 ;
	if( pl_w->cg_atck_flag & CG_ATCK_ALL ) return 0 ;
	if( !( sw = pl_w->pl_now_lvbt & cmd_atck_sw_tbl[pl_w->pl_type] ) ) return 0 ;
	if( ( pl_w->pl_sw_new & KEY_LEVER ) != ( KEY_DOWN | KEY_FORWARD ) ) return 0 ;
	if( !jump_atck_ck( pl_w ) ) return 0 ;
	if( sw & KEY_HP ) pl_w->atck_pk = 0 ;
	else pl_w->atck_pk = 1 ;
	atck_type_set( pl_w ) ;
	pl_dir_set( pl_w ) ;
	pl_act_set( pl_w, N_CMD_ATCK ) ;
	return 1 ;
}

/****************************************************************/
/*			A jump, if the stick is held up						*/
/****************************************************************/
Uint8 pl_jump_ck( PLAYER_WORK *pl_w )
{
	if( !( pl_w->pl_new_lvbt & KEY_UP ) ) return 0 ;
	pl_act_set( pl_w, N_JUMP ) ;
	return 1 ;
}

/****************************************************************/
/*			A jump in the air, for the characters that have		*/
/*			one													*/
/****************************************************************/
int pl_air_jump_ck( PLAYER_WORK *pl_w )
{
	Uint8 max, i ;

	if( vs_sys_work.ctrl_flag & CTRL_WALK ) return 0 ;	/* mediums mod: none before the round (PRE-ROUND MOVES) */
	if( AIR_JUMP2_CK( pl_w ) ) max = 2 ;
	else max = 1 ;
	if( ( pl_w->air_jump_cnt & 0x7f ) >= max ) return 0 ;
	if( pl_w->cpu_flag ){
		if( !( pl_w->cpu_air_jump_flag & 2 ) ) return 0 ;
		pl_w->cpu_air_jump_flag &= ~2 ;
	} else {
		if( !( pl_w->air_jump_cnt & ~0x7f ) ){
			if( !( pl_w->pl_new_lvbt & KEY_UP ) ) pl_w->air_jump_cnt |= 0x80 ;
			return 0 ;
		}
		if( !( pl_w->pl_sw_new & KEY_UP ) ) return 0 ;
		pl_w->jump_dir = pl_w->pl_sw_new & ( KEY_FORWARD | KEY_BACK ) ? ( pl_w->pl_sw_new & KEY_BACK ) >> 10 : -1 ;
	}
	if( !pl_w->jump_dir ) pl_w->char_no.b.no = 1 ;
	else if( pl_w->jump_dir == 1 ) pl_w->char_no.b.no = 2 ;
	else pl_w->char_no.b.no = 0 ;
	if( pl_w->pl_type == PL_STRIDER ) pl_w->char_no.b.no += 6 ;
	i = 1 ;
	do {
		pl_char_set2( pl_w, Char_Jump, pl_w->char_no.b.no, i ) ;
		i ++ ;
	} while( pl_w->cg_type & 15 ) ;
	pl_w->air_jump_cnt = ( pl_w->air_jump_cnt + 1 ) & 0x7f ;
	pl_w->jump_atk_cnt = JATK_ONE ;
	pl_w->spd.x = 0.0f ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.x = 0.0f ;
	pl_w->acc.y = 0.0f ;
	if( SJ_PHYS( pl_w ) ){
		pl_w->sjump_flag = 0 ;
		pl_jump_spd_set( pl_w ) ;
		pl_w->sjump_flag = 1 ;
		pl_w->acc.y = -DOT_Y( 0.375f ) ;
	} else pl_jump_spd_set( pl_w ) ;
	return 1 ;
}

/****************************************************************/
/*			A jump off the screen edge the player is against	*/
/****************************************************************/
Uint8 pl_wall_jump_ck( PLAYER_WORK *pl_w )
{
	if( !pl_w->wall_flag || vs_sys_work.ctrl_flag & CTRL_WALK ) return 0 ;	/* mediums mod: none before the round */
	if( pl_w->pl_type == PL_FELICIA ){
		if( pl_w->wall_flag ^ ( pl_w->pl_now_lvbt & ( KEY_FORWARD | KEY_BACK ) ) >> 10 ) return 0 ;
	} else {
		if( ( pl_w->wall_flag | ( pl_w->pl_new_lvbt & ( KEY_FORWARD | KEY_BACK ) ) >> 10 ) != 3 ) return 0 ;
	}
	if( pl_w->jump_dash_cnt ) return 0 ;
	if( pl_w->pos.y < pl_w->ground_y + 240.0f ) return 0 ;
	if( pl_w->pos.y >= pl_w->ground_y + DOT_Y( 480.0f ) ) return 0 ;
	if( pl_w->pl_new_lvbt & KEY_UP ){
		pl_w->spd.x = 5.0f ;
		pl_w->spd.y = DOT_Y( 10.0f ) ;
		pl_w->acc.y = -DOT_Y( 0.5f ) ;
	} else {
		pl_w->spd.x = DOT_X( 5.0f ) ;
		pl_w->spd.y = DOT_Y( 6.0f ) ;
		pl_w->acc.y = -0.9375f ;
	}
	pl_w->pl_dir = ( pl_w->wall_flag >> 1 ) & 1 ;
	pl_w->disp_dir = pl_w->pl_dir ^ 1 ;
	if( pl_w->disp_dir ) pl_w->spd.x = -pl_w->spd.x ;
	pl_w->acc.x = 0.0f ;
	act_st_set( pl_w, N_WALL_JUMP ) ;
	pl_w->routine_2 = pl_w->routine_3 = 0 ;
	return 1 ;
}

static Uint8 escape_init( PLAYER_WORK *pl_w ) ;
static Uint8 escape_first_ck( PLAYER_WORK *pl_w ) ;
static Uint8 escape_wait( PLAYER_WORK *pl_w ) ;
static Uint8 escape_second_ck( PLAYER_WORK *pl_w ) ;
static Uint8 escape_delay( PLAYER_WORK *pl_w ) ;
static Uint8 escape_first( PLAYER_WORK *pl_w ) ;
static Uint8 escape_second( PLAYER_WORK *pl_w ) ;

/****************************************************************/
/*			Breaking free of a throw							*/
/****************************************************************/
Uint8 pl_catch_escape( PLAYER_WORK *pl_w )
{
	static Uint8 ( *escape_jmp[] )( PLAYER_WORK *pl_w ) = {
		escape_init, escape_first_ck, escape_wait, escape_second_ck, escape_delay, escape_first, escape_second,
	} ;

	if( pl_w->catch_w->hit_stop ) return 0 ;
	return escape_jmp[pl_w->routine_3]( pl_w ) ;
}

/*==============================================================*/
static Uint8 escape_init( PLAYER_WORK *pl_w )
{
	pl_w->escape_timer = 4 ;
	pl_w->routine_3 ++ ;
	return escape_first_ck( pl_w ) ;
}

/*--------------------------------------------------------------*/
static Uint8 escape_first_ck( PLAYER_WORK *pl_w )
{
	if( -- pl_w->escape_timer <= 0 ){
		pl_w->escape_timer = 0 ;
		pl_w->routine_3 = 2 ;
	}
	if( !( pl_w->catch_no & CATCH_ESC_NG ) ){
		if( pl_w->cpu_flag ){
			if( em_rate_ck( pl_w, 30, 2 ) ){
				pl_w->routine_3 = 4 ;
				pl_w->escape_timer = 10 ;
				return 0 ;
			} else {
				pl_w->escape_timer = 0 ;
				pl_w->routine_3 = 2 ;
			}
		}
		if( pl_w->pl_sw_new & ( KEY_FORWARD | KEY_BACK ) && pl_w->pl_sw_now & ( KEY_HP | KEY_HK ) ){
			pl_w->routine_3 = 4 ;
			pl_w->escape_timer = 10 ;
		}
	}
	return 0 ;
}

/*--------------------------------------------------------------*/
static Uint8 escape_wait( PLAYER_WORK *pl_w )
{
	if( pl_w->escape_timer ) pl_w->routine_3 ++ ;
	return 0 ;
}

/*--------------------------------------------------------------*/
static Uint8 escape_second_ck( PLAYER_WORK *pl_w )
{
	if( -- pl_w->escape_timer > 0 ){
		if( pl_w->catch_no & CATCH_ESC2_NG ) return 0 ;
		if( pl_w->cpu_flag ){
			if( em_rate_ck( pl_w, 31, 2 ) ){
				pl_w->routine_3 = 6 ;
				return escape_second( pl_w ) ;
			}
			else pl_w->escape_timer = 0 ;
		}
		if( pl_w->pl_sw_new & ( KEY_FORWARD | KEY_BACK ) && pl_w->pl_sw_now & ( KEY_HP | KEY_HK ) ){
			pl_w->routine_3 = 6 ;
			return escape_second( pl_w ) ;
		}
	}
	return 0 ;
}

/*--------------------------------------------------------------*/
static Uint8 escape_delay( PLAYER_WORK *pl_w )
{
	if( -- pl_w->escape_timer < 0 ) pl_w->routine_3 ++ ;
	return 0 ;
}

/*==============================================================*/
/*			Both players thrown clear							*/
/*==============================================================*/
static Uint8 escape_first( PLAYER_WORK *pl_w )
{
	PLAYER_WORK *em ;
	int ret ;

	nage_nuke( &pl_w->pos ) ;
	score_add( pl_w, 0, 0x700000 ) ;
	em = pl_w->catch_w ;
	pl_w->pl_dir = 0 ;
	if( em->pos.x > pl_w->pos.x ) pl_w->pl_dir = 1 ;
	pl_w->disp_dir = pl_w->pl_dir ;
	em->pl_dir = em->disp_dir = pl_w->pl_dir ^ 1 ;
	em->routine_1 = PL_NORM ;
	em->old_act_st = em->act_st ;
	em->routine_2 = 0 ;
	em->spd.x = 0.0f ;
	em->spd.y = 0.0f ;
	em->acc.x = 0.0f ;
	em->acc.y = 0.0f ;
	em->acc.y = -DOT_Y( 0.375f ) ;
	em->jump_atk_cnt = 0 ;
	pl_color_set( em, 1 ) ;
	pl_jump_ret( em ) ;
	scr_excep_clr() ;
	pl_w->routine_1 = PL_NORM ;
	pl_w->catch_ng_timer = 4 ;
	pl_w->type = 0 ;
	ret = pl_act_set( pl_w, N_ESCAPE ) ;
	return ret ;
}

/*--------------------------------------------------------------*/
static Uint8 escape_second( PLAYER_WORK *pl_w )
{
	int ret ;

	score_add( pl_w, 0, 0x700000 ) ;
	scr_excep_clr() ;
	pl_w->routine_1 = PL_NORM ;
	pl_w->catch_ng_timer = 4 ;
	pl_w->type = 1 ;
	ret = pl_act_set( pl_w, N_ESCAPE ) ;
	return ret ;
}

/****************************************************************/
/*			Turn to face the opponent, if it has gone past		*/
/****************************************************************/
Uint8 pl_turn_ck( PLAYER_WORK *pl_w )
{
	Float ofs ;

	ofs = -DOT_X( 14.0f ) ;
	pl_w->disp_dir = pl_w->pl_dir ;
	if( pl_w->pl_dir ) ofs = DOT_X( 14.0f ) ;
	if( pl_w->pos.x <= pl_w->target_w->pos.x + ofs && pl_w->pl_dir ) return 0 ;
	if( pl_w->pos.x > pl_w->target_w->pos.x + ofs && !pl_w->pl_dir ) return 0 ;
	if( !pl_w->pl_stance ) pl_act_set( pl_w, N_TURN ) ;
	else pl_act_set( pl_w, N_CROUCH_TURN ) ;
	return 1 ;
}

/****************************************************************/
/*			Face the opponent									*/
/****************************************************************/
void pl_dir_set( PLAYER_WORK *pl_w )
{
	Float ofs ;

	ofs = -DOT_X( 14.0f ) ;
	if( pl_w->pl_dir ) ofs = DOT_X( 14.0f ) ;
	if( pl_w->target_w->pos.x + ofs < pl_w->pos.x && pl_w->pl_dir
	 || pl_w->target_w->pos.x + ofs >= pl_w->pos.x && !pl_w->pl_dir ) pl_w->pl_dir ^= 1 ;
	pl_w->disp_dir = pl_w->pl_dir ;
}

/****************************************************************/
/*			Face the player being thrown						*/
/****************************************************************/
void pl_catch_dir_set( PLAYER_WORK *pl_w )
{
	PLAYER_WORK *em = pl_w->catch_w ;

	if( pl_w->pos.x > em->pos.x ) pl_w->pl_dir = pl_w->disp_dir = 0 ;
	else pl_w->pl_dir = pl_w->disp_dir = 1 ;
}

/****************************************************************/
/*			Face dm_at_w										*/
/****************************************************************/
void pl_at_dir_set( PLAYER_WORK *pl_w )
{
	Float ofs ;

	ofs = -DOT_X( 14.0f ) ;
	if( pl_w->pl_dir ) ofs = DOT_X( 14.0f ) ;
	if( pl_w->dm_at_w->pos.x + ofs < pl_w->pos.x && pl_w->pl_dir
	 || pl_w->dm_at_w->pos.x + ofs >= pl_w->pos.x && !pl_w->pl_dir ) pl_w->pl_dir ^= 1 ;
	pl_w->disp_dir = pl_w->pl_dir ;
}

/* the gauge a normal attack earns, by its strength */
static Sint16 atck_gauge_tbl[4] = { 2, 6, 8, 8 } ;

/****************************************************************/
void pl_atck_gauge_add( PLAYER_WORK *pl_w )
{
	Sint16 add ;

	add = atck_gauge_tbl[pl_w->nml_level] ;
	if( pl_w->speed_up_flag ){
		if( SPEED_UP_CK( pl_w ) ) add = add >> 1 ;
	}
	pl_w->gauge_no = add ;
	pl_gauge_add( pl_w, add ) ;
}

/****************************************************************/
/*			The character's own throw check						*/
/****************************************************************/
PLAYER_WORK *pl_tbl_catch_ck( PLAYER_WORK *pl_w )
{
	return ( PLAYER_WORK * )( *( int (**)( PLAYER_WORK * ) )( pl_w->pl_tbl + 9 ) )( pl_w ) ;
}

/****************************************************************/
/*			A throw starts: the thrower holds em				*/
/****************************************************************/
void pl_catch_set( PLAYER_WORK *pl_w, PLAYER_WORK *em )
{
	pl_w->catch_w = em ;
	pl_w->catch_pair.w = em ;
	em->catch_w = pl_w ;
	em->catch_pair.w = pl_w ;
	( ( void (*)( PLAYER_WORK *, PLAYER_WORK * ) )pl_w->pl_tbl[TBL_CATCH_SET] )( pl_w, em ) ;
	pl_w->routine_1 = PL_CATCH ;
	pl_w->routine_2 = pl_w->routine_3 = 0 ;
	pl_w->catch_flag = 1 ;
	em->catch_no = pl_w->catch_no ;
	em->routine_1 = PL_CAUGHT ;
	act_st_set( em, N_CAUGHT ) ;
	em->catch_type = 0 ;
	em->routine_2 = em->routine_3 = 0 ;
	em->catch_grip_old = -1 ;
	em->hit_stop = 0 ;
	em->renda_cnt = 0 ;
	em->fly_flag = 0 ;
	em->dm_elem_old = em->dm_elem ;
	em->dm_elem = 0 ;
	vs_sys_work.move_bit |= 1 << em->work_no ;
	memset( &em->sjump_w, 0, sizeof( em->sjump_w ) ) ;
	em->ukemi_flag = 120 ;
	act_st_set( pl_w, N_CATCH ) ;
	pl_color_set( em, 1 ) ;
	combo_hit( em, pl_w ) ;
	if( !( em->catch_dm_cnt += 2 ) ) em->catch_dm_cnt = 0xff ;
}

/****************************************************************/
/*			A special move's throw starts						*/
/****************************************************************/
void pl_sp_catch_set( PLAYER_WORK *pl_w, PLAYER_WORK *em_w )
{
	pl_w->catch_w = em_w ;
	pl_w->catch_pair.w = em_w ;
	em_w->catch_w = pl_w ;
	em_w->catch_pair.w = pl_w ;
	pl_w->catch_flag = 1 ;
	pl_w->catch_ng_timer = 2 ;
	pl_w->push_ng_timer = 2 ;
	em_w->catch_no = pl_w->catch_no ;
	em_w->routine_1 = PL_CAUGHT ;
	act_st_set( em_w, N_CAUGHT ) ;
	em_w->catch_type = 0 ;
	em_w->routine_2 = em_w->routine_3 = 0 ;
	em_w->catch_grip_old = -1 ;
	em_w->hit_stop = 0 ;
	em_w->renda_cnt = 0 ;
	em_w->fly_flag = 0 ;
	em_w->dm_elem_old = em_w->dm_elem ;
	em_w->dm_elem = 0 ;
	memset( &em_w->sjump_w, 0, sizeof( em_w->sjump_w ) ) ;
	em_w->ukemi_flag = 120 ;
	vs_sys_work.move_bit |= 1 << em_w->work_no ;
	pl_color_set( em_w, 1 ) ;
	combo_hit( em_w, pl_w ) ;
	if( !( em_w->catch_dm_cnt += 2 ) ) em_w->catch_dm_cnt = 0xff ;
}

/****************************************************************/
/*			A throw made by an effect: its player holds em_w	*/
/****************************************************************/
void pl_ef_catch_set( PLAYER_WORK *pl_w, PLAYER_WORK *em_w )
{
	PLAYER_WORK *ew = &pl_work[pl_w->work_no] ;

	ew->catch_pair.w = em_w ;
	ew->catch_w = em_w ;
	pl_w->catch_pair.w = em_w ;
	pl_w->catch_w = em_w ;
	em_w->catch_pair.w = pl_w ;
	em_w->catch_w = ew ;
	ew->catch_flag = 1 ;
	em_w->catch_no = ew->catch_no ;
	em_w->routine_1 = PL_CAUGHT ;
	em_w->dm_flag = 0 ;
	em_w->catch_ng_timer = 2 ;
	act_st_set( em_w, N_CAUGHT ) ;
	em_w->catch_type = 0 ;
	em_w->routine_2 = em_w->routine_3 = 0 ;
	em_w->catch_grip_old = -1 ;
	em_w->hit_stop = 0 ;
	em_w->renda_cnt = 0 ;
	em_w->fly_flag = 0 ;
	em_w->dm_elem_old = em_w->dm_elem ;
	em_w->dm_elem = 0 ;
	memset( &em_w->sjump_w, 0, sizeof( em_w->sjump_w ) ) ;
	em_w->ukemi_flag = 120 ;
	pl_color_set( em_w, 1 ) ;
	if( !( em_w->catch_dm_cnt += 2 ) ) em_w->catch_dm_cnt = 0xff ;
}

/****************************************************************/
/*			The same, with the throw given						*/
/****************************************************************/
void pl_sp_catch_no_set( PLAYER_WORK *pl_w, PLAYER_WORK *em_w, Uint8 no )
{
	PLAYER_WORK *ew = &pl_work[pl_w->work_no] ;

	ew->catch_pair.w = em_w ;
	ew->catch_w = em_w ;
	pl_w->catch_pair.w = em_w ;
	pl_w->catch_w = em_w ;
	em_w->catch_pair.w = pl_w ;
	em_w->catch_w = ew ;
	ew->catch_flag = 1 ;
	em_w->catch_no = no ;
	em_w->routine_1 = PL_CAUGHT ;
	em_w->dm_flag = 0 ;
	em_w->catch_ng_timer = 2 ;
	act_st_set( em_w, N_CAUGHT ) ;
	em_w->catch_type = 0 ;
	em_w->routine_2 = em_w->routine_3 = 0 ;
	em_w->catch_grip_old = -1 ;
	em_w->hit_stop = 0 ;
	em_w->renda_cnt = 0 ;
	em_w->fly_flag = 0 ;
	em_w->dm_elem_old = em_w->dm_elem ;
	em_w->dm_elem = 0 ;
	memset( &em_w->sjump_w, 0, sizeof( em_w->sjump_w ) ) ;
	em_w->ukemi_flag = 120 ;
	pl_color_set( em_w, 1 ) ;
	if( !( em_w->catch_dm_cnt += 2 ) ) em_w->catch_dm_cnt = 0xff ;
}

/****************************************************************/
/*			The thrown player passes to ew						*/
/****************************************************************/
void pl_catch_pass( PLAYER_WORK *pl_w, PLAYER_WORK *ew )
{
	PLAYER_WORK *em = pl_w->catch_w ;

	em->catch_w = pl_w ;
	em->catch_pair.w = ew ;
	ew->catch_w = em ;
	ew->catch_pair.w = em ;
}

/****************************************************************/
/*			Whether a special move's hit can turn into a		*/
/*			throw												*/
/****************************************************************/
int pl_sp_catch_ck( PLAYER_WORK *pl_w )
{
	PLAYER_WORK *em, *ew ;

	if( !( pl_w->hit_flag & HR_HIT ) ) return 0 ;
	if( pl_w->em_w->chain_no ) return 0 ;
	if( pl_w->hit_flag & ( HR_GUARD | HR_ARMOR ) ) return 0 ;
	if( pl_w != pl_w->em_w->dm_hit_w ) return 0 ;
	em = pl_w->em_w ;
	if( em->team_no ) return 0 ;
	if( em->pl_stance == STANCE_DOWN ) return 0 ;
	if( !em->vital_new ) return 0 ;
	if( ABYSS_CK( em ) ) return 0 ;
	if( em->routine_1 != PL_DAMAGE ) return 0 ;
	ew = &pl_work[pl_w->work_no] ;
	if( ew->routine_1 == 2 || ew->routine_1 == 1 ) return 0 ;
	return 1 ;
}

/****************************************************************/
/*			A guard, if the stick is held away from the			*/
/*			opponent while he has an attack out					*/
/****************************************************************/
Uint8 pl_guard_req_ck( PLAYER_WORK *pl_w )
{
	Float ofs ;
	Uint8 dir ;

	if( pl_w->pl_stance == STANCE_AIR ) return pl_air_guard_req_ck( pl_w ) ;
	combo_reset( pl_w ) ;
	if( pl_w->armor_flag & ARMOR_HEAVY || pl_w->guard_ng_timer || pl_w->team_no ) return 0 ;
	if( !pl_w->pl_dir ) ofs = -DOT_X( 14.0f ) ;
	else ofs = DOT_X( 14.0f ) ;
	dir = pl_w->pos.x > pl_w->target_w->pos.x + ofs ? 0 : 1 ;
	if( !( pl_w->pl_new_lvbt & 1 << ( dir + 10 ) ) ) return 0 ;
	if( pl_w->pl_new_lvbt & KEY_DOWN ) pl_w->pl_stance = STANCE_CROUCH ;
	if( !em_atck_out_ck( pl_w->pl_no ) ) return 0 ;
	return pl_act_set( pl_w, N_GUARD ) ;
}

/*==============================================================*/
/*			The same in the air									*/
/*==============================================================*/
static Uint8 pl_air_guard_req_ck( PLAYER_WORK *pl_w )
{
	Uint8 dir ;

	combo_reset( pl_w ) ;
	if( pl_w->armor_flag & ARMOR_HEAVY || pl_w->guard_ng_timer || pl_w->fly_flag || pl_w->team_no ) return 0 ;
	if( !pl_guard_ok( pl_w ) ) return 0 ;
	dir = pl_w->pos.x > pl_w->target_w->pos.x ? 0 : 1 ;
	if( !( pl_w->pl_new_lvbt & 1 << ( dir + 10 ) ) ) return 0 ;
	if( !em_atck_out_ck( pl_w->pl_no ) ) return 0 ;
	return pl_act_set( pl_w, N_AIR_GUARD ) ;
}

/****************************************************************/
/*			Pl_guard_req_ck() read from pl_now_lvbt				*/
/****************************************************************/
Uint8 pl_guard_req_now_ck( PLAYER_WORK *pl_w )
{
	Float ofs ;
	Uint8 dir ;

	combo_reset( pl_w ) ;
	if( pl_w->armor_flag & ARMOR_HEAVY || pl_w->guard_ng_timer || pl_w->team_no ) return 0 ;
	if( pl_w->pl_stance == STANCE_AIR ) return pl_air_guard_req_ck( pl_w ) ;
	if( !pl_w->pl_dir ) ofs = -DOT_X( 14.0f ) ;
	else ofs = DOT_X( 14.0f ) ;
	dir = pl_w->pos.x > pl_w->target_w->pos.x + ofs ? 0 : 1 ;
	if( !( pl_w->pl_now_lvbt & 1 << ( dir + 10 ) ) ) return 0 ;
	if( pl_w->pl_new_lvbt & KEY_DOWN ) pl_w->pl_stance = STANCE_CROUCH ;
	if( !em_atck_out_ck( pl_w->pl_no ) ) return 0 ;
	return pl_act_set( pl_w, N_GUARD ) ;
}

/****************************************************************/
/*			Whether a guard can start: always in an air			*/
/*			guard, otherwise where an attack could				*/
/****************************************************************/
Uint8 pl_guard_ok( PLAYER_WORK *pl_w )
{
	if( pl_w->armor_flag & ARMOR_HEAVY || pl_w->guard_ng_timer || pl_w->team_no ) return 0 ;
	if( pl_w->act_st == N_AIR_GUARD ) return 1 ;
	return jump_atck_ck( pl_w ) ;
}

/*==============================================================*/
/*			Whether an attack can start: in a jump, only		*/
/*			while it has attacks left							*/
/*==============================================================*/
static Uint8 jump_atck_ck( PLAYER_WORK *pl_w )
{
	if( pl_w->pl_stance != STANCE_AIR || pl_w->sjump_flag || pl_w->fly_flag ) return 1 ;
	if( pl_w->jump_com_cnt || pl_w->air_guard_cnt ) return 0 ;
	if( !( pl_w->jump_atk_cnt & JATK_P_MASK ) || !( pl_w->jump_atk_cnt & JATK_K_MASK ) ) return 0 ;
	return 1 ;
}

/****************************************************************/
/*			Whether the stick is held away from the opponent	*/
/*			while he has an attack out							*/
/****************************************************************/
Uint8 pl_guard_dir_ck( PLAYER_WORK *pl_w )
{
	Float ofs ;
	Uint8 dir ;

	if( pl_w->pl_stance == STANCE_AIR ){
		dir = pl_w->pos.x >= pl_w->target_w->pos.x ? 0 : 1 ;
	} else {
		if( !pl_w->pl_dir ) ofs = -DOT_X( 14.0f ) ;
		else ofs = DOT_X( 14.0f ) ;
		dir = pl_w->pos.x > pl_w->target_w->pos.x + ofs ? 0 : 1 ;
	}
	if( !( pl_w->pl_new_lvbt & 1 << ( dir + 10 ) ) ) return 0 ;
	if( !em_atck_out_ck( pl_w->pl_no ) ) return 0 ;
	return 1 ;
}

/*==============================================================*/
/*			Whether the other side has an attack out			*/
/*==============================================================*/
static Uint8 em_atck_out_ck( Uint8 pl_no )
{
	Sint8 i ;
	PLAYER_WORK *ew ;

	for( i = 0 ; i < hit_work_old[pl_no ^ 1] ; i ++ ){
		ew = hit_work_w[pl_no ^ 1][i] ;
		if( ew->chain_no <= 4 ){
			if( ( ew->cg_atck_flag & CG_ATCK_ALL ) >= 0x80 ) return 1 ;
		}
	}
	return 0 ;
}

/****************************************************************/
/*			A crouch, if the stick is held down					*/
/****************************************************************/
Uint8 pl_crouch_ck( PLAYER_WORK *pl_w )
{
	if( pl_w->pl_stance == STANCE_AIR ) return 0 ;
	if( !( pl_w->pl_new_lvbt & KEY_DOWN ) ) return 0 ;
	pl_act_set( pl_w, N_CROUCH ) ;
	return 1 ;
}

/****************************************************************/
/*			The same, on the stick just pushed down				*/
/****************************************************************/
Uint8 pl_crouch_now_ck( PLAYER_WORK *pl_w )
{
	if( pl_w->pl_stance == STANCE_AIR ) return 0 ;
	if( !( pl_w->pl_now_lvbt & KEY_DOWN ) ) return 0 ;
	pl_act_set( pl_w, N_CROUCH ) ;
	return 1 ;
}

/****************************************************************/
/*			Up from a crouch, once the stick leaves down		*/
/****************************************************************/
int pl_crouch_end_ck( PLAYER_WORK *pl_w )
{
	if( !( vs_sys_work.ctrl_flag & CTRL_NO_INPUT ) && pl_w->pl_new_lvbt & KEY_DOWN ) return 0 ;
	pl_act_set( pl_w, N_STAND_UP ) ;
	return 1 ;
}

/****************************************************************/
/*			A fall, if the player is off the ground				*/
/****************************************************************/
Uint8 pl_fall_ck( PLAYER_WORK *pl_w )
{
	if( pl_w->pos.y == pl_w->ground_y ) return pl_w->air_guard_cnt = 0 ;
	pl_jump_ret( pl_w ) ;
	return 1 ;
}

/****************************************************************/
/*			Back to standing, while unk_29d is set				*/
/****************************************************************/
int pl_stand_ck( PLAYER_WORK *pl_w )
{
	if( !pl_w->walk_ng_flag ) return 0 ;
	pl_act_set( pl_w, N_STAND ) ;
	return 1 ;
}

/****************************************************************/
/*			Slow down to a stop when the player is moving		*/
/*			forward, and cancel the fall						*/
/****************************************************************/
void pl_brake_set( PLAYER_WORK *pl_w )
{
	Float spd[2] ;

	if( pl_w->pl_dir && pl_w->spd.x > 0.0f || !pl_w->pl_dir && pl_w->spd.x < 0.0f ){
		if( pl_w->speed_up_flag ) spd[0] = walk_spd_up_tbl[pl_w->pl_type][0] * 1.6666666f / 256.0f ;
		else if( pl_w->armor_flag & ARMOR_HEAVY ) spd[0] = walk_spd_armor_tbl[pl_w->pl_type][0] * 1.6666666f / 256.0f ;
		else spd[0] = walk_spd_tbl[pl_w->pl_type][0] * 1.6666666f / 256.0f ;
		if( !pl_w->pl_dir ) spd[0] = -spd[0] ;
		if( ( spd[1] = pl_w->spd.x ) < 0.0f ){
			spd[0] = -spd[0] ;
			spd[1] = -spd[1] ;
		}
		if( spd[0] >= spd[1] ) pl_w->spd.x = 0.0f ;
	}
	pl_w->spd.y = 0.0f ;
	pl_w->acc.y = 0.0f ;
	spd[0] = brake_acc_tbl[pl_w->pl_type] * 1.6666666f / 256.0f ;
	spd[1] = pl_w->acc.x ;
	if( pl_w->spd.x ){
		if( pl_w->spd.x < 0.0f ){
			spd[0] = -spd[0] ;
			if( spd[0] > spd[1] ) pl_w->acc.x = spd[0] ;
		} else {
			if( spd[0] < spd[1] ) pl_w->acc.x = spd[0] ;
		}
	}
}

/****************************************************************/
/*			Stop the slide once the brake has turned it			*/
/*			round												*/
/****************************************************************/
void pl_brake_stop( PLAYER_WORK *pl_w )
{
	if( !pl_w->acc.x ) return ;
	if( pl_w->acc.x * pl_w->spd.x > 0.0f ) pl_w->spd.x = pl_w->acc.x = 0.0f ;
}

/*==============================================================*/
/*			A normal attack starts								*/
/*==============================================================*/
static void nml_atck_set( PLAYER_WORK *pl_w )
{
	pl_w->routine_1 = PL_NORM ;
	act_st_set( pl_w, N_NML_ATCK ) ;
	pl_w->routine_2 = pl_w->routine_3 = 0 ;
	pl_w->pl_stop_new = 0 ;
	pl_w->pl_stop_now = 0 ;
	pl_w->pl_tbl[TBL_ATCK_SET]( pl_w ) ;
	pl_atck_gauge_add( pl_w ) ;
}

/****************************************************************/
/*			Whether the player has landed						*/
/****************************************************************/
Uint8 pl_land_ck( PLAYER_WORK *pl_w )
{
	Float ofs ;
	PLAYER_WORK *em ;

	ofs = 0.0f ;
	if( pl_w->act_st == N_NML_ATCK && !pl_w->hit_flag ){
		em = pl_w->target_w ;
		if( !em->guard_cnt ) ofs = -DOT_Y( 20.0f ) ;
	}
	ofs += pl_w->ground_y ;
	if( pl_w->pos.y > ofs ){
		pl_w->pl_stance = STANCE_AIR ;
		return 0 ;
	}
	pl_w->pos.y = pl_w->ground_y ;
	if( pl_w->fly_flag ) return 0 ;
	pl_w->sjump_flag = 0 ;
	pl_w->air_guard_cnt = 0 ;
	pl_w->pl_stance = STANCE_STAND ;
	return 1 ;
}

/****************************************************************/
/*			The same, from height y								*/
/****************************************************************/
Uint8 pl_land_y_ck( PLAYER_WORK *pl_w, Float y )
{
	if( y > pl_w->ground_y ){
		pl_w->pl_stance = STANCE_AIR ;
		return 0 ;
	}
	pl_w->pos.y = pl_w->ground_y ;
	pl_w->sjump_flag = 0 ;
	pl_w->air_guard_cnt = 0 ;
	pl_w->pl_stance = STANCE_STAND ;
	return 1 ;
}

/****************************************************************/
/*			The same, leaving pl_stance as it is				*/
/****************************************************************/
Uint8 pl_land_ck3( PLAYER_WORK *pl_w )
{
	if( pl_w->pos.y > pl_w->ground_y ) return 0 ;
	pl_w->pos.y = pl_w->ground_y ;
	pl_w->sjump_flag = 0 ;
	pl_w->air_guard_cnt = 0 ;
	return 1 ;
}

/****************************************************************/
/*			The landing from a jump								*/
/****************************************************************/
void pl_land_set( PLAYER_WORK *pl_w )
{
	pl_w->spd.x = 0.0f ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.x = 0.0f ;
	pl_w->acc.y = 0.0f ;
	act_st_set( pl_w, N_LAND ) ;
	pl_w->routine_1 = PL_NORM ;
	pl_w->routine_2 = 2 ;
	land_ef_set( &pl_w->pos, SJ_PHYS( pl_w ) ? 1 : 0 ) ;
	fall_se_req( pl_w ) ;
	if( pl_w->armor_flag & ARMOR_HEAVY || pl_w->weight > 5 ){
		scr_work.quake_level = 1 ;
		scr_work.quake_flag = 1 ;
	}
	if( pl_w->jump_dir == -1 ) pl_w->char_no.b.no = 3 ;
	if( pl_w->jump_dir == 0 ) pl_w->char_no.b.no = 4 ;
	if( pl_w->jump_dir == 1 ) pl_w->char_no.b.no = 5 ;
	pl_char_set( pl_w, Char_Jump, pl_w->char_no.b.no ) ;
}

/****************************************************************/
/*			Empty in the arcade build, and called from			*/
/*			nowhere												*/
/****************************************************************/
void pl_land_dummy( void )
{
}

/****************************************************************/
/*			A partner jumps in from off the screen, placed		*/
/*			by its place in the team							*/
/****************************************************************/
void pl_change_in_set( PLAYER_WORK *pl_w )
{
	Float ofs ;

	if( !( pl_w->wall_flag & 1 << pl_w->disp_dir ) ){
		ofs = DOT_X( 16.0f ) ;
		if( !pl_w->disp_dir ) pl_w->pos.x += pl_w->team_no * ofs ;
		else pl_w->pos.x -= pl_w->team_no * ofs ;
	}
	ofs = 640.0f ;
	if( pl_w->disp_dir ) ofs = -640.0f ;
	pl_w->pos.x += ofs ;
	pl_w->spd.x = -( ofs / 21.0f ) ;
	pl_w->acc.x = 0.0f ;
	pl_w->pos.y = pl_w->ground_y + DOT_Y( 64.0f ) ;
	pl_w->acc.y = -DOT_Y( 0.75f ) ;
	pl_w->spd.y = ( pl_w->ground_y - pl_w->pos.y ) / 20.0f - pl_w->acc.y * 20.0f / 2.0f ;
}

/****************************************************************/
/*			The same, one step in								*/
/****************************************************************/
/* mediums mod: Morrigan's third assist and counter is her command grab, so she lands in front, as for her Shadow Blade;
   Shuma-Gorath's is a throw too */
static int mori_grab_ck( PLAYER_WORK *pl_w )
{
	if( pl_w->pl_type == PL_SHUMA_GORATH && pl_w->pl_personal == 2 && mod_ultimate( PL_SHUMA_GORATH ) ) return 1 ;	/* Devitalization */
	return pl_w->pl_type == PL_MORRIGAN && pl_w->pl_personal == 2 && mod_ultimate( PL_MORRIGAN ) ;
}

/****************************************************************/
void pl_change_in_set2( PLAYER_WORK *pl_w )
{
	Float ofs ;

	if( !( pl_w->wall_flag & 1 << pl_w->disp_dir ) ){
		ofs = DOT_X( 16.0f ) ;
		if( mori_grab_ck( pl_w ) ) ofs = -DOT_X( 48.0f ) ;	/* mediums mod */
		if( !pl_w->disp_dir ) pl_w->pos.x += ofs ;
		else pl_w->pos.x -= ofs ;
	}
	ofs = 640.0f ;
	if( pl_w->disp_dir ) ofs = -640.0f ;
	pl_w->pos.x += ofs ;
	pl_w->spd.x = -( ofs / 21.0f ) ;
	pl_w->acc.x = 0.0f ;
	pl_w->pos.y = pl_w->ground_y + DOT_Y( 64.0f ) ;
	pl_w->acc.y = -DOT_Y( 0.75f ) ;
	pl_w->spd.y = ( pl_w->ground_y - pl_w->pos.y ) / 20.0f - pl_w->acc.y * 20.0f / 2.0f ;
}

/****************************************************************/
/*			The same, placed by the character's own distance	*/
/****************************************************************/
void pl_assist_in_set( PLAYER_WORK *pl_w )
{
	Float ofs ;

	if( !( pl_w->wall_flag & 1 << pl_w->disp_dir ) ){
		ofs = DOT_X( change_in_ofs_tbl[pl_w->pl_type][pl_w->pl_personal] ) ;
		if( mori_grab_ck( pl_w ) || ( pl_w->pl_type == PL_COLOSSUS && mod_ultimate( PL_COLOSSUS ) )
		 || ( pl_w->pl_type == PL_PSYLOCKE && pl_w->pl_personal == 2 && mod_ultimate( PL_PSYLOCKE ) ) ) ofs = -DOT_X( 48.0f ) ;	/* mediums mod */
		if( pl_w->pl_type == PL_ICEMAN && pl_w->pl_personal == 2 && mod_ultimate( PL_ICEMAN ) ) ofs = -DOT_X( 48.0f ) ;	/* his kick assist lands in front too */
		if( pl_w->pl_type == PL_GUILE && pl_w->pl_personal == 2 && mod_ultimate( PL_GUILE ) ) ofs = -DOT_X( 48.0f ) ;	/* and Guile's sweep */
		/* mediums mod: the other assists that are command grabs land in front too: Zangief's Flying
		   Powerbomb, Anakaris's Mummy Drop and Rogue's Power Drain (the last two have no switch) */
		if( ( pl_w->pl_type == PL_ZANGIEF && pl_w->pl_personal == 1 && mod_ultimate( PL_ZANGIEF ) )
		 || ( pl_w->pl_type == PL_ANAKARIS && pl_w->pl_personal == 1 )
		 || ( pl_w->pl_type == PL_ROGUE && pl_w->pl_personal == 2 ) ) ofs = -DOT_X( 48.0f ) ;
		if( pl_w->pl_type == PL_SPIRAL && pl_w->pl_personal == 2 && mod_ultimate( PL_SPIRAL ) ) ofs = -DOT_X( 48.0f ) ;	/* and Spiral's grab */
		if( pl_w->pl_type == PL_HAYATO && pl_w->pl_personal == 2 && mod_ultimate( PL_HAYATO )
		 && !mod_switch( pl_w->pl_no, MOD_SW_NO_MED ) ) ofs = -DOT_X( 48.0f ) ;	/* and Hayato's Byakkou Hou */
		if( pl_w->disp_dir ) ofs = -ofs ;
		pl_w->pos.x += ofs ;
	}
	ofs = 640.0f ;
	if( pl_w->disp_dir ) ofs = -640.0f ;
	pl_w->pos.x += ofs ;
	pl_w->spd.x = -( ofs / 21.0f ) ;
	pl_w->acc.x = 0.0f ;
	pl_w->pos.y = pl_w->ground_y + DOT_Y( 64.0f ) ;
	pl_w->acc.y = -DOT_Y( 0.75f ) ;
	pl_w->spd.y = ( pl_w->ground_y - pl_w->pos.y ) / 20.0f - pl_w->acc.y * 20.0f / 2.0f ;
}

/****************************************************************/
/*			Into the air, keeping the act						*/
/****************************************************************/
void pl_air_set( PLAYER_WORK *pl_w )
{
	if( pl_w->pl_stance == STANCE_AIR ) return ;
	pl_w->pl_stance = STANCE_AIR ;
	pl_w->sjump_flag = 0 ;
	pl_w->jump_com_cnt = 0 ;
	pl_w->jump_dash_cnt = 0 ;
	pl_w->jump_atk_cnt = JATK_ONE ;
	pl_w->air_jump_cnt = 0 ;
}

/****************************************************************/
/*			The player's act: keeps the one before, and a		*/
/*			special move or hyper combo counts for the team		*/
/****************************************************************/
void act_st_set( PLAYER_WORK *pl_w, Uint8 act )
{
	PLAYER_WORK *w ;

	pl_w->old_act_st = pl_w->act_st ;
	pl_w->act_st = act ;
	if( act != N_SPECIAL && act != N_SUPER ){
		if( ( pl_w->old_act_st == N_SPECIAL || pl_w->old_act_st == N_SUPER || pl_w->old_act_st == N_CATCH ) && act != 30
		 && pl_w->team_type != 8 ) pl_w->team_type = 0 ;
		if( act == 32 || act == 31 ) pl_w->team_type = 0 ;
	} else if( act == N_SPECIAL || act == N_SUPER ){
		if( act == N_SPECIAL ) pl_w->cancel_timer = 0xff ;
		if( act == N_SUPER ){
			if( pl_w->old_act_st == N_SPECIAL ) pl_w->team_type = 0 ;
#ifdef TARGET_DC	/* a home rule: a player may join the chain of hyper combos again */
			if( pl_w->team_type != 6 ){
				if( !Sys->delay_hyper_free ) vs_sys_work.hyper_bit[pl_w->pl_no] = ( 1 << pl_w->work_no / 2 ) + 0x10 ;
				else vs_sys_work.hyper_bit[pl_w->pl_no] = 0x10 ;
				vs_sys_work.hyper_cnt[pl_w->pl_no] = 1 ;
				vs_sys_work.hyper_chain_cnt[pl_w->pl_no] = 1 ;
			} else {
				if( !Sys->delay_hyper_free ) vs_sys_work.hyper_bit[pl_w->pl_no] |= 1 << pl_w->work_no / 2 ;
				vs_sys_work.hyper_cnt[pl_w->pl_no] ++ ;
				if( Sys->delay_hyper_free && ( Sint8 )vs_sys_work.hyper_cnt[pl_w->pl_no] > 3 ) vs_sys_work.hyper_cnt[pl_w->pl_no] = 1 ;
				if( ++ vs_sys_work.hyper_chain_cnt[pl_w->pl_no] > 3 ) vs_sys_work.hyper_chain_cnt[pl_w->pl_no] = 3 ;
			}
#else
			if( pl_w->team_type != 6 ){
				vs_sys_work.hyper_bit[pl_w->pl_no] = ( 1 << pl_w->work_no / 2 ) + 0x10 ;
				vs_sys_work.hyper_cnt[pl_w->pl_no] = 1 ;
				vs_sys_work.hyper_chain_cnt[pl_w->pl_no] = 1 ;
			} else {
				vs_sys_work.hyper_bit[pl_w->pl_no] |= 1 << pl_w->work_no / 2 ;
				vs_sys_work.hyper_cnt[pl_w->pl_no] ++ ;
				if( ++ vs_sys_work.hyper_chain_cnt[pl_w->pl_no] > 3 ) vs_sys_work.hyper_chain_cnt[pl_w->pl_no] = 3 ;
			}
#endif
			w = vs_sys_w->team_w[pl_w->pl_no][1] ;
			memset( &w->com_w, 0, 104 ) ;
		}
	}
}

static void act_stand( PLAYER_WORK *pl_w ) ;
static void act_walk( PLAYER_WORK *pl_w ) ;
static void act_jump( PLAYER_WORK *pl_w ) ;
static void act_crouch( PLAYER_WORK *pl_w ) ;
static void act_crouching( PLAYER_WORK *pl_w ) ;
static void act_stand_up( PLAYER_WORK *pl_w ) ;
static void act_turn( PLAYER_WORK *pl_w ) ;
static void act_crouch_turn( PLAYER_WORK *pl_w ) ;
static void act_dash( PLAYER_WORK *pl_w ) ;
static void act_fly( PLAYER_WORK *pl_w ) ;
static void act_wall_jump( PLAYER_WORK *pl_w ) ;
static void act_air_dash( PLAYER_WORK *pl_w ) ;
static void act_back_dash( PLAYER_WORK *pl_w ) ;
static void act_dizzy( PLAYER_WORK *pl_w ) ;
static void act_sjump( PLAYER_WORK *pl_w ) ;
static void act_air_recover( PLAYER_WORK *pl_w ) ;
static void act_fall( PLAYER_WORK *pl_w ) ;
static void act_get_up( PLAYER_WORK *pl_w ) ;
static void act_guard( PLAYER_WORK *pl_w ) ;
static void act_air_guard( PLAYER_WORK *pl_w ) ;
static void act_nml_atck( PLAYER_WORK *pl_w ) ;
static void act_special( PLAYER_WORK *pl_w ) ;
static void act_win( PLAYER_WORK *pl_w ) ;
static void act_down( PLAYER_WORK *pl_w ) ;
static void act_escape( PLAYER_WORK *pl_w ) ;
static void act_change( PLAYER_WORK *pl_w ) ;
static void act_cmd_atck( PLAYER_WORK *pl_w ) ;
static Uint8 sjump_ck( PLAYER_WORK *pl_w ) ;

/****************************************************************/
/*			A new act: its routine sets the player up			*/
/****************************************************************/
int pl_act_set( PLAYER_WORK *pl_w, Uint8 act )
{
	static void ( *act_jmp[] )( PLAYER_WORK *pl_w ) = {
		act_stand, act_walk, act_jump, act_jump, act_jump, act_crouch, act_crouching, act_stand_up,
		act_turn, act_crouch_turn, act_dash, act_back_dash, act_dizzy, act_sjump, act_sjump, act_air_recover,
		act_fall, act_get_up, act_guard, act_air_guard, act_nml_atck, act_special, act_win, act_down,
		act_fly, act_wall_jump, act_air_dash, act_escape, act_change, act_special, act_stand, act_stand,
		act_stand, act_stand, act_cmd_atck,
	} ;

	pl_w->disp_flag = 1 ;
	act_st_set( pl_w, act ) ;
	pl_w->routine_1 = pl_w->routine_2 = pl_w->routine_3 = 0 ;
	pl_w->rot[2] = 0 ;
	pl_w->scale = pl_w->pl_scale ;
	if( act != 23 ) pl_w->down_hit_flag = pl_w->down_lift_flag = 0 ;
	vs_sys_work.move_again_flag = 1 ;
	act_jmp[act]( pl_w ) ;
	if( pl_w->act_st != N_DOWN ) combo_reset( pl_w ) ;
	return 1 ;
}

/*==============================================================*/
static void act_stand( PLAYER_WORK *pl_w )
{
	pl_w->spd.x = 0.0f ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.x = 0.0f ;
	pl_w->acc.y = 0.0f ;
	if( pl_w->float_flag ){
		pl_w->float_y = pl_w->pos.y ;
		pl_w->float_st = 0 ;
		pl_w->float_wait = 0 ;
	}
	pl_w->sjump_flag = 0 ;
	pl_w->pl_stance = STANCE_STAND ;
	pl_w->jump_dir = -1 ;
	switch( pl_w->pl_type ){
	case PL_CABLE:
		if( pl_w->char_no.w == 0x702 || pl_w->char_no.w == 0x703 || pl_w->char_no.w == 0xf01 ) break ;
		pl_char_set( pl_w, Char_Stand, 0 ) ;
		break ;
	case PL_CAPTAIN_COMMANDO:
		pl_w->pl_tbl[TBL_EX2]( pl_w ) ;
		break ;
	case PL_SERVBOT:
		pl_w->pl_tbl[TBL_EX0]( pl_w ) ;
		break ;
	default:
		if( pl_w->armor_flag & ARMOR_HEAVY ) pl_w->char_no.b.no = 1 ;
		else pl_w->char_no.b.no = 0 ;
		pl_char_set( pl_w, Char_Stand, pl_w->char_no.b.no ) ;
	}
}

/*==============================================================*/
static void act_walk( PLAYER_WORK *pl_w )
{
	int no ;

	pl_w->spd.x = 0.0f ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.x = 0.0f ;
	pl_w->acc.y = 0.0f ;
	pl_w->sjump_flag = 0 ;
	pl_w->pl_stance = STANCE_STAND ;
	no = ( pl_w->pl_sw_new & KEY_BACK ) >> 10 ;
	pl_w->jump_dir = no ;
	if( pl_w->armor_flag & ARMOR_HEAVY ) no += 6 ;
	pl_char_set( pl_w, Char_Stand, no + 2 ) ;
}

/*==============================================================*/
static void act_jump( PLAYER_WORK *pl_w )
{
	Uint8 no ;

	if( pl_w->cpu_flag ) pl_dir_set( pl_w ) ;
	pl_w->pl_stance = STANCE_STAND ;
	pl_w->sjump_cnt = 0 ;
	pl_w->sjump_flag = 0 ;
	pl_w->jump_com_cnt = 0 ;
	pl_w->jump_dash_cnt = 0 ;
	pl_w->jump_atk_cnt = JATK_ONE ;
	pl_w->air_jump_cnt = 0 ;
	if( sjump_ck( pl_w ) ) return ;
	if( !pl_w->cpu_flag ){
		if( !( pl_w->pl_sw_new & ( KEY_FORWARD | KEY_BACK ) ) ) pl_w->jump_dir = -1 ;
		else if( pl_w->pl_sw_new & KEY_FORWARD ) pl_w->jump_dir = 0 ;
		else pl_w->jump_dir = 1 ;
	}
	switch( pl_w->jump_dir ){
	case 0:
		no = 1 ;
		break ;
	case 1:
		no = 2 ;
		break ;
	default:
		no = 0 ;
		break ;
	}
	pl_char_set( pl_w, Char_Jump, no ) ;
	pl_jump_spd_set( pl_w ) ;
}

/*==============================================================*/
static void act_crouch( PLAYER_WORK *pl_w )
{
	pl_w->pl_stance = STANCE_CROUCH ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.y = 0.0f ;
	pl_brake_set( pl_w ) ;
	if( sjump_ck( pl_w ) ) return ;
	if( !ABYSS_CK( pl_w ) ) pl_char_set( pl_w, Char_Crouch, 0 ) ;
}

/*==============================================================*/
static void act_crouching( PLAYER_WORK *pl_w )
{
	pl_w->pl_stance = STANCE_CROUCH ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.y = 0.0f ;
	pl_brake_set( pl_w ) ;
	if( sjump_ck( pl_w ) ) return ;
	switch( pl_w->pl_type ){
	}
	pl_char_set( pl_w, Char_Crouch, 1 ) ;
}

/*==============================================================*/
static void act_stand_up( PLAYER_WORK *pl_w )
{
	pl_w->pl_stance = STANCE_STAND ;
	pl_w->spd.x = 0.0f ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.x = 0.0f ;
	pl_w->acc.y = 0.0f ;
	pl_char_set( pl_w, Char_Crouch, 2 ) ;
}

/*==============================================================*/
static void act_turn( PLAYER_WORK *pl_w )
{
	pl_w->pl_stance = STANCE_STAND ;
	pl_w->spd.x = 0.0f ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.x = 0.0f ;
	pl_w->acc.y = 0.0f ;
	pl_dir_set( pl_w ) ;
	pl_char_set( pl_w, Char_Turn, 0 ) ;
}

/*==============================================================*/
static void act_crouch_turn( PLAYER_WORK *pl_w )
{
	pl_w->pl_stance = STANCE_CROUCH ;
	pl_w->spd.x = 0.0f ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.x = 0.0f ;
	pl_w->acc.y = 0.0f ;
	pl_dir_set( pl_w ) ;
	pl_char_set( pl_w, Char_Turn, 1 ) ;
}

/*==============================================================*/
static void act_dash( PLAYER_WORK *pl_w )
{
	if( pl_w->cpu_flag ) pl_dir_set( pl_w ) ;
	pl_w->pl_stance = STANCE_STAND ;
	pl_w->jump_dir = 0 ;
	if( sjump_ck( pl_w ) ) return ;
	dash_ef_set( pl_w ) ;
	pl_w->spd.x = 0.0f ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.x = 0.0f ;
	pl_w->acc.y = 0.0f ;
	if( PL_CK( pl_w, PL_SAKURA ) ) pl_w->pl_tbl[TBL_EX1]( pl_w ) ;
	else pl_char_set( pl_w, Char_Dash, 0 ) ;
	pl_se_req( pl_w, 51 ) ;
}

/*==============================================================*/
static void act_fly( PLAYER_WORK *pl_w )
{
	pl_w->pl_stance = STANCE_AIR ;
	pl_w->jump_com_cnt = 0 ;
	pl_w->jump_dash_cnt = 0 ;
	pl_w->jump_dir = 0 ;
	pl_w->spd.x = 0.0f ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.x = 0.0f ;
	pl_w->acc.y = 0.0f ;
	pl_char_set( pl_w, Char_Fly, 1 ) ;
}

/*==============================================================*/
static void act_wall_jump( PLAYER_WORK *pl_w )
{
}

/*==============================================================*/
static void act_air_dash( PLAYER_WORK *pl_w )
{
	pl_w->pl_stance = STANCE_AIR ;
	pl_w->atck_ng_timer = 2 ;
	pl_w->jump_dir = 0 ;
}

/*==============================================================*/
static void act_back_dash( PLAYER_WORK *pl_w )
{
	if( pl_w->cpu_flag ) pl_dir_set( pl_w ) ;
	pl_w->pl_stance = STANCE_STAND ;
	pl_w->jump_dir = 1 ;
	if( sjump_ck( pl_w ) ) return ;
	pl_w->spd.x = 0.0f ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.x = 0.0f ;
	pl_w->acc.y = 0.0f ;
	if( PL_CK( pl_w, PL_SAKURA ) ) pl_w->pl_tbl[TBL_EX2]( pl_w ) ;
	else pl_char_set( pl_w, Char_Dash, 1 ) ;
}

/*==============================================================*/
static void act_dizzy( PLAYER_WORK *pl_w )
{
	pl_w->stun_ng_flag = 0xff ;
	pl_w->dm_flag = -128 ;
	pl_w->catch_ng_timer = 0 ;
	if( pl_w->vital_new ){ }
	pl_w->dizzy_timer = 150 ;
	pl_w->renda_cnt = 90 ;
	pl_w->spd.x = 0.0f ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.x = 0.0f ;
	pl_w->acc.y = 0.0f ;
	pl_w->pl_stance = STANCE_STAND ;
	pl_char_set( pl_w, Char_Dizzy, 0 ) ;
}

/*==============================================================*/
static void act_sjump( PLAYER_WORK *pl_w )
{
	Uint8 no ;

	pl_w->pl_stance = STANCE_STAND ;
	pl_w->sjump_flag = 1 ;
	pl_w->sjump_cnt = 0 ;
	pl_w->jump_hit_flag = 0 ;
	pl_w->jump_com_cnt = 0 ;
	pl_w->jump_dash_cnt = 0 ;
	pl_w->air_jump_cnt = 0 ;
	if( sjump_ck( pl_w ) ) return ;
	if( !pl_w->cpu_flag ){
		if( !( pl_w->pl_sw_new & ( KEY_FORWARD | KEY_BACK ) ) ){
			pl_w->jump_dir = -1 ;
			pl_w->char_no.b.no = 6 ;
		} else if( pl_w->pl_sw_new & KEY_FORWARD ){
			pl_w->jump_dir = 0 ;
			pl_w->char_no.b.no = 7 ;
		} else {
			pl_w->jump_dir = 1 ;
			pl_w->char_no.b.no = 8 ;
		}
	}
	switch( pl_w->jump_dir ){
	case 0:
		no = 7 ;
		break ;
	case 1:
		no = 8 ;
		break ;
	default:
		no = 6 ;
		break ;
	}
	pl_char_set( pl_w, Char_Jump, no ) ;
	pl_jump_spd_set( pl_w ) ;
}

/*==============================================================*/
static void act_air_recover( PLAYER_WORK *pl_w )
{
	pl_w->pl_stance = STANCE_AIR ;
	pl_w->jump_atk_cnt = -1 ;
	pl_w->routine_2 = 2 ;
	pl_w->sjump_flag = 1 ;
	pl_char_set( pl_w, Char_Damage, 30 ) ;
	combo_reset( pl_w ) ;
}

/*==============================================================*/
static void act_fall( PLAYER_WORK *pl_w )
{
	pl_w->pl_stance = STANCE_AIR ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.y = -DOT_Y( 0.375f ) ;
	pl_char_set( pl_w, Char_Jump, 9 ) ;
}

/*==============================================================*/
static void act_get_up( PLAYER_WORK *pl_w )
{
	Uint8 no ;

	pl_w->pl_stance = STANCE_CROUCH ;
	pl_w->catch_ng_timer = 1 ;
	pl_w->dm_flag = 0 ;
	pl_w->spd.x = 0.0f ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.x = 0.0f ;
	pl_w->acc.y = 0.0f ;
	pl_w->char_no.b.no = 0 ;
	mod_fz_set( pl_w, 0, 0 ) ;	/* mediums mod */
	if( pl_w->ukemi_flag == -2 ){	/* mediums mod: F1's RECOVERY (pl_com.c): back rolls back (1), forward forward (0), neither gets up */
		pl_w->ukemi_flag = -1 ;
		if( mod_ultimate( 60 ) && pl_w->pl_sw_new & KEY_UP ){	/* FIGHTERZ: up flips up into the air */
			pl_w->jump_dir = -1 ;
			pl_act_set( pl_w, N_AIR_RECOVER ) ;
			pl_w->pos.y = pl_w->ground_y ;
			pl_w->spd.x = 0.0f ;
			pl_w->acc.x = 0.0f ;
			pl_w->spd.y = DOT_Y( 13.0f ) ;
			pl_w->acc.y = -1.4732143f ;
			mod_fz_set( pl_w, 2, 21 ) ;
			return ;
		}
		if( mod_ultimate( 60 ) && !( pl_w->pl_sw_new & ( KEY_FORWARD | KEY_BACK ) ) ){	/* FIGHTERZ: down lies there */
			pl_w->pl_stance = STANCE_DOWN ;
			pl_char_set( pl_w, Char_Damage, 31 ) ;
			mod_fz_set( pl_w, 3, 0 ) ;
			return ;
		}
		pl_w->jump_dir = pl_w->pl_sw_new & KEY_BACK ? 1 : pl_w->pl_sw_new & KEY_FORWARD ? 0 : -1 ;
		if( mod_ultimate( 60 ) ) mod_fz_set( pl_w, 1, 21 ) ;
	}
	if( pl_w->jump_dir == 0 ){
		if( pl_w->cpu_flag ) pl_w->char_no.b.no = ( Sys->game_timer0 & 1 ) + 1 ;
		if( pl_w->cpu_flag ) no = Rnd() & 1 ;
		else no = pl_w->atck_level ;
		pl_w->char_no.b.no = no + 1 ;
		pl_w->char_no.b.no = 2 ;
	} else if( pl_w->jump_dir == 1 ) pl_w->char_no.b.no = 3 ;
	pl_char_set( pl_w, Char_Get_Up, pl_w->char_no.b.no ) ;
}

Uint16 guard_cmd_data[2] = { 0xffff, 0xffff } ;	/* the command data a guard starts with: none */

/*==============================================================*/
static void act_guard( PLAYER_WORK *pl_w )
{
	pl_dir_set( pl_w ) ;
	pl_brake_set( pl_w ) ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.y = 0.0f ;
	if( sjump_ck( pl_w ) ) return ;
	pl_w->guard_back_flag = 0 ;
	if( pl_w->old_act_st != N_GUARD && pl_w->old_act_st != N_AIR_GUARD ){
		pl_w->guard_timer = 0 ;
		pl_w->spd.x = 0.0f ;
		pl_w->acc.x = 0.0f ;
	}
	pl_w->hit_data_adrs = 0 ;
	pl_w->step_adrs = guard_cmd_data ;
	if( pl_w->pl_stance != STANCE_CROUCH ){
		pl_w->char_no.b.no = 0 ;
		pl_w->pl_stance = STANCE_STAND ;
	} else {
		pl_w->char_no.b.no = 4 ;
		pl_w->pl_stance = STANCE_CROUCH ;
	}
	pl_char_set( pl_w, Char_Guard, pl_w->char_no.b.no ) ;
}

/*==============================================================*/
static void act_air_guard( PLAYER_WORK *pl_w )
{
	pl_dir_set( pl_w ) ;
	pl_w->pl_stance = STANCE_AIR ;
	pl_w->guard_back_flag = 0 ;
	if( !pl_w->fly_flag && pl_w->acc.y > -0.066964284f ) pl_w->acc.y = -DOT_Y( 0.375f ) ;
	if( pl_w->old_act_st != N_GUARD && pl_w->old_act_st != N_AIR_GUARD ) pl_w->guard_timer = 0 ;
	pl_char_set( pl_w, Char_Air_Guard, 0 ) ;
}

/*==============================================================*/
static void act_nml_atck( PLAYER_WORK *pl_w )
{
}

/*==============================================================*/
static void act_special( PLAYER_WORK *pl_w )
{
}

/*==============================================================*/
static void act_win( PLAYER_WORK *pl_w )
{
	Uint8 type ;
	Sint8 win ;

	pl_tlocal_init( pl_w ) ;
	win = vs_sys_work.winner_id ;
	if( win < 0 ) type = 4 ;
	else {
		type = 0 ;
		if( win != pl_w->pl_no ) type ++ ;
		if( vs_sys_work.time_over ) type += 2 ;
	}
	pl_w->type = type ;
	pl_w->pl_stance = STANCE_STAND ;
}

/*==============================================================*/
static void act_down( PLAYER_WORK *pl_w )
{
	pl_w->pl_stance = STANCE_DOWN ;
	pl_w->spd.x = 0.0f ;
	pl_w->spd.y = 0.0f ;
	pl_w->acc.x = 0.0f ;
	pl_w->acc.y = 0.0f ;
	pl_w->dm_flag = -128 ;
	pl_w->catch_ng_timer = 0 ;
	if( vs_sys_work.vs_st < VS_END_WAIT && !pl_w->ko_flag ){
		pl_w->catch_ng_timer = 2 ;
		pl_w->dm_flag = 0 ;
	}
	if( !pl_w->down_timer ){
		pl_w->down_timer = pl_w->dm_down_time ;
		if( !pl_w->renda_cnt ) pl_w->renda_cnt = 10 ;
	}
	if( ( Sint8 )pl_w->down_hit_flag < 0 ) pl_w->down_timer = 0 ;
	if( !pl_w->vital_new ) combo_reset( pl_w ) ;
	pl_char_set( pl_w, Char_Damage, 31 ) ;
}

/*==============================================================*/
static void act_escape( PLAYER_WORK *pl_w )
{
	pl_color_set( pl_w, 1 ) ;
	pl_dir_set( pl_w ) ;
	if( !pl_w->type ){
		if( pl_w->pos.y < pl_w->ground_y + DOT_Y( 32.0f ) ) pl_w->pos.y = pl_w->ground_y ;
		pl_w->pl_stance = STANCE_AIR ;
		pl_w->sjump_cnt = 0 ;
		pl_w->sjump_flag = 0 ;
		pl_w->jump_com_cnt = 0 ;
		pl_w->jump_dash_cnt = 0 ;
		pl_w->jump_atk_cnt = JATK_ONE ;
		pl_w->air_jump_cnt = 0 ;
		pl_w->spd.x = DOT_X( 7.0f ) ;
		if( pl_w->disp_dir ) pl_w->spd.x = -pl_w->spd.x ;
		pl_w->acc.x = 0.0f ;
		pl_w->spd.y = DOT_Y( 5.5f ) ;
		pl_w->acc.y = -DOT_Y( 0.25f ) ;
		pl_w->jump_dir = 1 ;
		pl_char_set( pl_w, Char_Damage, 32 ) ;
	} else {
		pl_w->pos.y = pl_w->ground_y ;
		pl_w->pl_stance = STANCE_CROUCH ;
		pl_w->sjump_cnt = 0 ;
		pl_w->sjump_flag = 0 ;
		pl_w->jump_com_cnt = 0 ;
		pl_w->jump_dash_cnt = 0 ;
		pl_w->spd.x = DOT_X( 8.0f ) ;
		pl_w->acc.x = -1.25f ;
		if( pl_w->disp_dir ){
			pl_w->spd.x = -pl_w->spd.x ;
			pl_w->acc.x = -pl_w->acc.x ;
		}
		pl_w->spd.y = 0.0f ;
		pl_w->acc.y = 0.0f ;
		pl_char_set( pl_w, Char_Damage, 33 ) ;
		pl_land_ef_set( pl_w ) ;
	}
}

/*==============================================================*/
static void act_change( PLAYER_WORK *pl_w )
{
	switch( pl_w->change_type ){
	case 0:
		break ;
	}
}

/*==============================================================*/
static void act_cmd_atck( PLAYER_WORK *pl_w )
{
}

/*==============================================================*/
/*			A jump started high enough off the ground goes		*/
/*			on as a super jump's fall							*/
/*==============================================================*/
static Uint8 sjump_ck( PLAYER_WORK *pl_w )
{
	if( pl_w->pos.y - pl_w->ground_y < DOT_Y( 32.0f ) ){
		pl_w->pos.y = pl_w->ground_y ;
		return 0 ;
	} else {
		pl_sjump_ret( pl_w ) ;
		return 1 ;
	}
}

/****************************************************************/
/*			The partner's command check, while it waits off		*/
/*			the screen											*/
/****************************************************************/
void pl_wait_com_ck( PLAYER_WORK *pl_w )
{
	pl_w->change_req = 0 ;
	if( !( vs_sys_work.ctrl_flag & CTRL_WALK ) && !pl_w->team_no ) mod_com_ck( pl_w ) ;	/* mediums mod */
}

/*==============================================================*/
/*			A character alone (TEAM SIZE 1) cancels its hyper	*/
/*			combo into another of its own, up to three in a		*/
/*			chain as a team's									*/
/*==============================================================*/
static void solo_hyper_ck( PLAYER_WORK *pl_w )
{
	if( pl_w->routine_1 != PL_NORM ) return ;
	if( vs_sys_work.hyper_cnt[pl_w->pl_no] >= 3 ) return ;
	/* only a button pressed after this hyper combo began: the press that started it (Sentinel's Hard Drive and Plasma
	   Storm are both down, down-forward, forward + 2 punches) was still in the command work, so an air Hard Drive
	   started a Plasma Storm on landing by itself */
	if( !( pl_w->pl_sw_new & ~pl_w->pl_sw_old & KEY_NML ) ) return ;
	{	/* asked as a waiting partner would be: standing, free to start one */
		Uint8 act = pl_w->act_st, r1 = pl_w->routine_1, stance = pl_w->pl_stance ;
		Uint8 sp = pl_w->sp_ng_timer, ng = pl_w->atck_ng_timer ;
		Uint32 cg = pl_w->cg_atck_flag ;
		Float y = pl_w->pos.y ;
		int ok ;

		pl_w->act_st = N_STAND ;
		pl_w->routine_1 = PL_NORM ;
		pl_w->pl_stance = STANCE_STAND ;
		pl_w->sp_ng_timer = pl_w->atck_ng_timer = 0 ;
		pl_w->cg_atck_flag = 0 ;
		pl_w->pos.y = pl_w->ground_y ;
		ok = ( ( int (*)( PLAYER_WORK * ) )pl_w->pl_tbl[TBL_DELAY_CK] )( pl_w ) ;
		pl_w->act_st = act ;
		pl_w->routine_1 = r1 ;
		pl_w->pl_stance = stance ;
		pl_w->sp_ng_timer = sp ;
		pl_w->atck_ng_timer = ng ;
		pl_w->cg_atck_flag = cg ;
		pl_w->pos.y = y ;
		if( !ok ) return ;
	}
	pl_w->dm_flag = 0 ;
	pl_w->catch_ng_timer = 3 ;
	/* drops to the ground, where a partner would arrive, and starts it there */
	pl_w->delay_flag = 0 ;
	pl_w->delay_timer = 0 ;
	pl_w->hit_stop = 0 ;
	pl_w->fly_flag = 0 ;
	pl_w->rot[2] = 0 ;
	pl_w->scale = pl_w->pl_scale ;
	pl_w->alpha = 1.0f ;
	pl_w->spd.x = pl_w->spd.y = 0.0f ;
	pl_w->acc.x = 0.0f ;
	pl_w->acc.y = -DOT_Y( 0.75f ) ;
	pl_dir_set( pl_w ) ;
	pl_w->routine_1 = PL_NORM ;
	pl_w->routine_2 = pl_w->routine_3 = 0 ;
	act_st_set( pl_w, N_CHANGE ) ;
	pl_w->change_type = 8 ;			/* as a partner's in a hyper combo switch */
	pl_w->team_type = 6 ;			/* counted and scaled as the chain's next */
	pl_hyper_lvup_flash( pl_w ) ;	/* the pause, the portrait and the background */
}

/****************************************************************/
/*			During a hyper combo, the next partner may join		*/
/*			in with a delayed hyper combo of its own			*/
/****************************************************************/
void pl_delay_hyper_ck( PLAYER_WORK *pl_w )
{
	PLAYER_WORK *ew ;
	int duo ;

	if( pl_w->act_st != N_SUPER ) return ;
	if( pl_w->change_req ) return ;
	if( vs_sys_work.ctrl_flag & CTRL_WALK ) return ;
	if( pl_w->routine_1 == PL_CATCH ){	/* mediums mod: no hyper combo switch out of a throw, team or alone */
		pl_w->delay_flag = 0 ;
		return ;
	}
	if( mod_team_size[pl_w->pl_no] == 1 ){	/* mediums mod */
		solo_hyper_ck( pl_w ) ;
		return ;
	}
	ew = vs_sys_work.team_w[pl_w->pl_no][1] ;
	/* mediums mod: a team of two has no third player, so the first comes back for the third hyper combo,
	   even while still on the way out */
	duo = mod_team_size[pl_w->pl_no] == 2 ;
	if( ( duo ? vs_sys_work.hyper_cnt[pl_w->pl_no] < 3 : !( vs_sys_w->hyper_bit[ew->pl_no] & 1 << ew->work_no / 2 ) )
	 && ( !ew->be_flag || ( duo && ew->act_st == N_CHANGE && ew->change_type == 2 ) )
	 && ew->vital_new > 0 && !ew->vital_red_wait ){
		ew->pl_new_lvbt = pl_w->pl_new_lvbt ;
		ew->pl_now_lvbt = pl_w->pl_now_lvbt ;
		ew->pl_last_lvbt = pl_w->pl_last_lvbt ;
		ew->pl_old_lvbt = pl_w->pl_old_lvbt ;
		ew->pl_old2_lvbt = pl_w->pl_old2_lvbt ;
		ew->pl_sw_new = pl_w->pl_sw_new ;
		ew->pl_sw_now = pl_w->pl_sw_now ;
		ew->pl_sw_old = pl_w->pl_sw_old ;
		{	/* mediums mod: a duo's partner may still be jumping out, so ask it as one waiting on the ground */
			Uint8 act = ew->act_st, r1 = ew->routine_1, stance = ew->pl_stance ;
			Uint8 sp = ew->sp_ng_timer, ng = ew->atck_ng_timer ;
			Uint32 cg = ew->cg_atck_flag ;
			Float y = ew->pos.y ;
			int ok ;

			if( duo ){
				ew->act_st = N_STAND ;
				ew->routine_1 = PL_NORM ;
				ew->pl_stance = STANCE_STAND ;
				ew->sp_ng_timer = ew->atck_ng_timer = 0 ;
				ew->cg_atck_flag = 0 ;
				ew->pos.y = ew->ground_y ;
			}
			ok = ( ( int (*)( PLAYER_WORK * ) )ew->pl_tbl[TBL_DELAY_CK] )( ew ) ;
			ew->act_st = act ;
			ew->routine_1 = r1 ;
			ew->pl_stance = stance ;
			ew->sp_ng_timer = sp ;
			ew->atck_ng_timer = ng ;
			ew->cg_atck_flag = cg ;
			ew->pos.y = y ;
			if( ok ){
				pl_w->change_req = 6 ;
				pl_w->partner_no = 1 ;
			}
		}
	}
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "pl_act.c" End of File	*/
