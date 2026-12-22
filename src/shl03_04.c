/* Mediums mod: Morrigan's Eternal Slumber (s_pl03.c's sp_slumber), from the first Marvel vs. Capcom: the heart she blows,
   and the curtain that closes on the two of them. This game kept every picture of both (sprites 903 to 930), but none of
   the code. PL03_LOCAL_W's slumber says how far it is. */
#include "player.h"
#include "vec.h"
#include "scr.h"
#include "hit_work.h"
#include "work.h"
#include "hit.h"
#include "effect.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_char.h"
#include "pl_color.h"
#include "pl03_def.h"

#define SLUM_LINE	2	/* the palette line that the heart's and the curtain's pictures use */
#define PRIO_OVER	0	/* in front of the players */
#define PRIO_BACK	14	/* and behind them */

static void shl03_04_heart( PLAYER_WORK *ew );
static void shl03_04_curtain( PLAYER_WORK *ew );
static void shl03_04_curtain_set( PLAYER_WORK *pl_w );
static void shl03_04_bed( PLAYER_WORK *ew );
static void shl03_04_beat( PLAYER_WORK *ew );

/* that game's colours for the line */
static const Uint16 heart_col[16] = {
	0x0000, 0xffff, 0xffce, 0xff9c, 0xff59, 0xff16, 0xff00, 0xff9b, 0xff7a, 0xff7a, 0xff7a, 0xff8a, 0xff8a, 0xff8a, 0xff8b, 0xff9b,
} ;
static const Uint16 dark_col[16] = {
	0x0000, 0xf800, 0xfa01, 0xfc02, 0xff13, 0xffac, 0xffbc, 0xff9b, 0xff7a, 0xff7a, 0xff7a, 0xff8a, 0xff8a, 0xff8a, 0xff8b, 0xff9b,
} ;
static const Uint16 lit_col[16] = {
	0x0000, 0xf800, 0xfa01, 0xfc02, 0xff13, 0xffac, 0xffbc, 0xffef, 0xff9b, 0xff9b, 0xffac, 0xffbc, 0xffcd, 0xffce, 0xffde, 0xffef,
} ;

/*==============================================================*/
static void slum_col_set( PLAYER_WORK *pl_w, const Uint16 *src )
{
	COL_WORK *col = &col_work[pl_w->col_no + SLUM_LINE] ;
	int i ;

	for( i = 0 ; i < 16 ; i ++ ) col->col[i] = src[i] ;
	col->trans_flag = 1 ;
}

/*==============================================================*/
/*			Whether she is still doing it						*/
/*==============================================================*/
static int slum_ck( PLAYER_WORK *pl_w )
{
	return pl_w->routine_1 == PL_NORM && pl_w->act_st == N_SUPER && pl_w->pl_sp_type == pl03_sp_slumber ;
}

/*==============================================================*/
static void slum_part_copy( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	CHAR_PART_COPY( ew, pl_w ) ;
	ew->disp_flag = 1 ;
	ew->pl_no = pl_w->pl_no ;
	ew->pl_type = pl_w->pl_type ;
	ew->atck_level = pl_w->atck_level ;
	ew->work_no = pl_w->work_no ;
	ew->col_cnt = pl_w->col_cnt ;
	ew->scale = pl_w->scale ;
	ew->prio = pl_w->prio ;
}

/****************************************************************/
/*			The heart: 0 if no work was free					*/
/****************************************************************/
int shl03_04_heart_set( PLAYER_WORK *pl_w )
{
	PLAYER_WORK *ew ;

	if( !( ew = work_get( 0, CHAIN_SHL, LIST_END ) ) ) return 0 ;
	ew->jmp_addr = shl03_04_heart ;
	ew->master_w = pl_w ;
	ew->pl_type = pl_w->pl_type ;
	ew->type = 0 ;
	ew->sub_type = 0 ;
	ew->ef_no = SPR_SHARE_EF ;	/* its cells share their tiles (sprite.c) */
	return 1 ;
}

/*==============================================================*/
static void heart_init( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	ew->routine_0 ++ ;
	slum_part_copy( ew, pl_w ) ;
	BODY_SIZE_SET( ew, 0x10101414 ) ;
	ew->atck_flag = HIT_ON | HIT_SHOT ;
	ew->dm_flag = HIT_ON | HIT_SHOT ;
	ew->atck_no = pl03_at_slumber_heart ;
	HIT_RESET( ew ) ;
	ew->pos.x = pl_w->pos.x + ( ew->disp_dir ? DOT_X( 16.0f ) : -DOT_X( 16.0f ) ) ;
	ew->pos.y = pl_w->pos.y + DOT_Y( 80.0f ) ;
	ew->spd.x = ew->disp_dir ? DOT_X( 4.0f ) : -DOT_X( 4.0f ) ;
	ew->spd.y = 0.0f ;
	ew->acc.x = ew->acc.y = 0.0f ;
	pl_char_set( ew, Char_Mori_Mod, MORI_HEART ) ;
}

/*==============================================================*/
/*			It flies until it catches him, hits anything else	*/
/*			or leaves the screen								*/
/*==============================================================*/
static void heart_fly( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	PL03_LOCAL_W *lw = ( PL03_LOCAL_W * )pl_w->tlocal ;
	PLAYER_WORK *em_w ;

	if( !scr_in_x_ck( ew ) ){
		lw->slumber = SLUM_MISS ;
		ew->routine_0 = 3 ;
		return ;
	}
	if( ew->hit_flag || ew->hit_box_no ){
		lw->slumber = SLUM_MISS ;
		if( pl_sp_catch_ck( ew ) ){
			em_w = ew->em_w ;
			lw->slumber = SLUM_CATCH ;
			lw->em_w = em_w ;
			ew->sub_type = 1 ;
			pl_w->catch_no = CATCH_ESC2_NG | CATCH_ESC_NG | 6 ;
			pl_sp_catch_set( pl_w, em_w ) ;
			scr_excep_set( pl_w, 5, 5 ) ;
		}
		ew->routine_0 ++ ;
		pl_char_set( ew, Char_Mori_Mod, MORI_HEART_HIT ) ;
		return ;
	}
	ew->pos.x += ew->spd.x ;
	pl_char_move( ew ) ;
	hit_work_set( ew ) ;
}

/*==============================================================*/
/*			It bursts, and then the curtain comes				*/
/*==============================================================*/
static void heart_burst( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	if( pl_char_move( ew ) < 0 ){
		if( ew->sub_type ) shl03_04_curtain_set( pl_w ) ;
		ew->routine_0 ++ ;
	}
}

/*==============================================================*/
static void shl03_04_heart( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w = ew->master_w ;

	if( ew->routine_0 && !slum_ck( pl_w ) && ( ew->sub_type || ew->routine_0 == 1 ) ) ew->routine_0 = 3 ;	/* she was hit */
	ew->sub_prio = -6 ;
	switch( ew->routine_0 ){
	case 0 :
		heart_init( ew, pl_w ) ;
		slum_col_set( pl_w, heart_col ) ;
		break ;
	case 1 :
		slum_col_set( pl_w, heart_col ) ;
		heart_fly( ew, pl_w ) ;
		break ;
	case 2 :
		slum_col_set( pl_w, heart_col ) ;
		heart_burst( ew, pl_w ) ;
		break ;
	case 3 :
		ew->disp_flag = 0 ;
		ew->routine_0 ++ ;
		if( ew->sub_type && slum_ck( pl_w ) ) break ;	/* the curtain has the line now */
		pl_color_set( pl_w, PC_DEFAULT ) ;
		break ;
	case 4 :
		Push_work( ew ) ;
		break ;
	}
}

/*==============================================================*/
static void shl03_04_curtain_set( PLAYER_WORK *pl_w )
{
	PL03_LOCAL_W *lw = ( PL03_LOCAL_W * )pl_w->tlocal ;
	PLAYER_WORK *ew ;

	if( !( ew = work_get( 0, CHAIN_PLS, LIST_END ) ) ){
		lw->slumber = SLUM_SHUT ;	/* no work free: the scene without its curtain */
		return ;
	}
	ew->jmp_addr = shl03_04_curtain ;
	ew->master_w = pl_w ;
	ew->pl_type = pl_w->pl_type ;
	ew->type = 1 ;
	ew->sub_type = 0 ;
	ew->ef_no = SPR_SHARE_EF ;	/* its cells share their tiles (sprite.c) */
}

/*==============================================================*/
/*			It covers the screen wherever the camera is. It		*/
/*			goes behind the two of them while they are lit		*/
/*==============================================================*/
static void curtain_pos_set( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	PL03_LOCAL_W *lw = ( PL03_LOCAL_W * )pl_w->tlocal ;
	Float k = scr_work.eye[0].z / 812.3573f * 1.03f ;	/* pl_disp's scale by the camera's distance, and a little over */

	ew->pos.x = scr_work.eye[0].x ;
	ew->pos.y = scr_work.center_y ;
	ew->pos.z = pl_w->pos.z ;
	ew->scale.x = k * 1.1f ;	/* the camera moves on after this */
	ew->scale.y = k * 1.03f ;
	ew->disp_dir = 0 ;
	if( ew->routine_0 == 2 && lw->slumber == SLUM_LIT ){
		ew->prio = PRIO_BACK ;
		ew->sub_prio = 100 ;
		slum_col_set( pl_w, lit_col ) ;
	} else {
		ew->prio = PRIO_OVER ;
		ew->sub_prio = -100 ;
		slum_col_set( pl_w, dark_col ) ;
	}
}

/*==============================================================*/
static void shl03_04_curtain( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w = ew->master_w ;
	PL03_LOCAL_W *lw = ( PL03_LOCAL_W * )pl_w->tlocal ;

	if( ew->routine_0 && ew->routine_0 < 3 && !slum_ck( pl_w ) ) ew->routine_0 = 4 ;	/* she left it early */
	switch( ew->routine_0 ){
	case 0 :	/* it closes */
		ew->routine_0 ++ ;
		slum_part_copy( ew, pl_w ) ;
		pl_char_set( ew, Char_Mori_Mod, MORI_CURTAIN_CLOSE ) ;
		curtain_pos_set( ew, pl_w ) ;
		break ;
	case 1 :
		if( pl_char_move( ew ) < 0 ){
			ew->routine_0 ++ ;
			lw->slumber = SLUM_SHUT ;
			pl_char_set( ew, Char_Mori_Mod, MORI_CURTAIN_SHUT ) ;
		}
		curtain_pos_set( ew, pl_w ) ;
		break ;
	case 2 :	/* the scene */
		pl_char_move( ew ) ;
		if( lw->slumber == SLUM_OPEN ){
			ew->routine_0 ++ ;
			pl_char_set( ew, Char_Mori_Mod, MORI_CURTAIN_OPEN ) ;
		}
		curtain_pos_set( ew, pl_w ) ;
		break ;
	case 3 :	/* it opens, whatever she does by then */
		if( pl_char_move( ew ) < 0 ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
			break ;
		}
		curtain_pos_set( ew, pl_w ) ;
		break ;
	case 4 :
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		pl_color_set( pl_w, PC_DEFAULT ) ;
		break ;
	case 5 :
		Push_work( ew ) ;
		break ;
	}
}

/****************************************************************/
/*			Lilith and the bats that she and Morrigan lie on	*/
/****************************************************************/
void shl03_04_bed_set( PLAYER_WORK *pl_w )
{
	PLAYER_WORK *ew ;
	int i ;

	for( i = 0 ; i < 3 ; i ++ ){
		if( !( ew = work_get( 0, CHAIN_PLS, LIST_END ) ) ) return ;
		ew->jmp_addr = shl03_04_bed ;
		ew->master_w = pl_w ;
		ew->pl_type = pl_w->pl_type ;
		ew->type = 2 ;
		ew->sub_type = i ;
	}
}

/*==============================================================*/
/*			They are there while she blows it, from when she	*/
/*			leans back											*/
/*==============================================================*/
static void shl03_04_bed( PLAYER_WORK *ew )
{
	static const struct { Sint16 no, y, sub_prio ; } bed_tbl[3] = {
		{ MORI_LILITH, 0, -4 }, { MORI_BED_BACK, -16, 16 }, { MORI_BED_FRONT, -16, -16 },
	} ;
	PLAYER_WORK *pl_w = ew->master_w ;

	if( ew->routine_0 && ( !slum_ck( pl_w ) || pl_w->char_no.b.no != MORI_SLUM_RISE ) ){
		if( ew->routine_0 == 3 ){
			Push_work( ew ) ;
			return ;
		}
		ew->disp_flag = 0 ;
		ew->routine_0 = 3 ;
		return ;
	}
	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		slum_part_copy( ew, pl_w ) ;
		ew->disp_flag = 0 ;
		pl_char_set( ew, Char_Mori_Mod, bed_tbl[ew->sub_type].no ) ;
		return ;
	case 1 :
		if( !pl_w->cg_flag1 ) return ;
		ew->routine_0 ++ ;
		ew->disp_flag = 1 ;
		break ;
	case 2 :
		pl_char_move( ew ) ;
		break ;
	default :	/* she did it again before this went */
		Push_work( ew ) ;
		return ;
	}
	ew->pos = pl_w->pos ;
	ew->pos.y += DOT_Y( bed_tbl[ew->sub_type].y ) ;
	ew->disp_dir = pl_w->disp_dir ;
	ew->scale = pl_w->scale ;
	ew->prio = pl_w->prio ;
	ew->sub_prio = bed_tbl[ew->sub_type].sub_prio ;
}

/****************************************************************/
/*			The four small hearts over the curtain				*/
/****************************************************************/
void shl03_04_beat_set( PLAYER_WORK *pl_w )
{
	PLAYER_WORK *ew ;
	int i ;

	for( i = 0 ; i < 4 ; i ++ ){
		if( !( ew = work_get( 0, CHAIN_PLS, LIST_END ) ) ) return ;
		ew->jmp_addr = shl03_04_beat ;
		ew->master_w = pl_w ;
		ew->pl_type = pl_w->pl_type ;
		ew->type = 3 ;
		ew->sub_type = i ;
		ew->ef_no = SPR_SHARE_EF ;
	}
}

/*==============================================================*/
static void shl03_04_beat( PLAYER_WORK *ew )
{
	static const Sint8 beat_tbl[4][2] = { { -96, 0 }, { -32, 64 }, { 32, 64 }, { 96, 0 } } ;	/* from the screen's middle */
	PLAYER_WORK *pl_w = ew->master_w ;
	PL03_LOCAL_W *lw = ( PL03_LOCAL_W * )pl_w->tlocal ;
	Float k = scr_work.eye[0].z / 812.3573f ;

	switch( ew->routine_0 ){
	case 0 :
		ew->routine_0 ++ ;
		slum_part_copy( ew, pl_w ) ;
		pl_char_set( ew, Char_Mori_Mod, MORI_BEAT + ew->sub_type ) ;
		break ;
	case 1 :
		if( !slum_ck( pl_w ) || lw->slumber == SLUM_OPEN ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
			return ;
		}
		pl_char_move( ew ) ;
		break ;
	default :
		Push_work( ew ) ;
		return ;
	}
	ew->pos.x = scr_work.eye[0].x + DOT_X( beat_tbl[ew->sub_type][0] ) * k ;
	ew->pos.y = scr_work.center_y + DOT_Y( beat_tbl[ew->sub_type][1] ) * k ;
	ew->pos.z = pl_w->pos.z ;
	ew->scale.x = ew->scale.y = k ;
	ew->disp_dir = 0 ;
	ew->prio = PRIO_OVER ;
	ew->sub_prio = -101 ;
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "shl03_04.c" End of File	*/
