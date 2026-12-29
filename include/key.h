/* The stick and buttons, as a side's switch words (SW_WORK) and a player's (pl_sw_new and the
   rest) hold them. A player's words have left and right turned by the facing (pl_sw_set):
   KEY_FORWARD is toward the opponent, KEY_BACK away. */
#ifndef KEY_H
#define KEY_H

#include "types.h"

#define KEY_START	0x8000
#define KEY_UP		0x2000
#define KEY_DOWN	0x1000
#define KEY_LEFT	0x0800
#define KEY_RIGHT	0x0400
#define KEY_FORWARD	0x0800
#define KEY_BACK	0x0400
#define KEY_LEVER	0x3c00	/* any direction */

#define KEY_LP		0x0200	/* light punch */
#define KEY_HP		0x0100	/* heavy punch */
#define KEY_A1		0x0080	/* assist 1 */
#define KEY_LK		0x0040	/* light kick */
#define KEY_HK		0x0020	/* heavy kick */
#define KEY_A2		0x0010	/* assist 2 */
#define KEY_MP		0x0008	/* mediums mod: medium punch (an unused switch in the original) */
#define KEY_MK		0x0004	/* mediums mod: medium kick (an unused switch in the original) */

#define KEY_PUNCH	0x0300	/* either punch */
#define KEY_KICK	0x0060	/* either kick */
#define KEY_LIGHT	0x0240	/* either light attack */
#define KEY_HEAVY	0x0120	/* either heavy attack */
#define KEY_ASSIST	0x0090	/* either assist */
#define KEY_ATCK	0x0360	/* any of the four attack buttons */
#define KEY_BUTTON	0x03f0	/* any of the six buttons */
#define KEY_MEDIUM	0x000c	/* mediums mod: either medium attack */
#define KEY_NML		0x036c	/* mediums mod: any of the six attack buttons, mediums included */
/* mediums mod: a medium counts as its light as well, for the specials; its own bit stays, for the normals. So that
   L+M can be told from M alone, two more unused bits say the light itself is held */
#define KEY_LP_REAL	0x0002
#define KEY_LK_REAL	0x0001
#define KEY_SFA		0x4000	/* mediums mod: in atck_lever alone: a command normal that is Street Fighter Alpha 3's (pl_act.c) */
#define KEY_NO_LL	0x4000	/* in pad_sw alone: light, light does not give the medium */
#define KEY_KK_STOP	0x4000	/* in pl_stop_now alone: two kicks were pressed during the hit stop */
#define MOD_SW_RAPID	0	/* mod_switch's: light, light gives another light (with KEY_NO_LL) */
#define MOD_SW_KK_JUMP	1	/* two kicks super jump */
#define MOD_SW_NO_MED	2	/* the medium buttons are switched off: the ultimate versions keep MvC2's 4-button commands */
#define MOD_SW_TAUNT	3	/* the coin button is held: the home game's taunt */
#define MOD_SW_EASY	4	/* EASY INPUTS: fewer presses for mashed moves, more time for sequences */
#define MOD_SW_LPLK	5	/* LP+LK MOVES: Drill Claw and its like are LP+LK, and LP+LK no longer tags */
#define MOD_SW_LPLK_ON( side )	( mod_switch( side, MOD_SW_LPLK ) && !mod_switch( side, MOD_SW_NO_MED ) )
#define KEY_EXTRA	0x000f	/* all the bits the mod adds */
/* the light's bit from its medium or from its REAL bit */
#define KEY_MED_ADD( w )	( ( w ) | ( ( w ) & KEY_MP ) << 6 | ( ( w ) & KEY_MK ) << 4 | ( ( w ) & KEY_LP_REAL ) << 8 | ( ( w ) & KEY_LK_REAL ) << 6 )
/* a pad's own word: the REAL bits set from its lights, then the mediums' lights */
#define KEY_MED_WORD( w )	KEY_MED_ADD( ( w ) | ( ( w ) & KEY_LP ) >> 8 | ( ( w ) & KEY_LK ) >> 6 )

/* the switches of one side (sw_work), or of the cabinet */
typedef struct SW_WORK {
	Uint16	now;		/* 000: held */
	Uint16	old;		/* 002: held the frame before */
	Uint16	on;		/* 004: newly pressed */
	Uint16	off;		/* 006: newly released */
	Uint16	trg_r;		/* 008: a pad's right trigger */
	Uint16	trg_l;		/* 00a: and its left */
	Sint16	stick_x;	/* 00c: a pad's stick */
	Sint16	stick_y;
	Uint16	rep;		/* 010: held keys given again while they repeat (key_repeat) */
	Uint16	rep_cnt;	/* 012: the frames they have been held */
} SW_WORK;

#endif
