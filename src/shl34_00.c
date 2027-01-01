/* Sentinel's effect 00 (character 34's shot 00): the Rocket Punch. A fist (type 0) flies out from him
   with a trail of six links behind it (type 1); dir 0 is the punch that strikes and comes back, dir 1
   the one that takes hold of the opponent. */
#define PL_CHAR_SET2_OLD
#include "player.h"
#include "vec.h"
#include "hit_work.h"
#include "work.h"
#include "sound.h"
#include "hit.h"
#include "effect.h"
#include "burst_ef.h"
#include "pl_dmg.h"
#include "o_sub1.h"
#include "pl_char.h"
#include "pl34_def.h"

/* the effect's own work, at obj_mtx: the fist keeps the links' count, a link its neighbours */
typedef struct SHL34_00_LOCAL_W {
	PLAYER_WORK	*prev;
	PLAYER_WORK	*next;
	Float	ofs[2];		/* where it rests from Sentinel */
	VEC2	mov;		/* how far it has moved from there */
	Sint16	cnt;		/* the links that the fist's reach needs */
} SHL34_00_LOCAL_W;
#define SHL34_00_LW( w )	( ( SHL34_00_LOCAL_W * )&( w )->obj_mtx )

/* the reach of the fist, by Sentinel's atck_level: along it, and across */
typedef struct SHL34_00_REACH {
	Sint16	x, y;
} SHL34_00_REACH;

static SHL34_00_REACH shl34_00_reach_tbl[3] = { { 0x3800, -0x1700 }, { 0x3F00, 0 }, { 0x3800, 0x1700 } } ;
/* mediums mod: COTA's chain (03E670 / 03EA26): one link a segment, the segment by aim from 03EDF2 (prog.bin): straight 64 along,
   down / up 32 along and 25 across; the fist's rise within a segment from 03EE9A (0..24 over 32 dots) */
static SHL34_00_REACH shl34_00_reach_cota[3] = { { 0x2000, -0x1900 }, { 0x4000, 0 }, { 0x2000, 0x1900 } } ;
static const Sint8 shl34_00_arc_cota[32] = { 0, 0, 1, 2, 3, 4, 5, 5, 6, 7, 8, 9, 10, 11, 11, 12, 12, 13, 14, 15, 16, 17, 18, 18, 19, 20, 21, 22, 22, 23, 24, 24 } ;
#define SEN_REACH( lv )	( mod_ultimate( PL_SENTINEL ) ? &shl34_00_reach_cota[lv] : &shl34_00_reach_tbl[lv] )

static void shl34_00_main( PLAYER_WORK *ew );
extern int mod_ultimate( int type ) ;	/* mediums mod: the port's (nl_am.c), F1's ULTIMATE */
static const Sint16 sen_rp_start[6][2] ;	/* mediums mod (Build 17): below */

/****************************************************************/
PLAYER_WORK *shl34_00_set( PLAYER_WORK *pl_w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, CHAIN_SHL, LIST_TOP ) ) ){
		ew->jmp_addr = shl34_00_main ;
		ew->master_w = pl_w ;
		ew->type = 0 ;
		ew->id = no ;
		ew->dir = 0 ;
		ew->ef_no = 0x3400 ;
	}
	return ew ;
}

/****************************************************************/
PLAYER_WORK *shl34_00_set_1( PLAYER_WORK *pl_w, Uint8 no )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, CHAIN_SHL, LIST_TOP ) ) ){
		ew->jmp_addr = shl34_00_main ;
		ew->master_w = pl_w ;
		ew->type = 0 ;
		ew->id = no ;
		ew->dir = 1 ;
		ew->ef_no = 0x3400 ;
	}
	return ew ;
}

/*==============================================================*/
static PLAYER_WORK *shl34_00_trail_set( PLAYER_WORK *ew )
{
	PLAYER_WORK *first, *tw ;
	SHL34_00_LOCAL_W *lw, *elw ;
	Sint16 n = 5 ;
	int i ;

	if( ( first = work_get( ew, CHAIN_SHL, LIST_BEHIND ) ) ){
		first->jmp_addr = shl34_00_main ;
		first->master_w = ew->master_w ;
		first->ef_w = ew ;
		first->dir = ew->dir ;
		first->id = 0 ;
		first->type = 1 ;
		first->ef_no = 0x3400 ;
		first->timer1 = n -- ;
		lw = SHL34_00_LW( first ) ;
		elw = SHL34_00_LW( ew ) ;
		lw->prev = ew ;
		lw->next = first ;
		elw->next = first ;
	}
	for( i = 0 ; i < ( mod_ultimate( PL_SENTINEL ) ? 9 : 5 ) ; i ++ ){	/* COTA makes 9 links after the first (03E63C) */
		if( ( tw = work_get( ew, CHAIN_SHL, LIST_BEHIND ) ) ){
			tw->jmp_addr = shl34_00_main ;
			tw->master_w = ew->master_w ;
			tw->ef_w = ew ;
			tw->dir = ew->dir ;
			tw->id = 1 ;
			tw->type = 1 ;
			tw->ef_no = 0x3400 ;
			tw->timer1 = n -- ;
			elw = SHL34_00_LW( ew ) ;
			lw = SHL34_00_LW( first ) ;
			lw->prev = ew ;
			lw->next = elw->next ;
		}
	}
	return tw ;
}

static void shl34_00_init( PLAYER_WORK *ew, PLAYER_WORK *pl_w );
static void shl34_00_move( PLAYER_WORK *ew, PLAYER_WORK *pl_w );
static void shl34_00_end( PLAYER_WORK *ew, PLAYER_WORK *pl_w );
static void shl34_00_free( PLAYER_WORK *ew );

/*==============================================================*/
static void shl34_00_main( PLAYER_WORK *ew )
{
	static void ( *shl34_00_jmp[] )( PLAYER_WORK *ew, PLAYER_WORK *pl_w ) = {
		shl34_00_init, shl34_00_move, shl34_00_end, shl34_00_free,
	} ;

	shl34_00_jmp[ew->routine_0]( ew, ew->master_w ) ;
}

static void shl34_00_punch_init( PLAYER_WORK *ew, PLAYER_WORK *pl_w );
static void shl34_00_catch_init( PLAYER_WORK *ew, PLAYER_WORK *pl_w );
static void shl34_00_link_init( PLAYER_WORK *ew, PLAYER_WORK *pl_w );

/*==============================================================*/
static void shl34_00_init( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	BODY_SIZE_SET( ew, 0x20202020 ) ;
	if( !ew->dir ){
		if( !ew->type ) shl34_00_punch_init( ew, pl_w ) ;
		else shl34_00_link_init( ew, pl_w ) ;
	} else {
		if( !ew->type ) shl34_00_catch_init( ew, pl_w ) ;
		else shl34_00_link_init( ew, pl_w ) ;
	}
}

/* where the fist rests from him, its speed out and its slowing, 16.16 each, by id */
typedef struct SHL34_00_FIST {
	Sint32	x, y, spd, acc;
} SHL34_00_FIST;

/*==============================================================*/
static void shl34_00_punch_init( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	static SHL34_00_FIST fist_tbl[6] = {
		{ 0x690000, 0x440000, 0xA0000, 0x6000 },
		{ 0x820000, 0x5E0000, 0xE0000, 0x8000 },
		{ 0x780000, 0x7C0000, 0xA0000, 0x6000 },
		{ 0x5B0000, 0x560000, 0xA0000, 0x6000 },
		{ 0x610000, 0x690000, 0xE0000, 0x8000 },
		{ 0x5D0000, 0x810000, 0xA0000, 0x6000 },
	} ;

	/* mediums mod: COTA's rocket fist (03E4A6: place 03EE0A, speed 03ED32, by strength via 03E49A): L low, M straight, H high, then air */
	static SHL34_00_FIST fist_cota[6] = {
		{ 0x780000, 0x480000, 0xA0000, 0x6000 },
		{ 0x820000, 0x5E0000, 0xE0000, 0x8000 },
		{ 0x570000, 0x8D0000, 0xA0000, 0x6000 },
		{ 0x500000, 0x520000, 0xA0000, 0x6000 },
		{ 0x610000, 0x690000, 0xE0000, 0x8000 },
		{ 0x550000, 0x8D0000, 0xA0000, 0x6000 },
	} ;
	SHL34_00_FIST *ft = mod_ultimate( PL_SENTINEL ) ? fist_cota : fist_tbl ;
	PL34_LOCAL_W *tl = ( PL34_LOCAL_W * )pl_w->tlocal ;
	SHL34_00_LOCAL_W *lw = SHL34_00_LW( ew ) ;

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
	switch( ew->id ){
	case 0:
		ew->sub_type = 9 ;
		if( pl_w->team_type == 3 ){
			ew->atck_no = pl34_at_rocket ;
			HIT_RESET( ew ) ;
			break ;
		}
		ew->atck_no = pl34_at_rocket_l ;
		HIT_RESET( ew ) ;
		break ;
	case 1:
		ew->sub_type = 5 ;
		ew->atck_no = pl34_at_rocket ;
		HIT_RESET( ew ) ;
		break ;
	case 2:
		ew->sub_type = 13 ;
		ew->atck_no = pl34_at_rocket2 ;
		HIT_RESET( ew ) ;
		break ;
	case 3:
		ew->sub_type = 9 ;
		ew->atck_no = pl34_at_jrocket_l ;
		HIT_RESET( ew ) ;
		break ;
	case 4:
		ew->sub_type = 5 ;
		ew->atck_no = pl34_at_jrocket ;
		HIT_RESET( ew ) ;
		break ;
	case 5:
		ew->sub_type = 13 ;
		ew->atck_no = pl34_at_jrocket2 ;
		HIT_RESET( ew ) ;
		break ;
	}
	/* mediums mod: ULTIMATE's medium (straight) and heavy (the strongest's angle) Rocket Punch (s_pl34.c's sen_rocket_lv) */
	if( tl->unk_11 == 1 && ( ew->id == 1 || ew->id == 4 ) ){
		ew->atck_no = ew->id == 1 ? PL34_AT_ROCKET_M : PL34_AT_JROCKET_M ;
		HIT_RESET( ew ) ;
	} else if( tl->unk_11 == 2 && ( ew->id == 2 || ew->id == 5 ) ){
		ew->atck_no = ew->id == 2 ? pl34_at_rocket : pl34_at_jrocket ;
		HIT_RESET( ew ) ;
	}
	if( !pl_w->disp_dir ){
		lw->ofs[0] = -( ft[ew->id].x * 1.6666666f / 65536.0f ) ;
		lw->ofs[1] = ft[ew->id].y * 2.142857f / 65536.0f ;
		ew->spd.x = -( ft[ew->id].spd * 1.6666666f / 65536.0f ) ;
		ew->acc.x = -( ft[ew->id].acc * 1.6666666f / 65536.0f ) ;
	} else {
		lw->ofs[0] = ft[ew->id].x * 1.6666666f / 65536.0f ;
		lw->ofs[1] = ft[ew->id].y * 2.142857f / 65536.0f ;
		ew->spd.x = ft[ew->id].spd * 1.6666666f / 65536.0f ;
		ew->acc.x = ft[ew->id].acc * 1.6666666f / 65536.0f ;
	}
	ew->pos.x = pl_w->pos.x + lw->ofs[0] ;
	ew->pos.y = pl_w->pos.y + lw->ofs[1] ;
	ew->atck_flag = HIT_ON | HIT_OBJ ;
	ew->dm_flag = HIT_OWNER ;
	pl_char_set( ew, 21, ew->sub_type ) ;
	ew->sub_prio = -2 ;
	if( mod_ultimate( PL_SENTINEL ) ){	/* Build 15: COTA's path from its first frame (sen_rp_fist) */
		ew->timer0 = 0 ;
		ew->timer1 = 0 ;
		ew->routine_1 = 0 ;
		lw->cnt = 0 ;
		lw->mov.x = sen_rp_start[ew->id][0] ;
		lw->mov.y = sen_rp_start[ew->id][1] ;
		ew->pos.x = pl_w->pos.x + ( pl_w->disp_dir ? 1.0f : -1.0f ) * DOT_X( ( Float )sen_rp_start[ew->id][0] ) ;
		ew->pos.y = pl_w->pos.y + DOT_Y( ( Float )sen_rp_start[ew->id][1] ) ;
	}
	hit_work_set( ew ) ;
	if( !shl34_00_trail_set( ew ) ){
		ew->routine_0 = 3 ;
		ew->disp_flag = 0 ;
		tl->fist_end_flag = 1 ;
	}
}

/*==============================================================*/
static void shl34_00_link_init( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	static SHL34_00_REACH link_tbl[6] = {
		{ 0x6000, 0x4900 }, { 0x7B00, 0x5F00 }, { 0x7300, 0x7A00 },
		{ 0x5700, 0x5A00 }, { 0x5C00, 0x6A00 }, { 0x5700, 0x7F00 },
	} ;
	/* mediums mod: COTA's first link (03EE6A, prog.bin), in this game's kinds' order: low, straight, high, then air */
	static SHL34_00_REACH link_cota[6] = {
		{ 0x7400, 0x4900 }, { 0x7C00, 0x5E00 }, { 0x5700, 0x8F00 },
		{ 0x4D00, 0x5400 }, { 0x5C00, 0x6A00 }, { 0x5300, 0x8A00 },
	} ;
	SHL34_00_REACH *lt = mod_ultimate( PL_SENTINEL ) ? link_cota : link_tbl ;
	PLAYER_WORK *ef_w = ew->ef_w ;
	SHL34_00_LOCAL_W *lw = SHL34_00_LW( ew ) ;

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
	ew->disp_flag = 0 ;
	ew->sub_prio = ef_w->sub_prio + 1 ;
	if( ew == ef_w->work_next ){
		lw->ofs[0] = lt[ef_w->id].x * 1.6666666f / 256.0f ;
		lw->ofs[1] = lt[ef_w->id].y * 2.142857f / 256.0f ;
		ew->spd.x = 0.0f ;
		ew->spd.y = 0.0f ;
		ew->acc.x = 0.0f ;
		ew->acc.y = 0.0f ;
		ew->spd.x = (*SEN_REACH( pl_w->atck_level )).x * 1.6666666f / 256.0f ;
		ew->spd.y = (*SEN_REACH( pl_w->atck_level )).y * 2.142857f / 256.0f ;
		if( !pl_w->disp_dir ){
			ew->spd.x = -ew->spd.x ;
			lw->ofs[0] = -lw->ofs[0] ;
		}
	}
	switch( ef_w->id ){
	case 0:
		ew->sub_type = 8 ;
		break ;
	case 1:
		ew->sub_type = 4 ;
		break ;
	case 2:
		ew->sub_type = 12 ;
		break ;
	case 3:
		ew->sub_type = 8 ;
		break ;
	case 4:
		ew->sub_type = 4 ;
		break ;
	case 5:
		ew->sub_type = 12 ;
		break ;
	}
	if( mod_ultimate( PL_SENTINEL ) && !ew->dir ){	/* Build 15: COTA's links, each aim its own drawing (12,198 low, 12,197 straight, 12,199 high) */
		static const Uint8 sen_link_anim[3] = { 50, 49, 51 } ;
		ew->sub_type = sen_link_anim[ef_w->id % 3] ;
	}
	pl_char_set( ew, 21, ew->sub_type ) ;
}

/*==============================================================*/
static void shl34_00_catch_init( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	static SHL34_00_FIST fist_tbl[6] = {
		{ 0x690000, 0x440000, 0xA0000, 0x6000 },
		{ 0x820000, 0x5E0000, 0xE0000, 0x8000 },
		{ 0x780000, 0x7C0000, 0xA0000, 0x6000 },
		{ 0x5B0000, 0x560000, 0xA0000, 0x6000 },
		{ 0x610000, 0x690000, 0xE0000, 0x8000 },
		{ 0x5D0000, 0x810000, 0xA0000, 0x6000 },
	} ;
	PL34_LOCAL_W *tl = ( PL34_LOCAL_W * )pl_w->tlocal ;
	SHL34_00_LOCAL_W *lw = SHL34_00_LW( ew ) ;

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
	switch( ew->id ){
	case 0:
		ew->sub_type = 9 ;
		break ;
	case 1:
		ew->sub_type = 5 ;
		break ;
	case 2:
		ew->sub_type = 13 ;
		break ;
	case 3:
		ew->sub_type = 9 ;
		break ;
	case 4:
		ew->sub_type = 5 ;
		break ;
	case 5:
		ew->sub_type = 13 ;
		break ;
	}
	{	/* mediums mod (Build 12): Sentinel on, COTA's grab fist (down / straight / up, ground then air) */
		static SHL34_00_FIST cota_tbl[6] = {
			{ 120 << 16, 72 << 16, 18 << 16, 0x6000 }, { 130 << 16, 94 << 16, 22 << 16, 0x8000 }, { 87 << 16, 141 << 16, 10 << 16, 0x6000 },
			{ 80 << 16, 82 << 16, 18 << 16, 0x6000 }, { 97 << 16, 105 << 16, 22 << 16, 0x8000 }, { 85 << 16, 141 << 16, 10 << 16, 0x6000 },
		} ;
		const SHL34_00_FIST *t = mod_ultimate( PL_SENTINEL ) ? &cota_tbl[ew->id] : &fist_tbl[ew->id] ;
		Float s = pl_w->disp_dir ? 1.0f : -1.0f ;
		lw->ofs[0] = s * ( t->x * 1.6666666f / 65536.0f ) ;
		lw->ofs[1] = t->y * 2.142857f / 65536.0f ;
		ew->spd.x = s * ( t->spd * 1.6666666f / 65536.0f ) ;
		ew->acc.x = s * ( t->acc * 1.6666666f / 65536.0f ) ;
	}
	ew->pos.x = pl_w->pos.x + lw->ofs[0] ;
	ew->pos.y = pl_w->pos.y + lw->ofs[1] ;
	pl_char_set( ew, 21, ew->sub_type ) ;
	ew->sub_prio = -2 ;
	if( !shl34_00_trail_set( ew ) ){
		ew->routine_0 = 3 ;
		ew->disp_flag = 0 ;
		tl->fist_end_flag = 1 ;
	}
}

static void shl34_00_spd_add( PLAYER_WORK *ew, PLAYER_WORK *pl_w );
static void shl34_00_follow( PLAYER_WORK *ew, PLAYER_WORK *pl_w );
static void shl34_00_char_move( PLAYER_WORK *ew, PLAYER_WORK *pl_w );
static int shl34_00_scr_ck( PLAYER_WORK *ew, Uint8 no );

/*==============================================================*/
/*			The fist flies out until it hits, leaves the		*/
/*			screen, or the buttons turn it back					*/
/*==============================================================*/
static void shl34_00_punch_fly( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	PLAYER_WORK *em_w ;

	shl34_00_spd_add( ew, pl_w ) ;
	if( ew->hit_flag ){
		em_w = ew->em_w ;
		ew->timer0 = 3 ;
		ew->routine_1 ++ ;
		shl34_00_follow( ew, pl_w ) ;
		if( !em_w->chain_no ){
			scr_work.quake_level = 1 ;
			scr_work.quake_flag = 1 ;
			pl_se_req( pl_w, 48 ) ;
		}
		return ;
	}
	if( shl34_00_scr_ck( ew, 0 ) || ( ( pl_w->pl_sw_now & KEY_PUNCH ) && ( pl_w->pl_sw_new & KEY_BACK ) ) ){
		ew->timer0 = 3 ;
		ew->routine_1 ++ ;
	}
	shl34_00_follow( ew, pl_w ) ;
}

/*--------------------------------------------------------------*/
static void shl34_00_punch_turn( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	static Sint32 spd_tbl[6][2] = {
		{ 0xE0000, 0x8000 }, { 0xA0000, 0x6000 }, { 0xA0000, 0x6000 },
		{ 0xE0000, 0x8000 }, { 0xA0000, 0x6000 }, { 0xA0000, 0x6000 },
	} ;

	if( !ew->timer0 -- ){
		ew->spd.x = spd_tbl[ew->id][0] * 1.6666666f / 65536.0f ;
		ew->acc.x = spd_tbl[ew->id][1] * 1.6666666f / 65536.0f ;
		if( ew->disp_dir ){
			ew->spd.x = -ew->spd.x ;
			ew->acc.x = -ew->acc.x ;
		}
		ew->atck_flag = 0 ;
		ew->routine_1 ++ ;
	}
	shl34_00_follow( ew, pl_w ) ;
}

/*--------------------------------------------------------------*/
static void shl34_00_punch_back( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	SHL34_00_LOCAL_W *lw = SHL34_00_LW( ew ) ;
	PL34_LOCAL_W *tl = ( PL34_LOCAL_W * )pl_w->tlocal ;
	Float x, dx ;

	x = pl_w->pos.x + lw->ofs[0] ;
	dx = ew->pos.x - x ;
	if( !ew->disp_dir ) dx = -dx ;
	if( dx <= 0.0f ){
		ew->pos.x = pl_w->pos.x + lw->ofs[0] ;
		ew->pos.y = pl_w->pos.y + lw->ofs[1] ;
		lw->mov.x = 0.0f ;
		ew->atck_flag = 0 ;
		ew->timer0 = 3 ;
		tl->fist_end_flag = 1 ;
		ew->routine_1 ++ ;
		shl34_00_char_move( ew, pl_w ) ;
	} else {
		shl34_00_spd_add( ew, pl_w ) ;
		shl34_00_follow( ew, pl_w ) ;
	}
}

/*--------------------------------------------------------------*/
static void shl34_00_punch_wait( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	if( !ew->timer0 -- ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		return ;
	}
	shl34_00_follow( ew, pl_w ) ;
}

/*==============================================================*/
static void shl34_00_link( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	PLAYER_WORK *ef_w = ew->ef_w ;
	SHL34_00_LOCAL_W *lw = SHL34_00_LW( ef_w ) ;

	if( ef_w->routine_0 >= 2 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		return ;
	}
	if( ew->timer1 <= lw->cnt ) ew->disp_flag = scr_in_y_ck( ew ) ;
}

/*==============================================================*/
static void shl34_00_catch_fly( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	PLAYER_WORK *em_w = pl_w->catch_w ;
	VEC3 pos ;

	if( em_w->wall_flag ){
		ew->timer0 = 3 ;
		ew->routine_1 ++ ;
		em_w->dm_hit_w = pl_w ;
		em_w->catch_type = 1 ;
		em_w->pl_stance = STANCE_AIR ;
		em_w->atck_no = pl34_at_throw ;
		pl_w->atck_no = pl34_at_throw ;
		pos.x = em_w->pos.x ;
		pos.y = ew->pos.y ;
		burst_set( em_w, &pos, 1, 0x89 ) ;
		pl_se_req( ew, 73 ) ;
	} else {
		shl34_00_spd_add( ew, pl_w ) ;
	}
	shl34_00_follow( ew, pl_w ) ;
}

/*--------------------------------------------------------------*/
static void shl34_00_catch_turn( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	static Sint32 spd_tbl[6][2] = {
		{ 0xE0000, 0x8000 }, { 0xA0000, 0x6000 }, { 0xA0000, 0x6000 },
		{ 0xE0000, 0x8000 }, { 0xA0000, 0x6000 }, { 0xA0000, 0x6000 },
	} ;

	if( !ew->timer0 -- ){
		ew->spd.x = spd_tbl[ew->id][0] * 1.6666666f / 65536.0f ;
		ew->acc.x = spd_tbl[ew->id][1] * 1.6666666f / 65536.0f ;
		if( ew->disp_dir ){
			ew->spd.x = -ew->spd.x ;
			ew->acc.x = -ew->acc.x ;
		}
		ew->routine_1 ++ ;
	}
	shl34_00_follow( ew, pl_w ) ;
}

/*--------------------------------------------------------------*/
static void shl34_00_catch_back( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	SHL34_00_LOCAL_W *lw = SHL34_00_LW( ew ) ;
	PL34_LOCAL_W *tl = ( PL34_LOCAL_W * )pl_w->tlocal ;
	Float x, dx ;

	x = pl_w->pos.x + lw->ofs[0] ;
	dx = ew->pos.x - x ;
	if( !ew->disp_dir ) dx = -dx ;
	if( dx <= 0.0f ){
		ew->pos.x = pl_w->pos.x + lw->ofs[0] ;
		ew->pos.y = pl_w->pos.y + lw->ofs[1] ;
		lw->mov.x = 0.0f ;
		ew->timer0 = 3 ;
		tl->fist_end_flag = 1 ;
		ew->routine_1 ++ ;
		shl34_00_char_move( ew, pl_w ) ;
	} else {
		shl34_00_spd_add( ew, pl_w ) ;
		shl34_00_follow( ew, pl_w ) ;
	}
}

/*--------------------------------------------------------------*/
static void shl34_00_catch_wait( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	if( !ew->timer0 -- ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		return ;
	}
	shl34_00_follow( ew, pl_w ) ;
}

/* Build 17: COTA's Rocket Punch fist (03E4DE / 03E72A / 03EC00, the recomp's RAM with the foe out of reach): from its start (by this
   game's fist id: L, M, H on the ground, then in the air; dots forward and up from him) it flies out by COTA's steps (straight or
   angled, the same for the ground and the air) until its travel is 256 or more (03E736), it is within 32 dots of the screen's edge
   (03EC00), an angled low fist is within 16 dots of the floor (set back onto its line there), it hits, or back is pressed with a
   punch held (03E74C, as this game's). Then it holds 3 frames (4 at the floor), comes back by COTA's return steps (the angled one
   on its line) and, past its start, sits there 5 frames; he reads its end on the second */
static const Sint16 sen_rp_start[6][2] = { { 120, 72 }, { 130, 94 }, { 87, 141 }, { 80, 82 }, { 97, 105 }, { 85, 141 } } ;
static const Sint16 sen_rp_out[2][20][2] = {
	{ { 14, 0 }, { 29, 0 }, { 44, 0 }, { 60, 0 }, { 76, 0 }, { 93, 0 }, { 110, 0 }, { 128, 0 }, { 146, 0 }, { 165, 0 }, { 184, 0 }, { 204, 0 }, { 224, 0 }, { 245, 0 }, { 266, 0 } },
	{ { 10, 8 }, { 20, 16 }, { 31, 24 }, { 42, 33 }, { 53, 42 }, { 65, 50 }, { 77, 61 }, { 90, 71 }, { 103, 80 }, { 116, 91 }, { 130, 101 }, { 144, 112 }, { 158, 124 }, { 173, 136 }, { 188, 147 }, { 204, 160 }, { 220, 172 }, { 236, 185 }, { 253, 198 }, { 270, 211 } },
} ;
static const Uint8 sen_rp_out_n[2] = { 15, 20 } ;
static const Uint8 sen_rp_cnt[2][21] = { { 0, 1, 1, 1, 1, 2, 2, 2, 3, 3, 3, 3, 4, 4, 4, 5 }, { 0, 1, 1, 1, 2, 2, 3, 3, 3, 4, 4, 5, 5, 5, 6, 6, 7, 7, 8, 8, 9 } } ;
static const Uint8 sen_rp_back[2][22] = {
	{ 15, 15, 16, 16, 17, 17, 18, 18, 19, 19, 20, 20, 21, 21, 22, 22, 23, 23, 24, 24, 25, 25 },
	{ 11, 11, 12, 12, 12, 13, 13, 13, 14, 14, 15, 15, 15, 16, 16, 16, 17, 17, 18, 18, 18, 19 },
} ;
static const Sint16 sen_rp_link[6][4] = { { 116, 73, 32, -25 }, { 124, 94, 64, 0 }, { 87, 143, 32, 25 }, { 77, 84, 32, -25 }, { 92, 106, 64, 0 }, { 83, 138, 32, 25 } } ;

/* the angled fist's rise for a travel forward (COTA's steps, in a line between them) */
static Float sen_rp_rise( Float x )
{
	int i ;
	Float x0 = 0.0f, y0 = 0.0f ;

	if( x <= 0.0f ) return 0.0f ;
	for( i = 0 ; i < 20 ; i ++ ){
		Float x1 = sen_rp_out[1][i][0], y1 = sen_rp_out[1][i][1] ;
		if( x <= x1 || i == 19 ) return y0 + ( x - x0 ) * ( y1 - y0 ) / ( x1 - x0 ) ;
		x0 = x1 ;
		y0 = y1 ;
	}
	return y0 ;
}

/* the fist: routine_1 out / held / held at the floor / back / home, timer1 the step in it, timer0 its frames, mov where it is
   (dots from him), ofs where it sits at the floor, cnt the links out */
static void sen_rp_fist( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	SHL34_00_LOCAL_W *lw = SHL34_00_LW( ew ) ;
	PL34_LOCAL_W *tl = ( PL34_LOCAL_W * )pl_w->tlocal ;
	int id = ew->id, ty = id % 3 == 1 ? 0 : 1, i, stop = 0 ;
	Float fwd = pl_w->disp_dir ? 1.0f : -1.0f, up = id % 3 == 0 ? -1.0f : 1.0f ;
	Float x0 = sen_rp_start[id][0], y0 = sen_rp_start[id][1], x = lw->mov.x, y = lw->mov.y, h ;

	switch( ew->routine_1 ){
	case 0:	/* out */
		i = ew->timer1 ;
		if( !i ){
			x = x0 ;
			y = y0 ;
			lw->cnt = 0 ;
		} else {
			x = x0 + sen_rp_out[ty][i - 1][0] ;
			y = y0 + up * sen_rp_out[ty][i - 1][1] ;
			lw->cnt = sen_rp_cnt[ty][i] ;
			if( i >= sen_rp_out_n[ty] ) stop = 1 ;
			if( ew->hit_flag && ew->atck_flag ){
				stop = 1 ;
				if( !ew->em_w || !ew->em_w->chain_no ){
					scr_work.quake_level = 1 ;
					scr_work.quake_flag = 1 ;
					pl_se_req( pl_w, 48 ) ;
				}
			}
			ew->pos.x = pl_w->pos.x + fwd * DOT_X( x ) ;
			if( fwd > 0.0f ? ew->pos.x + DOT_X( 32.0f ) >= scr_work.scr_right : ew->pos.x - DOT_X( 32.0f ) <= scr_work.scr_left ) stop = 1 ;
			if( ( pl_w->pl_sw_now & KEY_PUNCH ) && ( pl_w->pl_sw_new & KEY_BACK ) ) stop = 1 ;
			h = ( pl_w->pos.y - pl_w->ground_y ) / DOT_Y( 1.0f ) + y ;	/* dots over the floor */
			if( up < 0.0f && h < 16.0f ){
				Float dx = sen_rp_out[ty][i - 1][0] - ( i > 1 ? sen_rp_out[ty][i - 2][0] : 0 ) ;
				Float dy = sen_rp_out[ty][i - 1][1] - ( i > 1 ? sen_rp_out[ty][i - 2][1] : 0 ) ;
				lw->ofs[0] = x - ( Float )( int )( ( 16.0f - h ) * dx / dy ) ;	/* where it sits: back on its line, 16 over the floor */
				lw->ofs[1] = y + ( 16.0f - h ) ;
				ew->routine_1 = 2 ;
				ew->timer1 = 0 ;
				break ;
			}
		}
		if( stop ){
			ew->routine_1 = 1 ;
			ew->timer1 = 0 ;
		} else ew->timer1 ++ ;
		break ;
	case 1:	/* held out */
	case 2:	/* held at the floor */
		ew->atck_flag = 0 ;
		if( ew->routine_1 == 2 ){
			x = lw->ofs[0] ;
			y = lw->ofs[1] ;
		}
		if( ++ ew->timer1 <= ( ew->routine_1 == 2 ? 4 : 3 ) ) break ;
		ew->routine_1 = 3 ;
		ew->timer1 = 0 ;
		/* fall through: back */
	case 3:
		ew->atck_flag = 0 ;
		i = ew->timer1 < 22 ? ew->timer1 : 21 ;
		x -= sen_rp_back[ty][i] ;
		y = ty ? y0 + up * sen_rp_rise( x - x0 ) : y0 ;
		ew->timer1 ++ ;
		if( x < x0 ){
			y = y0 ;
			ew->routine_1 = 4 ;
			ew->timer1 = 0 ;
		}
		break ;
	default:	/* home */
		x = x0 ;
		y = y0 ;
		if( ++ ew->timer1 >= 2 ) tl->fist_end_flag = 1 ;
		if( ew->timer1 > 5 ){
			ew->routine_0 ++ ;
			ew->disp_flag = 0 ;
			return ;
		}
		break ;
	}
	lw->mov.x = x ;
	lw->mov.y = y ;
	ew->pos.x = pl_w->pos.x + fwd * DOT_X( x ) ;
	ew->pos.y = pl_w->pos.y + DOT_Y( y ) ;
	hit_work_set( ew ) ;
	ew->disp_flag = 1 ;
	pl_char_move( ew ) ;
	ew->timer0 ++ ;
}

/* a link: COTA's places along the aim (the first, then a step each), shown once the fist has passed it (COTA's count) and only
   behind the fist; COTA's two pictures (the lines lit, then dark) two frames each, lit on the fist's frames 0-1, 4-5.. */
static void sen_rp_link_move( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	PLAYER_WORK *ef_w = ew->ef_w ;
	SHL34_00_LOCAL_W *flw = SHL34_00_LW( ef_w ) ;
	int id = ef_w->id, k = 5 - ew->timer1, t = ef_w->timer0 - 1 ;
	Float fwd = pl_w->disp_dir ? 1.0f : -1.0f ;

	if( ef_w->routine_0 >= 2 ){
		ew->routine_0 ++ ;
		ew->disp_flag = 0 ;
		return ;
	}
	if( t < 0 ) t = 0 ;
	ew->pos.x = pl_w->pos.x + fwd * DOT_X( ( Float )( sen_rp_link[id][0] + k * sen_rp_link[id][2] ) ) ;
	ew->pos.y = pl_w->pos.y + DOT_Y( ( Float )( sen_rp_link[id][1] + k * sen_rp_link[id][3] ) ) ;
	ew->disp_flag = k < flw->cnt && ( Float )( sen_rp_link[id][0] + k * sen_rp_link[id][2] ) < flw->mov.x ;
	pl_char_set2( ew, 21, ew->sub_type, ( t >> 1 ) & 1 ) ;
}

/*--------------------------------------------------------------*/
static void shl34_00_move( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	static void ( *shl34_00_punch_jmp[] )( PLAYER_WORK *ew, PLAYER_WORK *pl_w ) = {
		shl34_00_punch_fly, shl34_00_punch_turn, shl34_00_punch_back, shl34_00_punch_wait,
	} ;
	static void ( *shl34_00_link_jmp[] )( PLAYER_WORK *ew, PLAYER_WORK *pl_w ) = {
		shl34_00_link,
	} ;
	static void ( *shl34_00_catch_jmp[] )( PLAYER_WORK *ew, PLAYER_WORK *pl_w ) = {
		shl34_00_catch_fly, shl34_00_catch_turn, shl34_00_catch_back, shl34_00_catch_wait,
	} ;
	PL34_LOCAL_W *tl = ( PL34_LOCAL_W * )pl_w->tlocal ;

	ew->prio = pl_w->prio ;
	if( !ew->dir ){
		if( !ew->type ){
			if( !pl_w->routine_1 && pl_w->act_st == N_SPECIAL ){
				if( mod_ultimate( PL_SENTINEL ) && ew->id < 6 ) sen_rp_fist( ew, pl_w ) ;	/* Build 15: COTA's path */
				else shl34_00_punch_jmp[ew->routine_1]( ew, pl_w ) ;
			} else {
				ew->routine_0 ++ ;
				ew->disp_flag = 0 ;
				tl->fist_end_flag = 1 ;
				return ;
			}
		} else {
			if( pl_w->routine_1 || pl_w->act_st != N_SPECIAL ){
				ew->routine_0 ++ ;
				ew->disp_flag = 0 ;
				return ;
			}
			ew->disp_flag = 0 ;
			if( mod_ultimate( PL_SENTINEL ) && ew->ef_w->id < 6 ) sen_rp_link_move( ew, pl_w ) ;	/* Build 15 */
			else shl34_00_link_jmp[ew->routine_1]( ew, pl_w ) ;
		}
	} else {
		if( !ew->type ){
			if( pl_w->routine_1 != PL_CATCH || pl_w->act_st != N_CATCH ){
				ew->routine_0 ++ ;
				ew->disp_flag = 0 ;
				tl->fist_end_flag = 1 ;
				return ;
			} else {
				shl34_00_catch_jmp[ew->routine_1]( ew, pl_w ) ;
			}
		} else {
			if( pl_w->routine_1 != PL_CATCH || pl_w->act_st != N_CATCH ){
				ew->routine_0 ++ ;
				ew->disp_flag = 0 ;
				return ;
			} else {
				ew->disp_flag = 0 ;
				shl34_00_link_jmp[ew->routine_1]( ew, pl_w ) ;
			}
		}
	}
}

/*--------------------------------------------------------------*/
static void shl34_00_end( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	ew->routine_0 ++ ;
	ew->disp_flag = 0 ;
}

/*--------------------------------------------------------------*/
static void shl34_00_free( PLAYER_WORK *ew )
{
	Push_work( ew ) ;
}

/*==============================================================*/
static void shl34_00_spd_add( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	SHL34_00_LOCAL_W *lw = SHL34_00_LW( ew ) ;

	ew->spd.x += ew->acc.x ;
	ew->spd.y += ew->acc.y ;
	lw->mov.x = lw->mov.x + ew->spd.x ;
	lw->mov.y = lw->mov.y + ew->spd.y ;
}

/*==============================================================*/
static void shl34_00_follow( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	SHL34_00_LOCAL_W *lw = SHL34_00_LW( ew ) ;

	ew->pos.x = pl_w->pos.x + lw->ofs[0] + lw->mov.x ;
	ew->pos.y = pl_w->pos.y + lw->ofs[1] ;
	shl34_00_char_move( ew, pl_w ) ;
}

static void shl34_00_trail_move( PLAYER_WORK *ew, PLAYER_WORK *pl_w );

/*==============================================================*/
static void shl34_00_char_move( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	if( !ew->dir ) hit_work_set( ew ) ;
	pl_char_move( ew ) ;
	ew->disp_flag = scr_in_y_ck( ew ) ;
	shl34_00_trail_move( ew, pl_w ) ;
}

static int shl34_00_floor_ck( PLAYER_WORK *ew );

/*==============================================================*/
static int shl34_00_scr_ck( PLAYER_WORK *ew, Uint8 no )
{
	static Float width_tbl[2] = { 64.0f, 32.0f } ;

	if( ew->pos.x - width_tbl[no] < scr_work.scr_left ) return 1 ;
	if( ew->pos.x + width_tbl[no] > scr_work.scr_right ) return 1 ;
	return shl34_00_floor_ck( ew ) ;
}

/*==============================================================*/
static int shl34_00_floor_ck( PLAYER_WORK *ew )
{
	PLAYER_WORK *pl_w = ew->master_w ;

	if( pl_w->ground_y > ew->pos.y + -DOT_Y( 16.0f ) ){
		scr_work.quake_level = 1 ;
		scr_work.quake_flag = 1 ;
		pl_se_req( pl_w, 48 ) ;
		return 1 ;
	}
	return 0 ;
}

/*==============================================================*/
static void shl34_00_trail_move( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	static Sint16 arc_tbl[2][64] = { {
		0, 0, 0, 0, -0x100, -0x100, -0x200, -0x200,
		-0x300, -0x300, -0x400, -0x400, -0x500, -0x500, -0x600, -0x600,
		-0x700, -0x700, -0x700, -0x700, -0x800, -0x800, -0x800, -0x900,
		-0xA00, -0xA00, -0xA00, -0xB00, -0xB00, -0xB00, -0xC00, -0xC00,
		-0xD00, -0xE00, -0xE00, -0xE00, -0xF00, -0xF00, -0x1000, -0x1000,
		-0x1000, -0x1100, -0x1100, -0x1200, -0x1200, -0x1200, -0x1300, -0x1400,
		-0x1400, -0x1400, -0x1500, -0x1500, -0x1500, -0x1600, -0x1600, -0x1700,
		-0x1700, -0x1700, -0x1800, -0x1900, -0x1900, -0x1A00, -0x1B00, -0x1B00,
	}, {
		0, 0, 0, 0, 0x100, 0x100, 0x200, 0x200,
		0x300, 0x300, 0x400, 0x400, 0x500, 0x500, 0x600, 0x600,
		0x700, 0x700, 0x700, 0x700, 0x800, 0x800, 0x800, 0x900,
		0xA00, 0xA00, 0xA00, 0xB00, 0xB00, 0xB00, 0xC00, 0xC00,
		0xD00, 0xE00, 0xE00, 0xE00, 0xF00, 0xF00, 0x1000, 0x1000,
		0x1000, 0x1100, 0x1100, 0x1200, 0x1200, 0x1200, 0x1300, 0x1400,
		0x1400, 0x1400, 0x1500, 0x1500, 0x1500, 0x1600, 0x1600, 0x1700,
		0x1700, 0x1700, 0x1800, 0x1900, 0x1900, 0x1A00, 0x1B00, 0x1B00,
	} } ;
	SHL34_00_LOCAL_W *lw = SHL34_00_LW( ew ) ;
	SHL34_00_LOCAL_W *lw1, *elw = SHL34_00_LW( ew ) ;
	PLAYER_WORK *tw = ew, *first, *em_w ;
	Float dist, f20, fx, fy ;
	Sint16 len, step, rest ;
	int i ;
	Sint16 cnt ;

	dist = ew->pos.x - pl_w->pos.x - lw->ofs[0] ;
	if( 0 ) elw = elw + 1 ;
	if( !pl_w->disp_dir ) dist = -dist ;
	if( dist < 0.0f ) return ;
	f20 = (*SEN_REACH( pl_w->atck_level )).x * 1.6666666f / 256.0f ;
	len = dist / 1.6666666f ;
	step = f20 / 1.6666666f ;
	cnt = len / step ;
	lw->cnt = cnt ;
	if( !pl_w->atck_level ){
		rest = len % step ;
		ew->pos.y = (*SEN_REACH( pl_w->atck_level )).y * 2.142857f / 256.0f * cnt + ( mod_ultimate( PL_SENTINEL ) ? -( Float )shl34_00_arc_cota[rest & 31] * 2.142857f : arc_tbl[0][rest & 63] * 2.142857f / 256.0f ) + pl_w->pos.y + lw->ofs[1] ;
	} else if( pl_w->atck_level == 2 ){
		rest = len % step ;
		ew->pos.y = (*SEN_REACH( pl_w->atck_level )).y * 2.142857f / 256.0f * cnt + ( mod_ultimate( PL_SENTINEL ) ? ( Float )shl34_00_arc_cota[rest & 31] * 2.142857f : arc_tbl[1][rest & 63] * 2.142857f / 256.0f ) + pl_w->pos.y + lw->ofs[1] ;
	}
	if( ew->dir == 1 && !ew->type && ew->routine_1 < 1 ){
		em_w = pl_w->catch_w ;
		if( !em_w->wall_flag && em_w && em_w->vital_new ) catch_pos_set( ew, em_w ) ;
	}
	tw = tw->work_next ;
	first = tw ;
	lw1 = SHL34_00_LW( tw ) ;
	fx = pl_w->pos.x + lw1->ofs[0] ;
	fy = pl_w->pos.y + lw1->ofs[1] ;
	tw->pos.x = fx ;
	tw->pos.y = fy ;
	pl_char_move( first ) ;
	if( elw->cnt - 1 < 0 ) return ;
	i = 0 ;
	while( i < elw->cnt ){
		tw = tw->work_next ;
		if( !tw ) return ;
		fx += first->spd.x ;
		tw->pos.x = fx ;
		fy += first->spd.y ;
		tw->pos.y = fy ;
		if( first->cg_type != tw->cg_type ) pl_char_set2( tw, 21, tw->sub_type, first->cg_type ) ;
		i ++ ;
	}
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "shl34_00.c" End of File	*/
