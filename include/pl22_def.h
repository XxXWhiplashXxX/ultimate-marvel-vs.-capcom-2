/* Sakura's special moves. */
#ifndef PL22_DEF_H
#define PL22_DEF_H

#include "types.h"

/* pl_sp_type */
#define	pl22_sp_shouou	0	/* Shououken */
#define	pl22_sp_shunpu	1	/* Shunpukyaku */
#define	pl22_sp_chouhatsu	2	/* Taunt */
#define	pl22_sp_hadou	5	/* Hadouken */
#define	pl22_sp_midare	6	/* Midare Zakura (hyper) */
#define	pl22_sp_jhadou	7	/* Hadouken in the air */
#define	pl22_sp_shinkuu	8	/* Shinkuu Hadouken (hyper) */
#define	pl22_sp_dshinkuu	11	/* Shinkuu Hadouken, dark form (hyper) */
#define	pl22_sp_jshunpu	12	/* Shunpukyaku in the air */
#define	pl22_sp_jshouou	13	/* Shououken in the air */
#define	pl22_sp_haru	14	/* Haru Ichiban (hyper) */
#define	pl22_sp_ashura_f	16	/* Ashura Senkuu forward */
#define	pl22_sp_ashura_b	17	/* Ashura Senkuu back */
#define	pl22_sp_shungoku	18	/* Shun Goku Satsu (level 3 hyper) */
#define	pl22_sp_snapback	19	/* Snapback */
#define	pl22_sp_dark	20	/* The change to and from the dark form (level 3) */
#define	pl22_sp_otoshi	21	/* mediums mod: Sakura Otoshi (Street Fighter Alpha 3) */
#define	pl22_sp_jshinkuu		22	/* mediums mod: Shinkuu Hadouken in the air (hyper) */

/* atck_no: the character's own records in the hit table, after the common ATCK_ ones */
#define	pl22_at_fwd_hk			0x12	/* Forward + HK standing */
#define	pl22_at_throw_p_hit		0x20	/* Punch throw, the hits on the held opponent */
#define	pl22_at_throw_p			0x21	/* Punch throw, the final throw */
#define	pl22_at_throw_k_1		0x22	/* Kick throw, first record set on the opponent */
#define	pl22_at_throw_k			0x23	/* Kick throw, the throw itself (catch_type 1) */
#define	pl22_at_shungoku		0x24	/* Shun Goku Satsu: the opponent's record when the flurry ends */
#define	pl22_at_chouhatsu		0x3c	/* The taunt, which has a hit (sp_chouhatsu) */
#define	pl22_at_t_kick			0x3d	/* The partner's jumping kick as she comes in */
#define	pl22_at_win_ball		0x43	/* A win pose's falling, bouncing effect (shl22_00 types 2 and 3) */
#define	pl22_at_midare			0x47	/* Midare Zakura hyper, first record */
#define	pl22_at_shunpu_assist	0x4c	/* Shunpukyaku as a partner's attack (team_type 8) */
#define	pl22_at_shinkuu			0x51	/* Shinkuu Hadouken hyper (sp_shinkuu): her record and the sparks (shl22_00 type 5) */
#define	pl22_at_dshinkuu		0x55	/* Dark-form Shinkuu Hadouken hyper (sp_dshinkuu): her record and every third petal hit (shl22_01) */
#define	pl22_at_dshinkuu_2		0x56	/* Dark-form Shinkuu Hadouken, the other petal hits */
#define	pl22_at_jshunpu_land	0x5d	/* Air Shunpukyaku, the hit once she reaches the floor */
#define	pl22_at_haru			0x65	/* Haru Ichiban hyper, first record */
#define	pl22_at_shinkuu_last	0x67	/* Shinkuu Hadouken, the last round of sparks (sub_type 1) */
#define	pl22_at_snapback		0x6b	/* Snapback (sp_snapback) */
#define	pl22_at_upper_p			0x6c	/* Crouching HP launcher */
#define	pl22_at_upper_k			0x71	/* The kick launcher (standing) */

/* the character's own work, in tlocal */
typedef struct PL22_LOCAL_W {
	Float	save_x;			/* where the entrance stops; Midare Zakura's distance to the opponent */
	Uint16	cmd_cnt;		/* how far the win pose's command has got */
	Uint16	unk_06;
	Uint16	cmd_flag;		/* set once that command is done */
	Uint16	win5_flag;		/* set when win pose 5's effect has come near */
	Uint16	win6_flag;		/* and win pose 6's */
	Sint8	armor_end;		/* how the Shououken's run ended: 1 she rose, 2 it was guarded or ran out */
	Sint8	armor_flag;		/* set while a move takes hits */
	Uint8	unk_10[0x15 - 0x10];
	Uint8	renda_cnt;		/* the dark Shinkuu Hadouken: presses left that hold it longer */
	Uint8	med_flag;		/* 16: mediums mod: this special is the medium one */
	Uint8	oto_cnt;		/* 17: mediums mod: Sakura Otoshi's hammers so far */
	Uint8	oto_next;		/* 18: a punch pressed while a strike plays out: the next follows by itself */
	Uint8	hold_timer;		/* 19: mediums mod: how long the air Shinkuu may still hold someone the Otoshi hit */
	struct PLAYER_WORK *carry_w;		/* the opponent Midare Zakura carries */
} PL22_LOCAL_W;

/* mediums mod: the animations mod_moves.c adds to her specials: the mediums of Marvel Super Heroes vs. Street
   Fighter, whose drawings this game still has, and Sakura Otoshi's, drawn from Street Fighter Alpha 3 */
#define	SAK_SPECIALS		49
#define	SAK_CH_SHOUOU		49
#define	SAK_CH_RISE			50
#define	SAK_CH_SHUNPU		51
#define	SAK_CH_JSHUNPU		52
#define	SAK_CH_JHADOU		53
#define	SAK_CH_JSHOUOU		54
#define	SAK_CH_LAND			55
#define	SAK_CH_OTO_START	56
#define	SAK_CH_OTO_LEAP		57
#define	SAK_CH_OTO_HAMMER	58
#define	SAK_CH_OTO_FALL		59
#define	SAK_CH_OTO_LAND		60
#define	SAK_CH_OTO_MISS		61
#define	SAK_CH_JRISE		62
#define	SAK_CH_JLAND		63
#define	SAK_CH_CNT			64

#define	pl22_at_shouou_m		0x3f	/* mediums mod: the medium rows */
#define	pl22_at_hadou_m			0x45
#define	pl22_at_jhadou_m		0x4f
#define	pl22_at_jshouou_m		0x5e	/* the light's: 0x5f is its rising hits' */
#define	pl22_at_otoshi			0x25	/* mediums mod: Sakura Otoshi, in a row the game leaves empty */

#define	PL22_SPR_OTOSHI		0x7041	/* 18: sfa3_spr.c's */

#define PL22_LW( pl )	( ( PL22_LOCAL_W * )( pl )->tlocal )

#endif
