#!/bin/sh
# Plays Galaxy Fighters on this computer (not the board): an autopilot
# through every screen, saving a frame of each to scripts/host_test/shots/*.ppm
# (and .png, 2x, if python3 has Pillow). It reads sdcard/GALAXY.DAT as the card
# (scripts/make_data.py, which scripts/build.sh runs, makes it).
#
#     sh scripts/host_test/run.sh [frames]        (from anywhere)
#
# inc/ and host.cpp stand in for CHGame, CHGfx and CHSd, enough to see the layout.
set -e
cd "$(dirname "$0")"
L=${CHGAME_PKG:-$HOME/Library/Arduino15/packages/CHGame}/hardware/ch32v/0.4.1/libraries
sed -n '/^enum : char { FONT35_FIRST/,/^};/p' "$L/CHGame/src/chgame/Draw.cpp" > inc/font35.inc
rm -rf shots; mkdir -p shots
clang++ -std=c++17 -O1 -g -fsanitize=undefined -fno-sanitize-recover=undefined -Wno-everything -DHOST_TEST \
    -Iinc -I../.. main.cpp host.cpp $(find ../../src -name '*.cpp') -o galaxy_host
./galaxy_host "${1:-40000}"
python3 -c "
import glob
from PIL import Image
for p in glob.glob('shots/*.ppm'): Image.open(p).resize((256, 256), Image.NEAREST).save(p[:-4] + '.png')
" 2>/dev/null || true
