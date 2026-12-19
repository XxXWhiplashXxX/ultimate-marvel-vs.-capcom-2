#!/bin/bash
# package.sh VERSION FOLDER: what the download holds, put into FOLDER after "cmake --install" has put the game there
set -euo pipefail
version="$1" dir="$2" mod="$(dirname "$0")"
mkdir -p "$dir/disc" "$dir/roms/mvsc2" "$dir/licenses"
touch "$dir/disc/PUT YOUR USA DREAMCAST DISC FILES HERE.txt"        # no game files: players add their own
touch "$dir/roms/mvsc2/PUT mvsc2.zip HERE.txt"
cp "$mod/../LICENSE" "$dir/LICENSE.txt"
cp "$mod/../ports/NOTICE.md" "$dir/NOTICE.md"
cp "$mod"/licenses/*.txt "$dir/licenses/"
sed "s/@VERSION@/v$version/; s/\$/\r/" "$mod/READ ME FIRST.txt" > "$dir/READ ME FIRST.txt"     # \r: Windows line ends
sed 's/$/\r/' "$mod/CHANGES.txt" > "$dir/CHANGES.txt"
# Everything is unlocked from the start, so the line that does it loses its #
sed -i 's/^# unlock = all/unlock = all/' "$dir/mvc2.cfg"
grep -q '^unlock = all' "$dir/mvc2.cfg"             # stops here if the original ever changes that line
printf '\r\n# Ultimate Marvel vs. Capcom 2: the two update settings above are named mod_update_check and mod_update_remind here\r\n# mod_update_check = on\r\n# mod_update_remind = on\r\n' >> "$dir/mvc2.cfg"
