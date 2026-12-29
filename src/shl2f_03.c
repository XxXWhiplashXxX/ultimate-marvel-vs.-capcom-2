/* Silver Samurai's effect 03 (character 2f's shot 03): a chain of five after-images. Each one
   shows the animation of the work it copies and, when its first frames are gone, sets the next. */
#include "player.h"
#include "vec.h"
#include "hit_work.h"
#include "work.h"
#include "hit.h"
#include "effect.h"
#include "pl_char.h"
#include "pl2f_def.h"

/* the effect's own work */
typedef struct SHL2F_03_LOCAL_W {
	PLAYER_WORK	*src_w;	/* 000: the work whose picture it copies */
} SHL2F_03_LOCAL_W;
#define SHL2F_03_LW( w )	( ( SHL2F_03_LOCAL_W * )&( w )->obj_flag )

static void shl2f_03_main( PLAYER_WORK *ew );

/****************************************************************/
void *shl2f_03_set( PLAYER_WORK *pl_w, PLAYER_WORK *em )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, CHAIN_SHL, LIST_TOP ) ) ){
		ew->jmp_addr = shl2f_03_main ;
		ew->master_w = pl_w ;
		SHL2F_03_LW( ew )->src_w = em ;
		ew->ef_no = 0x2f03 ;
		if( !pl_w->chain_no ) ew->type = 0 ;
		else ew->type = pl_w->type + 1 ;
	}
	return ew ;
}

static void shl2f_03_init( PLAYER_WORK *ew );
static void shl2f_03_move( PLAYER_WORK *ew );
static void shl2f_03_end( PLAYER_WORK *ew );
static void shl2f_03_free( PLAYER_WORK *ew );

/*==============================================================*/
static void shl2f_03_main( PLAYER_WORK *ew )
{
	static void ( *shl2f_03_jmp[] )( PLAYER_WORK *ew ) = {
		shl2f_03_init, shl2f_03_move, shl2f_03_end, shl2f_03_free,
	} ;

	shl2f_03_jmp[ew->routine_0]( ew ) ;
}

/*==============================================================*/
static void shl2f_03_init( PLAYER_WORK *ew )
{
	PLAYER_WORK *src_w = SHL2F_03_LW( ew )->src_w ;
	Sint16 ofs ;

	ew->routine_0 ++ ;
	ew->timer0 = 120 ;
	ew->timer1 = 8 ;
	CHAR_PART_COPY( ew, src_w ) ;
	ew->disp_flag = 1 ;
	ew->pl_no = src_w->pl_no ;
	ew->pl_type = src_w->pl_type ;
	ew->scale.x = src_w->scale.x ;
	ew->scale.y = src_w->scale.y ;
	ew->atck_level = src_w->atck_level ;
	ew->work_no = src_w->work_no ;
	ew->col_cnt = src_w->col_cnt ;
	ew->scale = src_w->scale ;
	ew->prio = src_w->prio ;
	ew->sub_prio = -1 ;
	ew->atck_flag = 0 ;
	ew->dm_flag = 0 ;
	ofs = 32 ;
	if( ew->disp_dir ) ofs = -32 ;
	ew->pos.x = ew->master_w->pos.x + DOT_X( ofs ) ;
	ew->pos.y = src_w->ground_y ;
	pl_char_set( ew, 20, 4 ) ;
}

/*--------------------------------------------------------------*/
static void shl2f_03_move( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w = ew->master_w ;

	ew->prio = pl_w->prio ;
	if( ew->timer1 ){
		if( !-- ew->timer1 && ew->type < 4 ) shl2f_03_set( ew, pl_w ) ;
	}
	if( !-- ew->timer0 ){
		ew->routine_0 ++ ;
		pl_char_set( ew, 20, 3 ) ;
	}
	else pl_char_move( ew ) ;
}

/*--------------------------------------------------------------*/
static void shl2f_03_end( PLAYER_WORK *ew )
{
	if( pl_char_move( ew ) < 0 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
	}
}

/*--------------------------------------------------------------*/
static void shl2f_03_free( PLAYER_WORK *ew )
{
	ew->disp_flag = 0 ;
	Push_work( ew ) ;
}

/****************************************************************/
/*			Mediums mod: Bushin's shadows, from X-Men:			*/
/*			Children of the Atom. Two copies of him a few		*/
/*			frames behind, whose attacks hit as shots with		*/
/*			his own hit data. They go when their time or		*/
/*			their hits are up. Supers are not copied. What is	*/
/*			kept is in the program's data, which netplay's		*/
/*			rollback keeps and puts back						*/
/****************************************************************/
#define SHADOW_NUM	2
#define SHADOW_LAG	5		/* frames between one and the next */
#define SHADOW_KEPT	( SHADOW_NUM * SHADOW_LAG + 1 )
#define SHADOW_TIME	600		/* how long they stay, in frames */
#define SHADOW_HITS	12		/* and the hits they may land */

typedef struct {
	CHAR_PART	part ;
	FRAME_BOX	*frame_box ;
	VEC3		pos ;
	Uint8		disp_dir, disp_flag, atck_no, serial, hits ;
} SHADOW_KEEP ;

static struct {
	Sint32		at ;		/* the newest of kept */
	Uint8		serial, atck_no, box_on, hit_flag ;
	SHADOW_KEEP	kept[SHADOW_KEPT] ;
} sam_w[2] ;

/*==============================================================*/
int sam_shadow_on( PLAYER_WORK *pl_w )
{
	return PL2F_LW( pl_w )->shadow_time > 0 ;
}

static void sam_keep( PLAYER_WORK *pl_w, SHADOW_KEEP *k )
{
	k->part = *( CHAR_PART * )&pl_w->tile_top ;
	k->frame_box = pl_w->frame_box ;
	k->pos = pl_w->pos ;
	k->disp_dir = pl_w->disp_dir ;
	k->disp_flag = pl_w->disp_flag ;
}

static void sam_record( PLAYER_WORK *pl_w )
{
	int side = pl_w->pl_no & 1 ;
	SHADOW_KEEP *k ;
	Uint8 box, no = pl_w->atck_no ;

	box = pl_w->act_st != N_SUPER && pl_w->frame_box && ( ( pl_w->frame_box->atck_box & 0x1fff ) || pl_w->frame_box->atck_box2 > 0 ) ;
	if( box && ( !sam_w[side].box_on || no != sam_w[side].atck_no || ( sam_w[side].hit_flag && !pl_w->hit_flag ) ) )
		sam_w[side].serial ++ ;
	sam_w[side].box_on = box ;
	sam_w[side].atck_no = no ;
	sam_w[side].hit_flag = pl_w->hit_flag ;
	sam_w[side].at = ( sam_w[side].at + 1 ) % SHADOW_KEPT ;
	k = &sam_w[side].kept[sam_w[side].at] ;
	sam_keep( pl_w, k ) ;
	k->atck_no = no ;
	k->serial = sam_w[side].serial ;
	k->hits = box ;
}

static void sam_shadow_main( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w = ew->master_w ;
	int side = ew->pl_no & 1 ;
	SHADOW_KEEP *k ;
	PL2F_LOCAL_W *lw = PL2F_LW( pl_w ) ;	/* the time is here, so a new round ends it */

	if( ew->routine_0 == 0 ){
		ew->routine_0 = 1 ;
		ew->timer0 = 0 ;	/* whether its attack has landed */
		ew->timer1 = 0 ;	/* the serial it last hit with */
		ew->atck_level = pl_w->atck_level ;
		ew->work_no = pl_w->work_no ;
		ew->scale = pl_w->scale ;
	}
	if( ew->routine_0 != 1 ){
		ew->disp_flag = 0 ;
		Push_work( ew ) ;
		return ;
	}
	/* a hit landed since the last frame */
	if( ew->atck_flag && ew->hit_flag && !ew->timer0 ){
		ew->timer0 = 1 ;
		lw->shadow_left -- ;
	}
	/* the first of them counts the time and keeps him; they go when it is up, or he leaves the point */
	if( ew->type == 0 ){
		if( lw->shadow_time > 0 ) lw->shadow_time -- ;
		if( pl_w->team_no != 0 || pl_w->vital_new < 0 || lw->shadow_left <= 0 ) lw->shadow_time = 0 ;
		if( lw->shadow_time ) sam_record( pl_w ) ;
	}
	if( lw->shadow_time <= 0 ){
		ew->routine_0 = 2 ;
		ew->disp_flag = 0 ;
		ew->atck_flag = 0 ;
		return ;
	}
	k = &sam_w[side].kept[( sam_w[side].at + SHADOW_KEPT - ( ew->type + 1 ) * SHADOW_LAG ) % SHADOW_KEPT] ;
	*( CHAR_PART * )&ew->tile_top = k->part ;
	ew->frame_box = k->frame_box ;
	ew->pos = k->pos ;
	ew->pos.z += 1.0f + ew->type ;
	ew->disp_dir = k->disp_dir ;
	ew->disp_flag = k->disp_flag && !( ( lw->shadow_time + ew->type ) & 1 ) ;	/* they flicker */
	ew->prio = pl_w->prio ;
	ew->dm_flag = 0 ;
	if( k->serial != ( Uint8 )ew->timer1 ){
		ew->timer1 = k->serial ;
		ew->timer0 = 0 ;
		HIT_RESET( ew ) ;
	}
	ew->atck_no = k->atck_no ;
	if( k->hits ){
		ew->atck_flag = HIT_ON | HIT_SHOT ;
		hit_work_set( ew ) ;
	} else ew->atck_flag = 0 ;
}

void sam_shadow_set( PLAYER_WORK *pl_w )
{
	PLAYER_WORK *ew ;
	int side = pl_w->pl_no & 1 ;
	int i ;

	sam_w[side].at = 0 ;
	sam_w[side].box_on = 0 ;
	for( i = 0 ; i < SHADOW_KEPT ; i ++ ){
		sam_keep( pl_w, &sam_w[side].kept[i] ) ;
		sam_w[side].kept[i].hits = 0 ;
		sam_w[side].kept[i].serial = sam_w[side].serial ;
		sam_w[side].kept[i].atck_no = pl_w->atck_no ;
	}
	/* the last made runs first: the one that keeps him is made last */
	for( i = SHADOW_NUM - 1 ; i >= 0 ; i -- ){
		if( !( ew = work_get( 0, CHAIN_SHL, LIST_TOP ) ) ) break ;
		ew->jmp_addr = sam_shadow_main ;
		ew->master_w = pl_w ;
		ew->type = i ;
		ew->pl_no = pl_w->pl_no ;
		ew->pl_type = pl_w->pl_type ;
		ew->ef_no = 0x2f03 ;
		ew->atck_flag = ew->hit_flag = 0 ;
		if( !i ){
			PL2F_LW( pl_w )->shadow_time = SHADOW_TIME ;
			PL2F_LW( pl_w )->shadow_left = SHADOW_HITS ;
			Timer_Gauge_Set( pl_w, &PL2F_LW( pl_w )->shadow_time, 6 ) ;	/* the timer on screen */
		}
	}
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "shl2f_03.c" End of File	*/
