# Galaxy Fighters for CHGame

A fixed shooter. The enemy forms up across the sky, then peels off in swooping dives. Shoot them down, win back a fighter the bosses carry off in their tractor beams to fly two at once, and score what you can in the challenge stages.

This is Press Play On Tape's Pokitto game, ported to CHGame. The Pokitto project is kept in [original/](original/). It is under the BSD 3-clause licence ([LICENSE](LICENSE)).

- Code: Filmote
- Graphics: Vampirics
- Splash screen: Press Play On Tape's, from Regicide for CHGame
- The tunes and effects on CHGame's buzzer are new for this port (see [Sound](#sound))

## The SD card

The levels, the enemy formations and the three big pictures (the title, GAME OVER and the high scores banner) don't fit in CHGame's 50 KB of flash, so they are in one file on the SD card:

**Copy [sdcard/GALAXY.DAT](sdcard/) to the top level (root) of the card.** The game also finds it in a folder called `SDCARD` at the top level, in case the whole folder was copied.

- The card must be FAT16 or FAT32, which is how cards up to 32 GB come. A 64 GB or larger card is exFAT and must be reformatted as FAT32.
- The file goes with the build it was made with. After changing the levels, formations or those three pictures and rebuilding, copy the new file to the card too: a file from another build is refused. `scripts/build.sh` prints a notice when the file has changed, and the game says GALAXY.DAT IS FROM ANOTHER BUILD (SD CARD PROBLEM 3 2).

If something is wrong, the game shows **SD CARD PROBLEM** and two numbers, and tries again every second:

| First number | Meaning | Second number (from the SD library, without its minus sign) |
|---|---|---|
| 1 | No card the game can read | 1: the card didn't answer. 10: not FAT16 / FAT32. 11: exFAT, so reformat as FAT32 |
| 2 | The file isn't there | 12: no `GALAXY.DAT` at the top level or in `SDCARD/`. 13: the file is in more than 4 pieces, so copy it to a freshly formatted card |
| 3 | The file doesn't match the program | 2: it's from another build, so copy the `GALAXY.DAT` made with this build. 1: it isn't this game's file at all |
| 4 | The card stopped answering while reading | |

The `.chgame` cart carries only the program, so players need the file from this folder as well.

## Controls

| Button | Title | Playing | High scores |
|---|---|---|---|
| LEFT / RIGHT | | Move | Move between the three letters |
| UP / DOWN | | | Change the letter |
| A | Put a credit in (again: start at once) | Fire | Save your initials; then back to the title |
| B | The high score table | | Back to the title |
| START or SELECT | Same as A. Hold START for 3 s to go back to the CHGame menu | Pause and carry on | Back to the title |

The Pokitto's C button is START or SELECT here. After a challenge stage, A or B moves on to the next stage once the bonus has been counted (or at once, adding the rest of the bonus).

## Screen layout

The Pokitto's play area was 200 × 176 pixels, with the score, spare ships and health stood up in a column down the right of its 220 × 176 screen.

- **In play**, the whole play area is drawn at 164/256 (about 0.64) the same across and down, so nothing is squashed: it fills CHGame's 128 columns and the top 113 rows. The HUD runs across the bottom 15 rows: the score, the spare ships and the ten health bars (red, yellow, then green). The HUD is drawn only when something on it changes. On other frames only the play area's 113 rows are cleared and sent to the screen, which saves about an eighth of each frame's transfer. The star field leaves out every third column in play, so the smaller screen isn't crowded; the title and high-score screens keep all 32 columns.
- **The title and the high scores** are laid out again for 128 × 128.

The game still works in the Pokitto's coordinates, so it plays the same; only the drawing is scaled. The scale is in [src/platform/CHGamePlatform.h](src/platform/CHGamePlatform.h) and the layout in [src/utils/Layout.h](src/utils/Layout.h).

## Art

Every picture is a PNG in [art/](art/), at the size it is drawn on CHGame's screen. After editing them, rebuild:

```
python3 scripts/make_art.py      # the sprites in flash: src/images/Sprites.*, and art/sheet.png
sh scripts/build.sh              # also remakes sdcard/GALAXY.DAT
```

- **Transparency:** magenta (#FF00FF) is see-through. Fully transparent pixels work too.
- **Colours:** the game uses the Pokitto's palette (PICO-8's colours), with the Pokitto's see-through brown (4) and peach (15) swapped, so 15 is see-through here (`PAL` in `scripts/make_art.py`). Any other colour becomes the nearest of those. To pick colours in an editor, use [art/palette/GalaxyFighter.clr](art/palette/) (the Mac colour picker: Colour Palettes tab, menu > Open..., or copy it to `~/Library/Colors`) or `GalaxyFighter.ase` (Photoshop, Aseprite, Affinity, Pixelmator). `GalaxyFighter_Splash.*` hold the splash's colours. If you change `PAL`, run `python3 scripts/make_swatches.py` to remake them.
- **The big pictures:** `Title_Full.png`, `GameOver.png` and `HighScore.png` go on the SD card, not in flash (`SD_PICTURES` in `scripts/make_art.py`). `scripts/make_data.py` packs them, with the levels and formations.
- **Splash screen:** the `Splash_*` images come from Regicide for CHGame and use their own palette, `SPLASH_PAL`.

`scripts/convert_pokitto_art.py` made the first PNGs from the Pokitto's image headers, scaled to 164/256. It never overwrites a PNG already in art/ unless you name it or pass `--force`, so your edits are safe.

The levels, formations and attack sequences are the original's tables, unchanged, in [src/data/](src/data/). The sequences are compiled in; `scripts/make_data.py` builds the levels and formations on the computer and writes their bytes into `GALAXY.DAT`, with [src/data/DataIndex.h](src/data/DataIndex.h) saying where each is.

## Sound

CHGame has one buzzer and plays one note at a time. The Pokitto played five sampled effects and streamed ten recorded jingles from its SD card. Here:

- each effect (the credit, a shot, an enemy peeling off, the next ship, an extra ship) is a short sweep of notes shaped like the sample it replaces, with the original's priorities;
- the jingles (the stage start, a challenge stage's start and end, a capture, the high scores) are short melodies written for this port, played once;
- the fighter's explosion, a jingle on the Pokitto, is an effect.

They are in [src/sounds/Sounds.h](src/sounds/Sounds.h).

## Changes from the Pokitto version

- **The data on the SD card.** A level is read into RAM when it starts and a formation when the level sets it. The big pictures are read a strip at a time as they are drawn, up to 5 blocks in a frame on the title (each block takes about 1 to 1.5 ms).
- **Words in CHGame's 3 × 5 font.** The Pokitto drew each letter and number as a picture. Here the messages (STAGE, READY, FIGHTER CAPTURED, PAUSED, LIVES LEFT, the challenge results), the score, the high score table and the points for a transformed trio or a whole challenge wave are text. The title's shine is drawn by recolouring the lettering's orange edge rather than with five extra pictures.
- **80 frames a second**, above the original project's 60 (PROJ_FPS), which felt slow on CHGame (70 was still a little slow; 88 too fast). The Pokitto code asked for 200 (as fast as it could draw); the game counts frames, so it needs a steady rate.
- **Fixed-point maths** instead of floats: the CH32X035 has no floating-point unit and the float library would not fit. The positions and moves are in 1/256ths of a pixel, so the enemies fly the same paths.
- **A START PLAY / B SCORES hint** on the title, as the Pokitto's buttons were different.
- **The high score entry:** UP and DOWN step through all 39 symbols both ways. The original's DOWN, going round from `_`, skipped the space.
- **Fixes:**
  - Saving a high score shifted the table down with a loop that counted below zero, writing outside it. It now stops at the new score's place.
  - The enemies' points table had seven entries for twelve types, so from the Bee on each type got the next type's points, and the newer types read past its end. It also gave divers the lower points. Each type now has its own, as the table's comment named them, and divers score more.
  - The challenge stages' placeholder enemy took its health from past the end of the health table. It now has 1.
  - After a captured fighter was won back, its turn was reset with `==` instead of `=`, so the turn stuck. It now resets.
  - Before the first capture the capture code read through a null pointer. It now checks.
  - A new game started with the last game's stage type and the formation already pulsing, so a game started after one that ended in a challenge stage began as a challenge. Both are reset.
  - The transform bonus now counts toward an extra ship, as the other points do.
  - When the game over screen timed out rather than being skipped, any place in the high score table played the top score's tune, and a score that missed the table played the other one. Now it goes as when the screen is skipped: first place plays the top score's tune, the other places the other, and a miss neither.

## Building

Open `GalaxyFighter_CH.ino` in the Arduino IDE with the CHGame board package, then choose board Rev0 or Rev1. The IDE doesn't run `make_data.py`, so run `sh scripts/build.sh` (or `python3 scripts/make_data.py`) after changing the levels, formations or big pictures. Without the IDE:

```
sh scripts/build.sh            # both boards; or rev0 / rev1
```

This uses the board package's own compiler and settings, and needs `clang++` (or `c++`) on the computer for `make_data.py`. It writes `sdcard/GALAXY.DAT`, `build/rev0/GalaxyFighter_CH.bin` and `build/rev1/GalaxyFighter_CH.bin`. The game takes about 49.3 KB of the 50.9 KB of flash and 16.5 KB of the 18.4 KB of RAM. The build warns if an image passes 50,432 B. Past that, CHGame keeps saves in one flash page instead of two, so a power cut while saving could lose the high scores.

To pack both into `build/GalaxyFighter_CH.chgame` for the SD card menu:

```
python3 scripts/make_chgame.py
```

The menu picture is [docs/cart.png](docs/cart.png), made from the title screen by `python3 scripts/make_cart.py` after a host test run.

## Testing on a computer

```
sh scripts/host_test/run.sh [frames]
```

This plays the game on a Mac with stand-ins for the CHGame libraries, reading `sdcard/GALAXY.DAT` as the card. It stops on any undefined behaviour, a sprite drawn out of place, the see-through colour drawn, or a character the font lacks. An autopilot goes through the splash, the title (its shine and high score marquee), a game (shooting the nearest enemy, through the stages, the challenge stages and a capture, until its ships run out), the high score entry and the high score table. For the first part of the run the harness mends the ship each frame, so that it reaches the later stages. It saves a frame of each screen and event to `scripts/host_test/shots/`, and reports the most card reads in a frame.
