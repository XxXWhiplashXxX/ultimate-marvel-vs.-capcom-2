/* Mediums mod: the moves of Street Fighter Alpha 3's that Ryu, Ken and Chun-Li did not have here. mod_moves.c adds their
   animations and attack rows to their data; their own files play them; sfa3_spr.c has their drawings. */
#ifndef MOD_SFA3_H
#define MOD_SFA3_H

/* animations, after the character's own: Ryu's and Ken's in group 20 */
#define	RYU_CH_ELBOW		13
#define	KEN_CH_STEP			10
#define	CHUN_CH_FLIP		15	/* group 20: Kouhou Kaiten Kyaku */
#define	CHUN_CH_FLIP_LAND	16
#define	CHUN_CH_SBK_START	30	/* Char_Special: Spinning Bird Kick */
#define	CHUN_CH_SBK_SPIN	31
#define	CHUN_CH_SBK_END		32
#define	CHUN_CH_SBK_JSTART	33

#define	ZAN_CH_HB			5	/* group 20: Zangief's headbutt, */
#define	ZAN_CH_HB_LAND		6
#define	ZAN_CH_AHB			9	/* air headbutt */
#define	ZAN_CH_KNEE			10	/* and air knee drop */

#define	DHAL_CH_CHARGE		19	/* group 20: Dhalsim's Yoga Shock, held, */
#define	DHAL_CH_SHOCK		20	/* and let go of; */
#define	DHAL_CH_STREAM		21	/* and Yoga Stream */
#define	DHAL_SHOCK_HOLD		33	/* frames LP is held for Yoga Shock */

#define	SFA_STEP		3	/* Knee Bazooka: a step forward */
#define	PL_SPR_SFA			0x7053	/* their drawings (sfa3_spr.c), after Sakura Otoshi's */

/* attack rows, in rows this game leaves unused */
#define	pl00_at_elbow		0x40	/* and 0x41, its second hit */
#define	pl27_at_step_kick	0x53
#define	pl01_at_headbutt	0x2c
#define	pl01_at_air_hb		0x2d
#define	pl01_at_knee_mk		0x2f
#define	pl25_at_shock		0x2c
#define	pl25_at_stream		0x2d
#define	pl25_at_stream_last	0x2e
#define	pl1b_at_flip		0x24	/* and 0x25, its second hit */
#define	pl1b_at_sbk			0x26	/* every strength's: the last turn's hit, */
#define	pl1b_at_sbk_on		0x27	/* and the turns' before it */
#define	pl1b_at_jsbk		0x29
#define	pl1b_at_jsbk_on		0x2a

/* a frame's cg_type: what its owner does on it */
#define	SFA_HIT			1		/* a new hit begins */
#define	SFA_LEAP		2		/* she leaves the ground */
#define	SFA_TURN_END	0xff	/* a turn of the spin ends */

struct PLAYER_WORK ;
extern void mod_sfa_move( struct PLAYER_WORK *pl_w ) ;	/* mod_moves.c */

#endif
