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
# The updater looks at the original's page, and an update from there would replace the mod
printf '\r\n# Mediums Mod: the updater is off, as an update from the original project would replace the mod\r\nupdate_check = off\r\nupdate_remind = off\r\n' >> "$dir/mvc2.cfg"
