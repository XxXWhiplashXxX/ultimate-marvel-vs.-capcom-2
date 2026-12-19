/* Mediums mod: teams of one, two or three. On the select screen, START after the first or second character is chosen
   ends the team there. The game always has three player works a side, so the places left over are filled with the
   side's first character and start every fight knocked out: the game then treats them as it does a lost partner. Both
   assist and both change buttons go to the one partner left, or do nothing when there is none.

   Who plays with fewer takes less damage: two thirds of it as a pair, a third alone, so each team has the vital of
   three. The red vital of a character alone is Skullgirls'. With no bench to get it back on, the snapback does it:
   landing one gives back two thirds of the red vital, a third from a partner, two thirds from both at once and nothing
   from one knocked out, and a team that lands one on a character alone takes all of it away. It holds a third of the
   bar at most against three and half against two, and there is none when both are alone. */
#include "player.h"
#include "vs_sys.h"
#include "pl_work.h"
#include "key.h"
#include "work.h"
#include "system.h"

Uint8 mod_team_size[2] = { 3, 3 } ;		/* each side's characters */
static struct {
	Uint32	time ;
	Uint8	red, part ;			/* the red vital before it, and the thirds given back */
} snap_w[2] ;							/* each side's last snapback, as one can hit two */
static Uint8 dmg_rest[6] ;				/* what each player's last hit left undivided, so small hits add up as they should */

/****************************************************************/
/*			Whether the player's place in the team is left out	*/
/****************************************************************/
int mod_team_out( PLAYER_WORK *pl_w )
{
	int no = pl_w - pl_work ;

	return no / 2 >= mod_team_size[no & 1] ;
}

/****************************************************************/
/*			A fight is set up: the places left out count as		*/
/*			knocked out											*/
/****************************************************************/
void mod_team_round_init( void )
{
	int i ;

	for( i = 0 ; i < 6 ; i ++ ) dmg_rest[i] = 0 ;
	for( i = 0 ; i < 2 ; i ++ ) snap_w[i].part = 0 ;
	for( i = 0 ; i < 2 ; i ++ ) vs_sys_work.ko_cnt[i] = 3 - mod_team_size[i] ;
}

/****************************************************************/
/*			The damage a team of fewer takes					*/
/****************************************************************/
void mod_team_damage( PLAYER_WORK *pl_w, Sint16 *dmg )
{
	int no = pl_w - pl_work ;
	int size, n ;

	size = mod_team_size[no & 1] ;
	if( size >= 3 || *dmg <= 0 ) return ;
	n = *dmg * size + dmg_rest[no] ;
	*dmg = n / 3 ;
	dmg_rest[no] = n % 3 ;
}

/****************************************************************/
/*			A snapback landed									*/
/****************************************************************/
void mod_team_snap( PLAYER_WORK *dm_w, PLAYER_WORK *at_w )
{
	int red, side = at_w->pl_no, part ;

	if( vs_sys_work.vs_st != VS_FIGHT ) return ;
	if( mod_team_size[0] == 1 && mod_team_size[1] == 1 ) return ;
	if( mod_team_size[at_w->pl_no] == 1 ){
		if( dm_w->vital_new <= 0 || at_w->vital_new <= 0 ) return ;
		if( !snap_w[side].part || Sys->play_timer - snap_w[side].time > 60 ){
			red = at_w->vital_red - at_w->vital_new ;
			snap_w[side].red = red > 0 ? red : 0 ;
			snap_w[side].part = 0 ;
			snap_w[side].time = Sys->play_timer ;
		}
		part = dm_w->team_no ? 1 : 2 ;
		if( part <= snap_w[side].part ) return ;
		at_w->vital_new += ( snap_w[side].red * part + 2 ) / 3 - ( snap_w[side].part ? ( snap_w[side].red * snap_w[side].part + 2 ) / 3 : 0 ) ;
		if( at_w->vital_new > at_w->vital_red ) at_w->vital_new = at_w->vital_red ;
		snap_w[side].part = part ;
	} else if( mod_team_size[dm_w->pl_no] == 1 ){
		if( dm_w->vital_new > 0 && dm_w->vital_red > dm_w->vital_new ) dm_w->vital_red = dm_w->vital_new ;
	}
}

/****************************************************************/
/*			The most red vital a character alone keeps			*/
/****************************************************************/
void mod_team_red_move( void )
{
	PLAYER_WORK *pl_w ;
	int i, most ;

	for( i = 0 ; i < 2 ; i ++ ){
		if( mod_team_size[i] != 1 ) continue ;
		pl_w = &pl_work[i] ;
		most = mod_team_size[i ^ 1] == 1 ? 0 : 144 / mod_team_size[i ^ 1] ;
		if( pl_w->vital_red - pl_w->vital_new > most ) pl_w->vital_red = pl_w->vital_new + most ;
	}
}

/****************************************************************/
/*			The button held as a fight starts, which swaps the	*/
/*			team's order: only characters that are there swap	*/
/****************************************************************/
Uint16 mod_team_order_sw( int side, Uint16 sw )
{
	if( mod_team_size[side] == 1 ) return 0 ;
	if( mod_team_size[side] == 2 && sw ) return KEY_A1 ;
	return sw ;
}
