#!/usr/bin/env python3
"""Makes the first art/*.png from the Pokitto originals (original/src/images/).

    python3 scripts/convert_pokitto_art.py            (from anywhere)
    python3 scripts/convert_pokitto_art.py --force    (redo every PNG)
    python3 scripts/convert_pokitto_art.py Bee_00 Tonbo_03 (redo just these)

This is a one-off: it is the starting point for hand editing. A PNG already
in art/ is left alone unless it is named or --force is given, so edits are
never lost by running it again. scripts/make_art.py turns art/ into the
game's sprites.

The Pokitto's play area is 200 x 176 (its HUD took the last 20 of its 220
columns); CHGame has 128 x 128. The game keeps its Pokitto coordinates and
draws them through one scale, 164/256 (about 0.64, so the play area's 200
columns fill the 128), the same across and down, so nothing is squashed
(src/platform/CHGamePlatform.h). Every picture is scaled by that here: each
new pixel takes the colour that covers most of it, the black outline counting
for less so a small sprite keeps its colours, and clear if half or more of it
is clear.

The Pokitto drew its words, numbers, points and health bar as pictures (the
Char_*, Number_*, Transform_* and Health_* images). At this scale they would
not survive, so the game writes them in CHGame's 3 x 5 font and draws the
health bar, and they are not converted.

The PNGs are indexed in CHGame's palette (make_art.py's PAL), index 15 clear.
"""

import argparse
import re
import sys
from pathlib import Path

from PIL import Image

ROOT = Path(__file__).resolve().parent.parent
SRC = ROOT / "original" / "src" / "images"
ART = ROOT / "art"

SCALE = 164 / 256           # Pokitto pixels to CHGame pixels (Display::S in the game)

# The Pokitto's palettePico (PICO-8's colours). Galaxy Fighters drew with 4,
# brown, as its clear colour; CHGame's span sprites keep 15 for that, so the
# two change places on the way out (and 15, the Pokitto's peach, is 4).
POKITTO_CLEAR = 4
PICO = [(0, 0, 0), (29, 43, 83), (126, 37, 83), (0, 135, 81), (171, 82, 54), (95, 87, 79), (194, 195, 199),
        (255, 241, 232), (255, 0, 77), (255, 163, 0), (255, 236, 39), (0, 228, 54), (41, 173, 255),
        (131, 118, 156), (255, 119, 168), (255, 204, 170)]
CLEAR = 15


def to_ch(c):
    return 15 if c == 4 else (4 if c == 15 else c)


CH_PAL = [PICO[to_ch(i)] for i in range(16)]
CH_PAL[CLEAR] = (255, 0, 255)  # clear: shown as magenta, and marked transparent in the PNG


def frames(name, n):
    return [f"{name}_{i:02d}" for i in range(n)]


ROTATING_WITH_ALT = ["Bee", "Butterfly", "Butterfly_Boss", "Purple_Boss", "Cyan_Boss"]
ROTATING = ["Scorpion", "Midori", "Galaxian", "Tonbo", "Enterprise"]

SCALED = []
for e in ROTATING_WITH_ALT:
    SCALED += frames(e, 13) + [f"{e}_00_Alt", f"{e}_06_Alt", f"{e}_12_Alt"]
for e in ROTATING:
    SCALED += frames(e, 13)
SCALED += frames("Momiji", 7)
SCALED += frames("Player", 13) + ["Player_00_Alt", "Player_Red"] + frames("Player_Captured", 13)
SCALED += frames("EnemyExplosion", 5) + frames("PlayerExplosion", 4)
SCALED += ["Poof_00", "Poof_01", "Poof_02", "Poof_03", "Poof_05", "Poof_06"]
SCALED += frames("Tractor", 5) + [f"Tractor_{i:02d}_F2" for i in range(5)]
SCALED += ["Bullet", "EnemyBullet_00", "EnemyBullet_01", "EnemyBullet_02"]
SCALED += frames("Asteroids", 5)
SCALED += ["Title_Full", "HighScore", "GameOver", "PlayerScore"]

# Small pieces whose outline would swallow them at this scale: there the
# outline counts for nothing at all.
NO_OUTLINE = {"Bullet", "EnemyBullet_00", "EnemyBullet_01", "EnemyBullet_02", "PlayerScore"} | \
             {f"Tractor_{i:02d}" for i in range(5)} | {f"Tractor_{i:02d}_F2" for i in range(5)}

# The game's names for some of the Pokitto's arrays.
RENAME = {"PlayerScore": "Life"}


# --- the Pokitto images ------------------------------------------------------

def load_all():
    """name -> rows of CHGame colour indices, from every header in original/src/images."""
    images = {}
    for f in sorted(SRC.rglob("*.h")):
        if "copy" in f.name or f.name == "Images.h":
            continue
        m = re.search(r"uint8_t\s+(\w+)\[\]\s*=\s*\{(.*?)\}", f.read_text(errors="ignore"), re.S)
        if not m:
            continue
        n = [int(x, 0) for x in re.findall(r"0x[0-9a-fA-F]+|\d+", m.group(2))]
        w, h, d = n[0], n[1], n[2:]
        bpr = (w + 1) // 2
        if len(d) != bpr * h:
            continue
        images[m.group(1)] = [[to_ch((d[y * bpr + x // 2] >> 4) if x % 2 == 0 else (d[y * bpr + x // 2] & 15))
                               for x in range(w)] for y in range(h)]
    return images


# --- scaling -------------------------------------------------------------------

def scale(px, outline_weight=0.55):
    """Each new pixel takes the colour covering most of its area (clear if half or more is clear);
    black (the outline) counts for outline_weight of its area against the colours."""
    h, w = len(px), len(px[0])
    tw, th = max(1, round(w * SCALE)), max(1, round(h * SCALE))
    out = []
    for ty in range(th):
        y0, y1 = ty * h / th, (ty + 1) * h / th
        row = []
        for tx in range(tw):
            x0, x1 = tx * w / tw, (tx + 1) * w / tw
            area = {}
            for sy in range(int(y0), min(h, int(y1 + 0.999))):
                oy = min(y1, sy + 1) - max(y0, sy)
                if oy <= 0:
                    continue
                for sx in range(int(x0), min(w, int(x1 + 0.999))):
                    ox = min(x1, sx + 1) - max(x0, sx)
                    if ox > 0:
                        c = px[sy][sx]
                        area[c] = area.get(c, 0) + ox * oy
            total = sum(area.values())
            if area.get(CLEAR, 0) >= total / 2:
                row.append(CLEAR)
                continue
            area.pop(CLEAR, None)
            row.append(max(area, key=lambda c: area[c] * (outline_weight if c == 0 else 1)))
        out.append(row)
    return out


# --- out -----------------------------------------------------------------------

def save(name, px):
    im = Image.new("P", (len(px[0]), len(px)))
    flat = []
    for c in CH_PAL:
        flat += c
    im.putpalette(flat + [0] * (768 - len(flat)))
    im.putdata([c for row in px for c in row])
    im.info["transparency"] = CLEAR
    im.save(ART / f"{name}.png", transparency=CLEAR)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("names", nargs="*", help="only these (default: those not yet in art/)")
    ap.add_argument("--force", action="store_true", help="redo every PNG, even ones already in art/")
    a = ap.parse_args()

    images = load_all()
    ART.mkdir(exist_ok=True)
    wanted = set(a.names)
    made = 0
    for src in SCALED:
        name = RENAME.get(src, src)
        if wanted and name not in wanted and src not in wanted:
            continue
        if not wanted and not a.force and (ART / f"{name}.png").exists():
            continue
        if src not in images:
            sys.exit(f"{src} is not in {SRC.relative_to(ROOT)}")
        save(name, scale(images[src], 0 if src in NO_OUTLINE else 0.55))
        made += 1
    print(f"{made} PNGs written to {ART.relative_to(ROOT)}/")


if __name__ == "__main__":
    main()
