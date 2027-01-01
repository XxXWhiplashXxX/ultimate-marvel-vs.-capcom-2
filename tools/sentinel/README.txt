Sentinel's X-Men: Children of the Atom tables

gen_sen.py writes the two generated files the game builds with:
  src/mod_sen_data.h        his animations, frames, boxes and timing
  ports/port/nl/cota_sen.h  the COTA drawings' list and sizes
Both are already in the repository, so you don't need to run it to build the game.

It needs inputs that are not included because they come from the game ROMs:
dump.json, match.pkl, sprites.pkl and anim_map.json, made from your own
xmcota.zip and the MvC2 data, plus cota_lib.py and dump.py (here). Its paths
are the ones it was run with (/workspace/sentinel); change them to run it
elsewhere.

At run time the game reads Sentinel's drawings and sounds from xmcota.zip in the
roms folder (MAME's main set, Europe 950331).
