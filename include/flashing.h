/* The screen's flash (flashing.c). */
#ifndef FLASHING_H
#define FLASHING_H

#include "types.h"

extern void flash_blink_set( void );
extern void flash_white_set( void );
extern void flash_ko_set( void );
extern void flash_long_set( void );
extern void flash_dark_long_set( void );
extern void flash_dark_set( void );
extern void flash_finish_set( void );
extern void flash_ending_set( void );
extern void flash_move( void );
extern Sint32 flash_flag_get( void );
extern int mod_black_bg_tm ;	/* mediums mod: frames left of a black stage that still shows the fighters */
extern int mod_white_bg_tm ;	/* mediums mod: frames left of a white screen, with no stage or gauges */
extern int mod_white_pl ;	/* mediums mod: whether the fighters show on it */
extern void nlObjPutSetOnWhite( int on ) ;	/* mediums mod: paint additive models over a white screen */

#endif
