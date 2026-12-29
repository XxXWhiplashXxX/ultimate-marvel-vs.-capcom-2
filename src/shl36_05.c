/* Mediums mod: Thanos's effect 05 (character 36's shot 05): what his moves from Marvel Super Heroes send
   out, with that game's places, speeds and boxes (their animations are mod_moves.c's tha_set's): the
   boulder of the rock pillar (0), a flame of the wave of fire (1), and the Time or the Mind Gem's ring (2) with the
   half of it that is behind the players (3). */
#include "player.h"
#include "vec.h"
#include "hit_work.h"
#include "work.h"
#include "hit.h"
#include "sound.h"
#include "effect.h"
#include "pl_sub.h"
#include "o_sub1.h"
#include "pl_act.h"
#include "pl_char.h"
#include "pl_color.h"
#include "pl36_def.h"

#define SHL36_05_BOULDER	0
#define SHL36_05_FLAME		1
#define SHL36_05_RING		2
#define SHL36_05_FAR		3

#define SHL36_05_FLAMES		6	/* the wave's flames, each set by the one before it */
#define SHL36_05_RING_SPD	DOT_X( 7.0f )
#define SHL36_05_FAR_TIME	10	/* the far half goes with the ring at first, then stays where it is */
#define SHL36_05_HOLD_TIME	30	/* the ring stays on the player it takes */

static void shl36_05_main( PLAYER_WORK *ew );

/****************************************************************/
PLAYER_WORK *shl36_05_set( PLAYER_WORK *pl_w, Uint8 type )
{
	PLAYER_WORK *ew ;

	if( ( ew = work_get( 0, CHAIN_SHL, LIST_TOP ) ) ){
		ew->jmp_addr = shl36_05_main ;
		ew->master_w = pl_w ;
		ew->pl_type = pl_w->pl_type ;
		ew->type = type ;
		ew->sub_type = 0 ;
		ew->ef_no = 0x3605 ;
		ew->pos = pl_w->pos ;
	}
	return ew ;
}

static void shl36_05_init( PLAYER_WORK *ew, PLAYER_WORK *pl_w );
static void shl36_05_move( PLAYER_WORK *ew, PLAYER_WORK *pl_w );
static void shl36_05_free( PLAYER_WORK *ew );

/*==============================================================*/
static void shl36_05_main( PLAYER_WORK *ew )
{
	if( !ew->routine_0 ) shl36_05_init( ew, ew->master_w ) ;
	else shl36_05_move( ew, ew->master_w ) ;
}

/*==============================================================*/
/*			The first flame, the boulder and the ring start		*/
/*			from him; sub_type counts the flames after it,		*/
/*			which have their places already						*/
/*==============================================================*/
static void shl36_05_init( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	static Uint8 shl36_05_atck[4] = { pl36_at_boulder, pl36_at_flame, pl36_at_time, 0 } ;
	static Uint8 shl36_05_char[4] = { PL36_CH_BOULDER, PL36_CH_FLAME, PL36_CH_RING, PL36_CH_RING_FAR } ;
	static Float shl36_05_ofs[4][2] = {
		{ DOT_X( 136.0f ), DOT_Y( 64.0f ) }, { DOT_X( 84.0f ), -DOT_Y( 8.0f ) }, { 0.0f, 0.0f }, { 0.0f, 0.0f },
	} ;
	int i ;
	Float x ;
	Float spd = 0.0f ;
	Sint16 dir = ew->disp_dir ;	/* a flame after the first keeps its own side */
	int again = ew->type == SHL36_05_FLAME && ew->sub_type ;

	ew->routine_0 ++ ;
	CHAR_PART_COPY( ew, pl_w ) ;
	if( again ) ew->disp_dir = dir ;
	ew->disp_flag = 1 ;
	ew->pl_no = pl_w->pl_no ;
	ew->pl_type = pl_w->pl_type ;
	ew->atck_level = pl_w->atck_level ;
	ew->work_no = pl_w->work_no ;
	ew->col_cnt = pl_w->col_cnt ;
	ew->scale = pl_w->scale ;
	ew->prio = 0 ;	/* in front of the players */
	ew->size_front = ew->size_back = 32 ;
	ew->routine_1 = 0 ;
	ew->atck_flag = ew->dm_flag = 0 ;
	if( ew->type != SHL36_05_FAR ){
		ew->atck_flag = HIT_ON | HIT_SHOT ;
		if( ew->type != SHL36_05_FLAME ) ew->dm_flag = HIT_ON | HIT_SHOT ;
		ew->atck_no = shl36_05_atck[ew->type] ;
		HIT_RESET( ew ) ;
	}
	if( !again ){
		x = shl36_05_ofs[ew->type][0] ;
		if( !ew->disp_dir ) x = -x ;
		ew->pos.x = pl_w->pos.x + x ;
		ew->pos.y = pl_w->pos.y + shl36_05_ofs[ew->type][1] ;
	}
	if( ew->type == SHL36_05_BOULDER ){
		spd = DOT_X( 8.0f ) ;
		pl_color_trans( pl_w, 2, 2, 1 ) ;
	} else if( ew->type >= SHL36_05_RING ){
		spd = SHL36_05_RING_SPD ;
		ef_color_set( pl_w, 3, 10, 1 ) ;
		if( ew->sub_type ) for( i = 0 ; i < 16 ; i ++ ){	/* the Mind Gem's: red and blue changed over */
			Uint16 *c = &col_work[pl_w->col_no + 3].col[i] ;

			*c = ( *c & 0xf0f0 ) | ( *c & 15 ) << 8 | ( *c >> 8 & 15 ) ;
		}
	}
	if( ew->type == SHL36_05_FAR ){
		ew->prio = 11 ;	/* behind them */
		ew->timer0 = SHL36_05_FAR_TIME ;
	}
	if( !ew->disp_dir ) spd = -spd ;
	ew->spd.x = spd ;
	ew->spd.y = ew->acc.x = ew->acc.y = 0.0f ;
	pl_char_set( ew, Char_Special, shl36_05_char[ew->type] ) ;
}

static void shl36_05_boulder( PLAYER_WORK *ew );
static void shl36_05_flame( PLAYER_WORK *ew, PLAYER_WORK *pl_w );
static void shl36_05_ring( PLAYER_WORK *ew );
static void shl36_05_far( PLAYER_WORK *ew );

/*--------------------------------------------------------------*/
static void shl36_05_move( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	switch( ew->type ){
	case SHL36_05_BOULDER :
		shl36_05_boulder( ew ) ;
		break ;
	case SHL36_05_FLAME :
		shl36_05_flame( ew, pl_w ) ;
		break ;
	case SHL36_05_RING :
		shl36_05_ring( ew ) ;
		break ;
	default :
		shl36_05_far( ew ) ;
		break ;
	}
}

/*==============================================================*/
static void shl36_05_boulder( PLAYER_WORK *ew )
{
	if( ew->hit_flag || ew->hit_box_no ){
		shl36_05_free( ew ) ;
		return ;
	}
	pl_char_move( ew ) ;
	ew->pos.x += ew->spd.x ;
	if( !scr_in_x_ck( ew ) ){
		shl36_05_free( ew ) ;
		return ;
	}
	hit_work_set( ew ) ;
}

/*==============================================================*/
/*			Its frames ask for its sound and for the next one	*/
/*==============================================================*/
static void shl36_05_flame( PLAYER_WORK *ew, PLAYER_WORK *pl_w )
{
	PLAYER_WORK *nw ;

	if( pl_char_move( ew ) < 0 ){
		shl36_05_free( ew ) ;
		return ;
	}
	if( ew->cg_prm & PL36_ROCK_SE ) mvc1_snd_req( PL36_SND_FLAME ) ;
	ew->cg_prm = 0 ;
	if( ( ew->cg_type & PL36_ROCK_SHOT ) && ew->sub_type < SHL36_05_FLAMES - 1 && ( nw = shl36_05_set( pl_w, SHL36_05_FLAME ) ) ){
		nw->sub_type = ew->sub_type + 1 ;
		nw->disp_dir = ew->disp_dir ;
		nw->pos = ew->pos ;
		nw->pos.x += ew->disp_dir ? DOT_X( 48.0f ) : -DOT_X( 48.0f ) ;
	}
	ew->cg_type = 0 ;
	hit_work_set( ew ) ;
}

/*==============================================================*/
/*			The ring does no damage: whoever it takes is at half	*/
/*			speed for a while, or with the Mind Gem's (sub_type	*/
/*			1) has left and right changed over. Blocked, or met	*/
/*			by another shot, it is gone							*/
/*==============================================================*/
static void shl36_05_ring( PLAYER_WORK *ew )
{
	PLAYER_WORK *em_w = ew->em_w ;

	switch( ew->routine_1 ){
	case 0 :
		if( ew->hit_flag && !( ew->hit_flag & ( HR_GUARD | HR_KIND_MASK | HR_ARMOR ) ) && em_w && em_w->vital_new ){
			ew->routine_1 = 1 ;
			ew->timer0 = SHL36_05_HOLD_TIME ;
			ew->atck_flag = ew->dm_flag = 0 ;
			if( ew->sub_type ){	/* the Mind Gem's */
				mvc1_snd_req( PL36_SND_SWAP ) ;
				em_w->gem_swap = PL36_GEM_TIME ;
			} else em_w->gem_slow = PL36_GEM_TIME ;
			return ;
		}
		if( ew->hit_flag || ew->hit_box_no ) break ;
		pl_char_move( ew ) ;
		ew->pos.x += ew->spd.x ;
		if( !scr_in_x_ck( ew ) ){
			mvc1_snd_req( PL36_SND_GEM_END ) ;
			shl36_05_free( ew ) ;
			return ;
		}
		hit_work_set( ew ) ;
		return ;
	case 1 :
		pl_char_move( ew ) ;
		ew->pos.x = em_w->pos.x ;
		if( -- ew->timer0 > 0 ) return ;
		break ;
	default :
		if( pl_char_move( ew ) < 0 ) shl36_05_free( ew ) ;
		return ;
	}
	ew->routine_1 = 2 ;
	ew->atck_flag = ew->dm_flag = 0 ;
	mvc1_snd_req( PL36_SND_GEM_END ) ;
	pl_char_set( ew, Char_Special, PL36_CH_RING_END ) ;
}

/*--------------------------------------------------------------*/
static void shl36_05_far( PLAYER_WORK *ew )
{
	if( pl_char_move( ew ) < 0 ){
		shl36_05_free( ew ) ;
		return ;
	}
	if( ew->timer0 ){
		ew->timer0 -- ;
		ew->pos.x += ew->spd.x ;
	}
}

/*--------------------------------------------------------------*/
static void shl36_05_free( PLAYER_WORK *ew )
{
	ew->disp_flag = 0 ;
	Push_work( ew ) ;
}

/*==============================================================*/
/*	End of File.												*/
/*==============================================================*/
/* "shl36_05.c" End of File	*/
