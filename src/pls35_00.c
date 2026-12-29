/* Blackheart's player effect 00: a copy of his sprite that follows him, shows the animation his
   frames ask for, and goes when it ends. Four types, set by his throws. Mediums mod: and two
   more for his grab, the head of Mephisto (4) and the fire it breathes (5). */
#include "player.h"
#include "vec.h"
#include "hit_work.h"
#include "effect.h"
#include "work.h"
#include "pl_char.h"
#include "sound.h"
#include "pl35_def.h"

static void pls35_00_main( PLAYER_WORK *ew );
extern void dm_ef2_set( PLAYER_WORK *pl_w ) ;	/* mediums mod: dm_ef2.c, the sparks of a fire hit */

/****************************************************************/
PLAYER_WORK *pls35_00_set( PLAYER_WORK *pl_w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, CHAIN_PLS, LIST_TOP ) ) ){
		ew->jmp_addr = pls35_00_main ;
		ew->master_w = pl_w ;
		ew->pl_type = pl_w->pl_type ;
		ew->type = type ;
		ew->ef_no = 0x3500 ;
		ew->pos.x = pl_w->pos.x ;
		ew->pos.y = pl_w->pos.y ;
		ew->timer0 = pl_w->char_no.w ;
	}
	return ew ;
}

static void pls35_00_init( PLAYER_WORK *ew );
static void pls35_00_move( PLAYER_WORK *ew );
static void pls35_00_end( PLAYER_WORK *ew );
static void pls35_00_free( PLAYER_WORK *ew );

/*==============================================================*/
static void pls35_00_main( PLAYER_WORK *ew )
{
	static void ( *pls35_00_jmp[] )( PLAYER_WORK *ew ) = {
		pls35_00_init, pls35_00_move, pls35_00_end, pls35_00_free,
	} ;
	PLAYER_WORK *w = ew ;

	pls35_00_jmp[w->routine_0]( w ) ;
}

static void pls35_00_p_catch_init( PLAYER_WORK *ew );
static void pls35_00_k_catch_init( PLAYER_WORK *ew );
static void pls35_00_k_throw_init( PLAYER_WORK *ew );
static void pls35_00_j_throw_init( PLAYER_WORK *ew );
static void pls35_00_head_init( PLAYER_WORK *ew ) ;	/* mediums mod */
static void pls35_00_fire_init( PLAYER_WORK *ew ) ;

/*==============================================================*/
static void pls35_00_init( PLAYER_WORK *ew )
{
	static void ( *pls35_00_init_jmp[] )( PLAYER_WORK *ew ) = {
		pls35_00_p_catch_init, pls35_00_k_catch_init, pls35_00_k_throw_init, pls35_00_j_throw_init,
		pls35_00_head_init, pls35_00_fire_init,
	} ;
	PLAYER_WORK *pl_w = ew->master_w ;

	ew->routine_0 ++ ;
	CHAR_PART_COPY( ew, pl_w ) ;
	ew->disp_flag = 1 ;
	ew->pl_no = pl_w->pl_no ;
	ew->pl_type = pl_w->pl_type ;
	ew->scale.x = pl_w->scale.x ;
	ew->scale.y = pl_w->scale.y ;
	ew->atck_level = pl_w->atck_level ;
	ew->work_no = pl_w->work_no ;
	ew->col_cnt = pl_w->col_cnt ;
	ew->scale = pl_w->scale ;
	ew->prio = pl_w->prio ;
	pls35_00_init_jmp[ew->type]( ew ) ;
}

/*==============================================================*/
static void pls35_00_p_catch_init( PLAYER_WORK *ew )
{
	ew->prio = 11 ;
	pl_char_set( ew, Char_Effect, 3 ) ;
}

/*==============================================================*/
static void pls35_00_k_catch_init( PLAYER_WORK *ew )
{
	ew->prio = 11 ;
	ew->dir = 0 ;
	pl_char_set( ew, Char_Effect, 7 ) ;
}

/*==============================================================*/
static void pls35_00_k_throw_init( PLAYER_WORK *ew )
{
	Float x ;

	ew->prio = 11 ;
	x = DOT_X( 142.0f ) ;
	if( !ew->disp_dir ) x = -DOT_X( 142.0f ) ;
	ew->pos.x += x ;
	ew->pos.y += DOT_Y( 75.0f ) ;
	pl_char_set( ew, Char_Effect, 8 ) ;
}

/*==============================================================*/
static void pls35_00_j_throw_init( PLAYER_WORK *ew )
{
	Float x ;

	ew->prio = 11 ;
	x = DOT_X( 97.0f ) ;
	if( !ew->disp_dir ) x = -DOT_X( 97.0f ) ;
	ew->pos.x += x ;
	ew->pos.y += 210.0f ;
	pl_char_set( ew, Char_Effect, 8 ) ;
}

/*==============================================================*/
/*			mediums mod: the head comes in from the side that	*/
/*			he faces, 40 dots past the edge of the screen		*/
/*==============================================================*/
static void pls35_00_head_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w = ew->master_w ;
	Float x ;

	x = 320.0f + DOT_X( 40.0f ) ;
	if( !pl_w->pl_dir ) x = -x ;
	pl_char_set( ew, Char_Effect, 3 ) ;
	ew->pos.x = scr_work.eye[0].x + x ;
	ew->pos.y = pl_w->ground_y + DOT_Y( 138.0f ) ;
	ew->disp_dir = ew->pl_dir = pl_w->pl_dir ^ 1 ;
	ew->prio = 0 ;	/* in front of everyone; the fire, set later at the top of the list, is just behind it */
	ew->spr_no = PL35_SPR_HEAD ;
	ew->timer0 = 16 ;
}

/*==============================================================*/
/*			Its fire, from where it is (sub_type 0: going		*/
/*			round, 1: dying down)								*/
/*==============================================================*/
static void pls35_00_fire_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *hw = ew->ef_w ;

	pl_char_set( ew, Char_Effect, 3 ) ;
	ew->pos.x = hw->pos.x ;
	ew->pos.y = hw->pos.y ;
	ew->disp_dir = ew->pl_dir = hw->disp_dir ;
	ew->prio = 0 ;
	ew->spr_no = PL35_SPR_FIRE ;
	mvc1_snd_req( 0x15d ) ;	/* Yoga Inferno's, of the game he is from */
	ew->timer0 = 0 ;
	ew->sub_type = 0 ;
}

static void pls35_00_p_catch_move( PLAYER_WORK *ew );
static void pls35_00_k_catch_move( PLAYER_WORK *ew );
static void pls35_00_throw_move( PLAYER_WORK *ew );
static void pls35_00_head_move( PLAYER_WORK *ew ) ;	/* mediums mod */
static void pls35_00_fire_move( PLAYER_WORK *ew ) ;

/*--------------------------------------------------------------*/
static void pls35_00_move( PLAYER_WORK *ew )
{
	static void ( *pls35_00_move_jmp[] )( PLAYER_WORK *ew ) = {
		pls35_00_p_catch_move, pls35_00_k_catch_move, pls35_00_throw_move, pls35_00_throw_move,
		pls35_00_head_move, pls35_00_fire_move,
	} ;

	pls35_00_move_jmp[ew->type]( ew ) ;
}

/*==============================================================*/
static void pls35_00_p_catch_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w = ew->master_w ;

	pl_char_move( ew ) ;
	if( pl_w->char_no.s != ew->timer0 ) pls35_00_end( ew ) ;
}

/*==============================================================*/
static void pls35_00_k_catch_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w = ew->master_w ;

	ew->pos.x = pl_w->pos.x ;
	ew->pos.y = pl_w->pos.y ;
	if( !pl_w->cg_type ){
		pls35_00_end( ew ) ;
	} else if( ( ew->dir == pl_w->cg_type ) & 1 ){
		ew->dir = pl_w->cg_type & 1 ;
		ew->cg_ctr = 1 ;
		pl_char_move( ew ) ;
	}
}

/*==============================================================*/
static void pls35_00_throw_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w = ew->master_w ;

	if( !ew->routine_1 ){
		if( pl_w->char_no.s != ew->timer0 ){
			ew->routine_1 ++ ;
			pl_char_set( ew, Char_Effect, 9 ) ;
		}
		pl_char_move( ew ) ;
	}else{
		if( pl_char_move( ew ) < 0 ) pls35_00_end( ew ) ;
	}
}

/*==============================================================*/
/*			mediums mod: in, still while it breathes, and out	*/
/*==============================================================*/
static void pls35_00_head_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w = ew->master_w ;
	PLAYER_WORK *fw ;
	Float x ;

	ew->disp_flag = 1 ;
	if( pl_w->routine_1 == PL_DAMAGE ){
		pls35_00_end( ew ) ;
		return ;
	}
	x = 0.0f ;
	if( ew->routine_1 == 0 ) x = DOT_X( 6.0f ) ;
	if( ew->routine_1 == 2 ) x = -DOT_X( 16.0f ) ;
	ew->pos.x += ew->disp_dir ? x : -x ;
	if( -- ew->timer0 ) return ;
	switch( ew->routine_1 ++ ){
	case 0:
		ew->timer0 = 0x60 ;
		if( ( fw = pls35_00_set( pl_w, 5 ) ) ) fw->ef_w = ew ;
		break ;
	case 1:
		ew->timer0 = 0x18 ;
		break ;
	default:
		pls35_00_end( ew ) ;
		break ;
	}
}

/*==============================================================*/
static void pls35_00_fire_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w = ew->master_w ;
	PLAYER_WORK *em = pl_w->catch_w ;

	ew->disp_flag = 1 ;
	if( pl_w->routine_1 == PL_DAMAGE ){
		pls35_00_end( ew ) ;
		return ;
	}
	if( !ew->sub_type ){
		if( em && em->routine_1 == PL_CAUGHT ){
			em->dm_elem = 2 ;
			em->dm_elem_now = 2 ;
			if( !ew->timer0 ) dm00_03_set( em ) ;	/* the opponent burns */
			else if( !( ew->timer0 & 15 ) ) dm_ef2_set( em ) ;
		}
		ew->spr_no = ew->timer0 < 4 ? PL35_SPR_FIRE : PL35_SPR_FIRE + 1 + ( ( ew->timer0 >> 2 ) - 1 ) % 5 ;	/* the first only once */
		if( ++ ew->timer0 >= 0x40 ){
			ew->sub_type = 1 ;
			ew->timer0 = 0 ;
		}
		return ;
	}
	ew->spr_no = PL35_SPR_FIRE_END + ( ew->timer0 >> 1 ) ;
	if( ++ ew->timer0 >= 10 ) pls35_00_end( ew ) ;
}

/*--------------------------------------------------------------*/
static void pls35_00_end( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
	Push_work( ew ) ;
}

/*--------------------------------------------------------------*/
static void pls35_00_free( PLAYER_WORK *ew )
{
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
	Push_work( ew ) ;
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "pls35_00.c" End of File	*/
