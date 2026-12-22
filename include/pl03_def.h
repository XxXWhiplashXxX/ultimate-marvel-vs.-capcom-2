/* Morrigan's special moves. */
#ifndef PL03_DEF_H
#define PL03_DEF_H

#include "types.h"

/* pl_sp_type */
#define	pl03_sp_soul			1	/* Soul Fist */
#define	pl03_sp_blade			2	/* Shadow Blade */
#define	pl03_sp_vector			3	/* Vector Drain */
#define	pl03_sp_slumber			4	/* mediums mod: Eternal Slumber (hyper), from the first Marvel vs. Capcom */
#define	pl03_sp_illusion		6	/* Darkness Illusion (hyper) */
#define	pl03_sp_shower			7	/* Finishing Shower (hyper) */
#define	pl03_sp_chouhatsu		8	/* The taunt */
#define	pl03_sp_silhouette		9	/* Silhouette Blade (hyper) */
#define	pl03_sp_snapback		14	/* The snapback */
#define	pl03_sp_shell			15	/* Shell Kick (in the air) */

/* atck_no: the character's own records in the hit table, after the common ATCK_ ones */
#define	pl03_at_jdown_hk		0x12	/* Jump HK with the stick down (stops the jump) */
#define	pl03_at_fwd_hk			0x13	/* Stand HK with the stick forward */
#define	pl03_at_shell			0x17	/* Shell Kick in the air (sp_shell) */
#define	pl03_at_crouch_lp_2		0x1b	/* Crouch LP, second hit */
#define	pl03_at_dback_hp		0x1c	/* Crouch HP with the stick back */
#define	pl03_at_throw_p			0x20	/* Punch throw */
#define	pl03_at_vector			0x21	/* Vector Drain's throw (vector_catch_leave) */
#define	pl03_at_air_throw_p		0x22	/* Punch air throw */
#define	pl03_at_throw_k			0x23	/* Kick throw's grip (pls03_01) */
#define	pl03_at_slumber			0x24	/* mediums mod: Eternal Slumber's end (mod_moves.c fills this row and the next ones) */
#define	pl03_at_slumber_heart	0x25	/* its heart (shl03_04) */
#define	pl03_at_blade_m			0x28	/* the medium Shadow Blade; its rise is the next two */
#define	pl03_at_jblade_m		0x2b	/* in the air */
#define	pl03_at_blade_h			0x31	/* Shadow Blade, heavy (48+level); also its variable counter */
#define	pl03_at_upper		0x36	/* The launcher (pl03_upper) */
#define	pl03_at_soul			0x37	/* Soul Fist on the ground (Morrigan and shl03_00) */
#define	pl03_at_jsoul			0x38	/* Soul Fist in the air (Morrigan and shl03_00) */
#define	pl03_at_t_kick			0x39	/* Tag-in jumping kick (t_kick_init) */
#define	pl03_at_snapback		0x3a	/* Snapback (sp_snapback) */
#define	pl03_at_illusion		0x3b	/* Darkness Illusion's dash, ground and air */
#define	pl03_at_illusion_air	0x3f	/* Darkness Illusion's hits in the air (cg_type 63) */
#define	pl03_at_jillusion_end	0x44	/* Darkness Illusion in the air: the last hit */
#define	pl03_at_shower			0x45	/* Finishing Shower (sp_shower, on Morrigan) and its shots' heads and tails */
#define	pl03_at_shower_hit		0x46	/* A Finishing Shower head's hit on its animation's mark */
#define	pl03_at_shower_next		0x47	/* Finishing Shower shots put out by an effect (pls03_00): head, tail and burst */
#define	pl03_at_silhouette		0x48	/* Silhouette Blade (hyper, sp_silhouette) */

/* mediums mod: the animations mod_moves.c adds, in a group this game leaves empty */
#define	Char_Mori_Mod			28
enum {
	MORI_BLADE_M, MORI_JBLADE_M,	/* the medium Shadow Blade, on the ground and in the air */
	MORI_SLUM_POSE, MORI_SLUM_RISE,	/* Eternal Slumber: her pose, and as she blows the heart */
	MORI_HEART, MORI_HEART_HIT,
	MORI_CURTAIN_CLOSE, MORI_CURTAIN_SHUT, MORI_CURTAIN_OPEN,
	MORI_SLUM_SCENE,				/* eight poses */
	MORI_SLUM_LAND = MORI_SLUM_SCENE + 8, MORI_SLUM_END,
	MORI_LILITH,					/* Lilith beside her as she blows the heart */
	MORI_BED_BACK, MORI_BED_FRONT,	/* the bats they lie on */
	MORI_BEAT,						/* a small heart over the curtain: four, each a place further on */
	MORI_MOD_CNT = MORI_BEAT + 4
} ;

#define SPR_SHARE_EF	0x305	/* mediums mod: the ef_no of a work whose sprite repeats its cells (sprite.c's part_share) */

/* PL03_LOCAL_W's slumber: where Eternal Slumber is */
enum { SLUM_NONE, SLUM_HEART, SLUM_MISS, SLUM_CATCH, SLUM_SHUT, SLUM_LIT, SLUM_DARK, SLUM_OPEN, SLUM_END } ;

/* the character's own work, in tlocal */
typedef struct PL03_LOCAL_W {
	struct PLAYER_WORK *em_w;		/* the opponent caught */
	struct PLAYER_WORK *double_w;	/* the double of her throw (shl03_03) */
	Sint16	slumber_x;		/* mediums mod: the middle of the screen when the curtain shut */
	Uint16	dash_sw;		/* the stick when an air dash starts */
	Sint8	bat_mode;		/* the mode the bats (pls03_02) follow */
	Uint8	double_flag;	/* set by the double (shl03_03) when it has appeared, and when it is gone */
	Sint8	drop_flag;		/* tells the double to drop */
	Sint8	kick_cnt;		/* extra kicks */
	Sint8	release_flag;	/* set when the hyper throw's last hit lets the opponent go */
	Uint8	unk_11;
	Sint8	col_timer;		/* a colour change counting down */
	Sint8	gacha_flag;		/* the stick is shaken this frame; the flashes (pls03_00) turn faster */
	Uint8	renda_cnt;		/* presses left to make a hyper combo last longer */
	Uint8	shot_cnt;		/* shots still out */
	Sint8	spark_no;		/* which pair of hit sparks */
	Uint8	slumber;		/* mediums mod: SLUM_*, for its heart and curtain (shl03_04) */
	Uint8	slumber_no;		/* mediums mod: the pose behind the curtain */
	Uint8	dash_flag;		/* in an air dash */
	Uint8	shot_flag;		/* a Soul Fist (shl03_00) is out */
	Sint8	leave_flag;		/* set when the throw's grip (pls03_01) lets go */
	Uint8	dash_ef_flag;	/* the dash effect is on */
} PL03_LOCAL_W;

#endif
