#!/usr/bin/env python3
"""Builds sdcard/GALAXY.DAT and src/data/DataIndex.h: what does not fit in CHGame's flash.

    python3 scripts/make_data.py           (from anywhere; scripts/build.sh runs it)

Galaxy Fighters on CHGame is a little too big for the 50 KB of flash a game
has, so these go on the SD card, in one file of 512-byte blocks:

- the levels' scripts and the formations (src/data/LevelsData.h and
  FormationsData.h, as the game compiles them: a host build of those headers
  writes their bytes out, so the file always matches the source). The game
  reads a level when it starts, and a formation when the level sets it, into
  RAM (src/data/Data.cpp);
- the three big pictures, art/Title_Full.png, GameOver.png and HighScore.png
  (make_art.py's SD_PICTURES), in span4 strips of at most a block each, which
  the game reads as it draws them.

Nothing crosses a block boundary, so each read is one block. Block 0 is
"GLXF", a signature of the rest (a CRC), and the number of blocks: the game
checks the signature against DataIndex.h, so a GALAXY.DAT from another build
is caught.

Needs clang++ (or c++) on the host.
"""

import re
import struct
import subprocess
import sys
import tempfile
import zlib
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from make_art import ART, SD_PICTURES, load_png, palette_of, span4  # noqa: E402

ROOT = Path(__file__).resolve().parent.parent
DATA = ROOT / "src" / "data"
DAT = ROOT / "sdcard" / "GALAXY.DAT"
INDEX = DATA / "DataIndex.h"
BLOCK = 512


def table_names(header, table):
    """The array names in a table's initialiser (levels[], formations[])."""
    text = (DATA / header).read_text()
    m = re.search(table + r"\[\]\s*=\s*\{(.*?)\};", text, re.S)
    if not m:
        sys.exit(f"no {table}[] in {header}")
    body = re.sub(r"//[^\n]*", "", m.group(1))
    return [n for n in re.findall(r"[A-Za-z_]\w*", body)]


def dump_tables(levels, formations):
    """Each array's bytes, from a host build of the data headers."""
    src = ['#define FORMATIONS_DATA', '#define DATA_DUMP', '#include <cstdio>',
           '#include "Formations.h"', '#include "SequencesData.h"', '#include "FormationsData.h"',
           '#include "LevelsData.h"', 'using namespace Formations;',
           'static void dump(const void *p, unsigned n) {',
           '    const unsigned char *b = (const unsigned char *)p;',
           '    for (unsigned i = 0; i < n; i++) printf("%02x", b[i]);',
           '    printf("\\n");', '}',
           'int main() {']
    for n in levels + formations:
        src.append(f'    dump({n}, sizeof({n}));')
    src += ['    return 0;', '}']
    with tempfile.TemporaryDirectory() as tmp:
        cpp = Path(tmp) / "dump.cpp"
        exe = Path(tmp) / "dump"
        cpp.write_text("\n".join(src) + "\n")
        for cc in ("clang++", "c++", "g++"):
            try:
                r = subprocess.run([cc, "-std=c++14", "-w", f"-I{DATA}", f"-I{ROOT / 'src' / 'utils'}",
                                    "-o", str(exe), str(cpp)], capture_output=True, text=True)
            except FileNotFoundError:
                continue
            if r.returncode != 0:
                sys.exit(r.stderr)
            break
        else:
            sys.exit("no host C++ compiler (clang++, c++ or g++)")
        out = subprocess.run([str(exe)], capture_output=True, text=True, check=True).stdout.split()
    return [bytes.fromhex(h) for h in out]


def strips(px):
    """A picture cut into bands of rows, each a span4 sprite of at most a block."""
    out = []
    y = 0
    while y < len(px):
        n = 1
        while y + n < len(px) and len(span4(px[y:y + n + 1])) <= BLOCK:
            n += 1
        data = bytes(span4(px[y:y + n]))
        if len(data) > BLOCK:
            sys.exit("a picture's row does not fit in a block")
        out.append((y, data))
        y += n
    return out


class Packer:
    """Blocks of the file; nothing placed across a block's end."""

    def __init__(self):
        self.blocks = [bytearray()]             # block 0: the header, filled in last

    def place(self, data, own_block=False):
        if len(data) > BLOCK:
            sys.exit(f"{len(data)} bytes do not fit in a block")
        if own_block or len(self.blocks[-1]) + len(data) > BLOCK or len(self.blocks) == 1:
            self.blocks.append(bytearray())
        at = (len(self.blocks) - 1, len(self.blocks[-1]))
        self.blocks[-1] += data
        return at

    def body(self):
        return b"".join(bytes(b).ljust(BLOCK, b"\0") for b in self.blocks[1:])


def main():
    levels = table_names("LevelsData.h", "levels")
    formations = table_names("FormationsData.h", "formations")
    tables = dump_tables(levels, formations)
    level_bytes, formation_bytes = tables[:len(levels)], tables[len(levels):]

    pk = Packer()
    level_at = [pk.place(b) + (len(b),) for b in level_bytes]
    formation_at = [pk.place(b) + (len(b),) for b in formation_bytes]

    pictures = []                               # (name, w, h, first strip, strips)
    strip_at = []                               # (block, y)
    for name in SD_PICTURES:
        px = load_png(ART / f"{name}.png", palette_of(name))
        first = len(strip_at)
        for y, data in strips(px):
            blk, _ = pk.place(data, own_block=True)
            strip_at.append((blk, y))
        pictures.append((name, len(px[0]), len(px), first, len(strip_at) - first))

    body = pk.body()
    sig = zlib.crc32(body) & 0xFFFFFFFF
    nblocks = 1 + len(body) // BLOCK
    head = (b"GLXF" + struct.pack("<IH", sig, nblocks)).ljust(BLOCK, b"\0")
    DAT.parent.mkdir(parents=True, exist_ok=True)
    DAT.write_bytes(head + body)

    level_max = max(len(b) for b in level_bytes)
    formation_max = max(len(b) for b in formation_bytes)

    def at_rows(rows):
        return ",\n".join(f"        {{ {b:3d}, {o:3d}, {n:3d} }}" for b, o, n in rows)

    h = ["// Generated by scripts/make_data.py: do not edit. Where things are in the",
         "// SD card's GALAXY.DAT (src/data/Data.h).", "",
         "#pragma once", "", "#include <stdint.h>", "", "namespace DataIndex {", "",
         f"    constexpr uint32_t Signature = 0x{sig:08X};",
         f"    constexpr uint16_t Blocks = {nblocks};", "",
         "    struct At { uint16_t block, offset, length; };          // length in bytes",
         "    struct Strip { uint16_t block; uint8_t y; };            // a band of a picture's rows, from y",
         "    struct Picture { uint8_t width, height, first, count; };   // its strips", "",
         f"    constexpr uint16_t LevelBytes = {level_max};               // the longest level",
         f"    constexpr uint16_t FormationBytes = {formation_max};           // the longest formation", "",
         f"    // The levels, in the order of the original's levels[] ({', '.join(levels)}).",
         f"    static const At levels[{len(levels)}] = {{", at_rows(level_at), "    };", "",
         f"    // The formations, as its formations[].",
         f"    static const At formations[{len(formations)}] = {{", at_rows(formation_at), "    };", "",
         "    // The pictures (Data::Picture), and their strips.",
         f"    static const Picture pictures[{len(pictures)}] = {{",
         ",\n".join(f"        {{ {w}, {hh}, {f}, {c} }}   /* {n} */" for n, w, hh, f, c in pictures), "    };", "",
         f"    static const Strip strips[{len(strip_at)}] = {{",
         ",\n".join(f"        {{ {b}, {y} }}" for b, y in strip_at), "    };", "",
         "}", ""]
    INDEX.write_text("\n".join(h))

    print(f"{DAT.relative_to(ROOT)}: {nblocks} blocks ({len(levels)} levels, {len(formations)} formations, "
          f"{len(pictures)} pictures in {len(strip_at)} strips); signature {sig:08X}")


if __name__ == "__main__":
    main()
