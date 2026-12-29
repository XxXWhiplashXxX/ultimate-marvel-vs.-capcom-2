/* Akuma's special moves. */
#ifndef PL1E_DEF_H
#define PL1E_DEF_H

#include "types.h"

/* pl_sp_type */
#define	pl1e_sp_hadou			0	/* Gou Hadouken */
#define	pl1e_sp_shouryuu		1	/* Gou Shouryuuken */
#define	pl1e_sp_tatsumaki		2	/* Tatsumaki Zankuukyaku */
#define	pl1e_sp_jtatsumaki		3	/* Tatsumaki Zankuukyaku in the air */
#define	pl1e_sp_zankuu			4	/* Zankuu Hadouken */
#define	pl1e_sp_tenma			5	/* Tenma Gou Zankuu (air hyper) */
#define	pl1e_sp_ashura			6	/* Ashura Senkuu forward */
#define	pl1e_sp_ashura_b		7	/* Ashura Senkuu back */
#define	pl1e_sp_shungoku		8	/* Shun Goku Satsu (hyper) */
#define	pl1e_sp_gou_shouryuu	11	/* Messatsu Gou Shouryuu (hyper) */
#define	pl1e_sp_gou_hadou		13	/* Messatsu Gou Hadou (hyper) */
#define	pl1e_sp_kuujin			14	/* Tenma Kuujinkyaku */
#define	pl1e_sp_chouhatsu		15	/* taunt */
#define	pl1e_sp_snapback		16	/* Snap Back */
#define	pl1e_sp_gou_rasen		17	/* Messatsu Gou Rasen (hyper) */
#define	pl1e_sp_flip			18	/* mediums mod: Hyakki Shuu, the Demon Flip, on the ground and in the air */

/* atck_no: the character's own records in the hit table, after the common ATCK_ ones */
#define	pl1e_at_fwd_hp_1		0x12	/* Forward + HP overhead chop (step in), first hit */
#define	pl1e_at_fwd_hp_2		0x13	/* Forward + HP overhead chop, second hit on the animation's mark */
#define	pl1e_at_fwd_hk			0x14	/* Forward + HK hop kick */
#define	pl1e_at_kuujin			0x15	/* Tenma Kuujinkyaku (air dive kick, sp_kuujin) */
#define	pl1e_at_jump_lk			0x16	/* Jump LK (his own animation for every jump) */
#define	pl1e_at_jump_mk			0x17	/* Jump MK without up held (up+MK uses the common 0x10) */
#define	pl1e_at_jump_hk			0x18	/* Jump HK without up held (up+HK uses the common 0x11) */
#define	pl1e_at_stand_mk_2		0x19	/* Standing MK, second hit on the animation's mark */
#define	pl1e_at_upper			0x1a	/* Launcher (pl1e_upper) */
#define	pl1e_at_throw_k			0x20	/* Ground kick throw, set on the opponent */
#define	pl1e_at_throw_p			0x21	/* Ground punch throw, set on the opponent */
#define	pl1e_at_shungoku		0x22	/* Shun Goku Satsu (Raging Demon): the opponent's record when the flurry of hits ends */
#define	pl1e_at_guruma			0x23	/* Jigoku Guruma command throw (HCB+HK, catch_com_throw) */
#define	pl1e_at_air_throw		0x24	/* Air throw: lands with the opponent, then throws */
#define	pl1e_at_gou_shouryuu	0x4f	/* Messatsu Gou Shouryuu hyper, first record (later hits come from cg_flag1) */
#define	pl1e_at_t_kick			0x52	/* The partner's jumping kick as he comes in (t_kick) */
#define	pl1e_at_gou_rasen		0x53	/* Messatsu Gou Rasen hyper, its repeated rising hits */
#define	pl1e_at_gou_rasen_last	0x54	/* Messatsu Gou Rasen, the last and strongest hit */
#define	pl1e_at_gou_hadou		0x55	/* Messatsu Gou Hadou hyper beam (Akuma and shl1e_01's beam) */
#define	pl1e_at_tenma			0x57	/* Tenma Gou Zankuu (air fireball hyper) */
#define	pl1e_at_snapback		0x59	/* Snapback (sp_snapback) */

/* mediums mod: the rows put in after this game's for the medium specials (mod_moves.c), and the animations */
#define	pl1e_at_shouryuu_m		0x60	/* the medium Gou Shoryuken's first hit, */
#define	pl1e_at_shouryuu_m2		0x61	/* and its second */
#define	pl1e_at_tatsu_m			0x62
#define	pl1e_at_jtatsu_m		0x63
#define	pl1e_at_hadou_m			0x64
#define	pl1e_at_zankuu_m		0x65
#define	pl1e_at_dive			0x66	/* his dive on down + MK, a normal */
#define	pl1e_at_flip_slide		0x67	/* the Demon Flip's slide: light, medium, heavy flip */
#define	pl1e_at_flip_palm		0x6a
#define	pl1e_at_flip_kick		0x6d
#define	pl1e_at_flip_throw_p	0x70
#define	pl1e_at_flip_throw_k	0x71
#define	PL1E_ROW_CNT			0x72
#define	PL1E_SPR_DIVE			0x710c	/* that kick's drawing (sfa3_spr.c) */
#define	AKU_NML_DIVE			0x60	/* nml_no in that dive (pl_act.c has it too) */
#define	Char_Aku_Mod			26		/* a group the data leaves empty */
#define	AKU_SHOURYUU_M			0
#define	AKU_HADOU_M				1
#define	AKU_ZANKUU_M			2
#define	AKU_KUUJIN_M			3
#define	AKU_FLIP				4		/* the Demon Flip: from the ground, */
#define	AKU_FLIP_AIR			5		/* and in the air */
#define	AKU_FLIP_SLIDE			6		/* light, medium, heavy flip */
#define	AKU_FLIP_PALM			9
#define	AKU_FLIP_PALM_LAND		10
#define	AKU_FLIP_KICK			11
#define	AKU_FLIP_KICK_LAND		12
#define	AKU_FLIP_THROW_P		13		/* the hold and the leap, */
#define	AKU_FLIP_SLAM_P			14		/* the slam */
#define	AKU_FLIP_THROW_K		15		/* the spin up, */
#define	AKU_FLIP_DROP_K			16		/* the fall, */
#define	AKU_FLIP_SLAM_K			17		/* the slam, */
#define	AKU_FLIP_HOP_K			18		/* and the hop away */
#define	AKU_FB_CNT				116		/* the data's frame boxes; the flip's come after them */
#define	AKU_FB_PALM				116
#define	AKU_FB_GRAB_P			117
#define	AKU_FB_GRAB_K			118
#define	AKU_BOX_FLIP			140		/* boxes the data leaves empty */
#define	AKU_GRIP_FLIP			0x20	/* and holds */

/* the character's own work, in tlocal */
typedef struct PL1E_LOCAL_W {
	Uint8	hit_cnt;		/* Gou Shouryuuken: hits left that land */
	Uint8	guard_cnt;	/* Gou Shouryuuken: hits left that are guarded */
	Uint8	shot_flag;	/* the hadouken (shl1e_00 type 0) is out */
	Sint8	renda_cnt;	/* Messatsu Gou Hadou: presses left that hold the beam longer */
	Uint8	med_flag;	/* mediums mod: the special under way is the medium one */
	Uint8	flip_lv;	/* the Demon Flip's strength: light, medium, heavy */
	Uint8	flip_next;	/* its follow-up, asked for early: 1 punch, 2 kick */
	Uint8	flip_lever;	/* with the stick to a side */
	Uint8	dive_cnt;	/* the Demon Flip's dive kick: steps since it could last hit */
	Uint8	dive_hit;	/* and whether one of its hits wasn't guarded */
	COM_WORK	flip_w;	/* its command */
} PL1E_LOCAL_W;

#define	PL1E_LW( pl )	( ( PL1E_LOCAL_W * )( pl )->tlocal )

#endif
