"""Checks the mod's buttons without the game: takes the real input routines out of src/, compiles them into a small
program that presses buttons, and compares what they do with what the mod promises. Needs gcc; run from the top folder.
"""
import os
import re
import subprocess
import sys
import tempfile


def read(path):
    with open(path, encoding="latin-1") as f:
        return f.read()


def routine(path, first_line):
    """One whole routine, from its first line to the brace that closes it."""
    text = read(path)
    start = text.index(first_line + "\n{")
    return text[start:text.index("\n}", start) + 3]


def table(path, name):
    """One of the game's tables."""
    text = read(path)
    start = text.index("static Uint16 " + name)
    return text[start:text.index("} ;", start) + 3] + "\n"


def between(path, first, last):
    """The lines from the one that starts with first up to last."""
    text = read(path)
    start = text.index(first)
    return text[start:text.index(last, start)]


COM, ACT, SUB, DC = "src/pl_com.c", "src/pl_act.c", "src/pl_sub.c", "src/dc/system.c"

# Just enough of the game's own variables for its routines to run
HEAD = r'''
#include <stdio.h>
#include <string.h>
typedef unsigned char Uint8 ;
typedef signed char Sint8 ;
typedef unsigned short Uint16 ;
#include "bits.h"
typedef struct { Uint16 now, old, on, off ; } SW_WORK ;
typedef struct { Uint16 pl_new_lvbt, pl_now_lvbt, pl_last_lvbt, pl_old_lvbt, pl_old2_lvbt, pl_sw_new, pl_sw_now, pl_sw_old;
	int pl_dir, cpu_flag, cpu_sp_flag, cpu_sp_no, pl_no, nml_no, atck_pk, gem_swap, gem_sw ; SW_WORK pad_sw ; } PLAYER_WORK ;
typedef struct { int timer, step, cnt ; Uint16 sw ; } COM_WORK ;
typedef struct { unsigned on ; } PAD ;
#define COM_ALL_SW 0x8000
#define COM_SW_NOW 0x0040
static PLAYER_WORK pl_work[2] ;
static SW_WORK sw_work[2] ;
static PAD pad[2], *port_peri[2] = { &pad[0], &pad[1] } ;
static struct { Uint16 key_config[2][6] ; } option_w = { { { 0, 1, 2, 3, 4, 5 }, { 0, 1, 2, 3, 4, 5 } } } ;
static Uint16 key_on[2][6] ;
static Uint16 got ;
static Uint8 com_sw_ok( PLAYER_WORK *p, Uint16 *c, COM_WORK *w, Uint16 sw ){ got = sw ; return 1 ; }
#define com_ok com_sw_ok
static Sint8 rapid_tbl[2][4] = { { 1, 2, 0, 2 }, { 1, 2, 1, 2 } } ;
static int switches, rapid_who ;	/* rapid_who: a character with rapid fire, on the ground */
static int rapid_ok( PLAYER_WORK *p ){ return switches & 1 && rapid_who ; }	/* the player's own, as F1 has them */
static int mod_switch( int side, int which ){ return switches >> which & 1 ; }
/* anyone but the Wolverines, whose second jab isn't repeated */
static int wolv_jab2_ck( PLAYER_WORK *p ){ return 0 ; }
static int hay_mk_ck( PLAYER_WORK *p, const signed char *t ){ return 0 ; }
static int bone_jab2_ck( PLAYER_WORK *p ){ return 0 ; }
'''

MAIN = r'''
/* a frame with these buttons held */
static void frame( Uint16 held )
{
	SW_WORK *s = &sw_work[0] ;
	s->old = s->now ; s->now = held ; s->on = ~s->old & held ;
	pl_sw_config_sub( 0 ) ;
	pl_sw_set( &pl_work[0] ) ;
}

static void clear( void ){ memset( pl_work, 0, sizeof pl_work ) ; memset( sw_work, 0, sizeof sw_work ) ; }

/* a motion move that needs two buttons, the second on the frame after the first when they differ */
static int two_button_move( Uint16 first, Uint16 both, Uint16 want )
{
	Uint16 com[8] = { 3, COM_ALL_SW, 0, 0, 0, 0, 0, 0 } ;
	COM_WORK cw = { 15, 2, 3 } ;
	int r ;
	com[7] = want ; clear() ; frame( 0 ) ; frame( first ) ; got = 0 ;
	r = com_nml_sw( &pl_work[0], com, &cw ) ;
	if( !r && first != both ){ frame( both ) ; if( cw.step == 3 ) r = com_nml_sw_all( &pl_work[0], com, &cw ) ; }
	return r && got == want ;
}

/* a motion move that needs one button: the button it takes it for */
static Uint16 one_button_move( Uint16 press, Uint16 want )
{
	Uint16 com[8] = { 3, 0, 0, 0, 0, 0, 0, 0 } ;
	COM_WORK cw = { 15, 2, 3 } ;
	com[7] = want ; clear() ; frame( 0 ) ; frame( press ) ; got = 0 ;
	com_nml_sw( &pl_work[0], com, &cw ) ;
	return got ;
}

int main( void )
{
	static const Uint16 k[6] = { KEY_LP, KEY_MP, KEY_HP, KEY_LK, KEY_MK, KEY_HK } ;
	static const char *const n[6] = { "LP", "MP", "HP", "LK", "MK", "HK" } ;
	static const Uint16 want[3] = { KEY_PUNCH, KEY_KICK, KEY_HP | KEY_LK } ;
	/* the chain tables most characters share: after LP, LP, MP, MP or MK, a heavy */
	static Sint8 t[5][4] = { { 1, 2, 0, 2 }, { 1, 2, 1, 2 }, { -1, 2, 1, 2 }, { -1, 2, -1, 2 }, { -1, -1, -1, -1 } } ;
	PLAYER_WORK *p = &pl_work[0] ;
	Uint16 sw, last = 0, last2 = 0 ;
	unsigned rnd = 1 ;
	int i, j, q, bad = 0 ;

	for( i = 0 ; i < 6 ; i ++ ) for( j = i + 1 ; j < 6 ; j ++ ){
		Uint16 w = k[i] | k[j] ;
		printf( "pair %s+%s", n[i], n[j] ) ;
		for( q = 0 ; q < 3 ; q ++ ) printf( " %d%d%d", two_button_move( w, w, want[q] ), two_button_move( k[i], w, want[q] ), two_button_move( k[j], w, want[q] ) ) ;
		clear() ; frame( 0 ) ; frame( w ) ;
		printf( " together %d%d%d tag %d\n", sw_now_ck( p, want[0], &sw, 0 ), sw_now_ck( p, want[1], &sw, 0 ), sw_now_ck( p, want[2], &sw, 0 ), tag( p ) ) ;
	}
	for( i = 0 ; i < 6 ; i ++ ) printf( "special %s %04x\n", n[i], one_button_move( k[i], i < 3 ? KEY_PUNCH : KEY_KICK ) ) ;
	clear() ;
	printf( "opener" ) ; for( i = 0 ; i < 6 ; i ++ ) printf( " %d", opener( k[i] ) ) ; printf( "\n" ) ;
	for( q = 0 ; q < 4 ; q ++ ){		/* LIGHT, LIGHT as mediums, off, rapid fire, rapid fire for anyone else */
		p->pad_sw.now = q ? KEY_NO_LL : 0 ;
		switches = q >= 2 ? 1 << MOD_SW_RAPID : 0 ; rapid_who = q == 2 ;
		for( j = 0 ; j < 5 ; j ++ ){
			p->nml_no = j < 2 ? 0 : 1 ; p->atck_pk = j == 1 ;	/* 1: after an LK */
			printf( "chain %d %d", q, j ) ;
			for( i = 0 ; i < 6 ; i ++ ) printf( " %d", chain( p, t[j], k[i] ) ) ;
			printf( "\n" ) ;
		}
	}
	p->pad_sw.now = KEY_NO_LL ; rapid_who = 1 ; p->nml_no = 0 ; 
	for( j = 0 ; j < 2 ; j ++ ){
		printf( "after two %s", j ? "LK" : "LP" ) ; p->atck_pk = j ;
		for( i = 0 ; i < 6 ; i ++ ) printf( " %d", chain( p, rapid_tbl[j], k[i] ) ) ; printf( "\n" ) ;
	}
	/* 2 KICKS JUMP on, off, and for the computer */
	for( q = 0 ; q < 3 ; q ++ ){
		printf( "kicks %d", q ) ;
		for( i = 0 ; i < 6 ; i ++ ) for( j = i ; j < 6 ; j ++ ){
			clear() ; switches = q == 1 ? 0 : 1 << MOD_SW_KK_JUMP ; frame( 0 ) ; frame( k[i] | k[j] ) ;
			p->cpu_flag = q == 2 ;
			if( pl_kk_jump_ck( p ) ) printf( " %s+%s", n[i], n[j] ) ;
		}
		printf( "\n" ) ;
	}
	/* random presses of the original six buttons have to come out as the original game's own sums give them */
	clear() ;
	for( i = 0 ; i < 300000 ; i ++ ){
		Uint16 w ;
		rnd = rnd * 1103515245 + 12345 ;
		w = ( rnd >> 12 ) & ( KEY_BUTTON | KEY_LEVER ) ;
		frame( w ) ;
		if( ( p->pl_new_lvbt & 0xfff0 ) != w || ( p->pl_now_lvbt & 0xfff0 ) != ( Uint16 )( w & ~last ) ) bad ++ ;
		for( q = 0 ; q < 3 ; q ++ ){
			if( sw_now_ck( p, want[q], &sw, 0 ) != ( ( w & ~last & want[q] ) == want[q] ) ) bad ++ ;
			if( i > 3 && sw_on_ck( p, want[q], &sw ) != ( ( ( ( last2 ^ last ) | ( w ^ last ) ) & want[q] ) == want[q] ) ) bad ++ ;
		}
		last2 = last ; last = w ;
	}
	printf( "original buttons wrong %d\n", bad ) ;
	/* the computer's words may hold stray bits where the mod's are */
	clear() ; p->cpu_flag = 1 ; p->pad_sw.now = 0x000f ; pl_sw_set( p ) ;
	printf( "computer %04x\n", p->pl_new_lvbt ) ;
	return 0 ;
}
'''


def expected():
    """What the mod promises, as the program prints it."""
    buttons = ["LP", "MP", "HP", "LK", "MK", "HK"]
    moves = [                                       # the pairs for: two punches, two kicks, an HP+LK move
        {"LP+MP", "LP+HP", "MP+HP"},
        {"LK+MK", "LK+HK", "MK+HK"},
        {"MP+LK", "HP+LK", "HP+MK"},
    ]
    tags = {"LP+LK": 1, "MP+MK": 2, "HP+HK": 2}     # the partner each pair brings in
    lines = []
    for i, a in enumerate(buttons):
        for b in buttons[i + 1:]:
            pair = a + "+" + b
            hit = [str(int(pair in m)) for m in moves]
            lines.append("pair %s %s together %s tag %d" % (pair, " ".join(h * 3 for h in hit), "".join(hit), tags.get(pair, 0)))
    for name, word in zip(buttons, ["0200", "0200", "0100", "0040", "0040", "0020"]):   # a medium is its light
        lines.append("special %s %s" % (name, word))
    lines.append("opener 0 1 2 0 1 2")              # 0 light, 1 medium, 2 heavy
    chains = ["1 1 2 0 1 2", "1 1 2 1 1 2", "-1 -1 2 1 1 2", "-1 -1 2 -1 -1 2", "-1 -1 -1 -1 -1 -1"]
    no_ll = ["-1 1 2 0 1 2", "-1 1 2 -1 1 2", "-1 -1 2 -1 1 2", "-1 -1 2 -1 -1 2", "-1 -1 -1 -1 -1 -1"]
    rapid = ["0 1 2 0 1 2", "-1 1 2 0 1 2"] + no_ll[2:]     # LP to LP or LK, LK to LK alone; a medium never to a light
    for q, rows in enumerate([chains, no_ll, rapid, no_ll]):   # LIGHT, LIGHT as mediums, off, rapid fire, and for anyone else
        lines += ["chain %d %d %s" % (q, j, row) for j, row in enumerate(rows)]
    lines += ["after two LP -1 1 2 0 1 2", "after two LK -1 1 2 -1 1 2"]
    lines += ["kicks 0 LK+MK LK+HK MK+HK", "kicks 1", "kicks 2"]
    return lines + ["original buttons wrong 0", "computer 0000"]


def main():
    tag = between(COM, "\t\t\tif( MOD_SW_LPLK_ON", "\t\t}\n\t}\n\tif( !sp_ok_ck")
    chain = between(ACT, "\t\tif( sw & KEY_LP ){ no = tbl[0]", "\t\t/* mediums mod: a normal's own button and the stick")
    opener = between(ACT, "\t\tif( sw & KEY_LP ){ no = 0 ;", "\t}\n\tif( !jump_atck_ck")
    args = "( PLAYER_WORK *pl_w, Uint16 *com, COM_WORK *cw )"
    program = "".join([
        HEAD, table(DC, "key_bit_tbl"), table(DC, "key_func_tbl"),
        routine(DC, "void pl_sw_config_sub( int side )"),
        routine(SUB, "void pl_sw_set( PLAYER_WORK *pl_w )"),
        routine(COM, "static int med_pair_ck( Uint16 word, Uint16 sw )"),
        routine(COM, "Uint8 sw_on_ck( PLAYER_WORK *pl_w, Uint16 sw, Uint16 *now )"),
        routine(COM, "Uint8 sw_now_ck( PLAYER_WORK *pl_w, Uint16 sw, Uint16 *now, Uint8 no )"),
        routine(COM, "int pl_kk_jump_ck( PLAYER_WORK *pl_w )"),
        routine(COM, "static Uint8 com_nml_sw" + args), routine(COM, "static Uint8 com_nml_sw_all" + args),
        "static int tag( PLAYER_WORK *pl_w ){ Uint16 sw ; int no = 1 ;\n", tag, "return no ; }\n",
        "static int chain( PLAYER_WORK *pl_w, Sint8 *tbl, Uint16 sw ){ Sint8 no = -1 ; Uint16 bit = 0 ; int second = 0, half = 0 ;\n", chain, "return no ; }\n",
        "static int opener( Uint16 sw ){ Sint8 no = -1 ; Uint16 bit = 0 ;\n", opener, "return no ; }\n", MAIN])
    with tempfile.TemporaryDirectory() as folder:
        source, out = os.path.join(folder, "test.c"), os.path.join(folder, "test")
        with open(source, "w", encoding="latin-1") as f:
            f.write(program)
        with open(os.path.join(folder, "bits.h"), "w") as f:     # only the buttons' names, wherever else the headers move
            f.write("".join(re.findall(r"#define (?:KEY|MOD_SW)_.*\n", read("include/key.h"))))
            f.write("".join(re.findall(r"#define PDD_DGT_(?:MP|MK|NO_LL).*\n", read("include/shinobi.h"))))
        built = subprocess.run(["gcc", "-w", "-std=gnu89", "-fsigned-char", "-o", out, source], capture_output=True, text=True)
        if built.returncode != 0:
            print("The input routines have changed too much to test:\n" + "\n".join(built.stderr.splitlines()[:12]))
            sys.exit(1)
        got = subprocess.run([out], capture_output=True, text=True, check=True).stdout.splitlines()
    want = expected()
    wrong = ["  want: %s\n  got:  %s" % (w, g) for w, g in zip(want, got) if w != g]
    if wrong or len(want) != len(got):
        print("The mod's buttons don't do what they should:\n" + "\n".join(wrong))
        sys.exit(1)
    print("All %d button checks passed" % len(want))


main()
