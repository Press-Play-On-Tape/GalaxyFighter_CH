#include <Arduino.h>
#line 1 "/Users/simonholmes/projects/GalaxyFighter_CH/GalaxyFighter_CH.ino"
// Galaxy Fighters, for CHGame.
//
// A fixed shooter: the enemy forms up across the top of the screen, then
// peels off in swooping dives. Shoot them down, rescue a fighter the bosses
// carry off in their tractor beams to fly two at once, and score what you
// can in the challenge stages. The original is Press Play On Tape's Pokitto
// game (its files are kept in original/).
//
// The play area keeps the Pokitto's coordinates and is drawn at about 0.64
// into CHGame's top 113 rows, with the HUD under it: see
// src/platform/CHGamePlatform.h and src/utils/Layout.h.
//
// The art is in art/*.png, at the size it is drawn: edit those, then run
// python3 scripts/make_art.py to rebuild src/images/Sprites.*.
//
// The levels, the formations and the three big pictures do not fit in the
// flash: they are in GALAXY.DAT, on the SD card (src/data/Data.h). Copy
// sdcard/GALAXY.DAT to the card's top folder.

// Arduino finds libraries from the sketch's own includes, so all three are named here.
#include <CHGame.h>
#include <CHGfx.h>
#include <SdSpi.h>

#include "src/Game.h"
#include "src/data/Data.h"
#include "src/sounds/Sounds.h"
#include "src/utils/GameCookie.h"
#include "src/utils/Palettes.h"

Game game;
GameCookie cookie;


// No card, no file, or the wrong one: say so, and try again every second.

static void sdProblem(Data::Status status) {

    pal::init(Palettes::Game);

    while (true) {

        const int8_t why = Data::detail();
        Text t;
        t.add("SD CARD PROBLEM ").add((uint8_t)status).add(" ").add((uint8_t)(why < 0 ? -why : why));

        gfx_wait();
        gfx_clear(0);
        text35(4, 30, t, Colour::Red);          // Data::Status: 1 no card, 2 no file, 3 wrong file, 4 read error; then why (CHSd's fat::Err, less its sign)
        if (status == Data::Status::WrongFile && why == 2) {
            text35(4, 46, "GALAXY.DAT IS FROM ANOTHER\nBUILD: COPY THE NEW ONE,\nFROM THE GAME'S SDCARD\nFOLDER, TO THE CARD.", Colour::LightGrey);
        }
        else {
            text35(4, 46, "PUT GALAXY.DAT, FROM THE\nGAME'S SDCARD FOLDER, IN\nTHE CARD'S TOP FOLDER.", Colour::LightGrey);
        }
        pal::commit();
        gfx_flushAsync();

        delay(1000);
        gfx_wait();
        Data::newFrame();

        status = Data::begin();
        if (status == Data::Status::OK) break;

    }

}

void setup() {

    chgame.boot();
    dbg::begin("GLXF 1.0");
    gfx_begin(GFX_DIV2, GFX_12BPP);
    pal::init(Palettes::Splash);        // the splash's own colours; the game's come in after it
    pal::setCycling(false);             // 14 and 15 are the game's colours, not FX_A/FX_B
    chgame.setFrameRate(80);            // above the original's 60, which felt slow here: the game counts frames
    audio::begin(Sounds::EFFECTS, (uint8_t)SoundEffect::Count);

    cookie.load();

    Data::Status status = Data::begin();
    if (status != Data::Status::OK) sdProblem(status);
    pal::init(Palettes::Splash);

    game.setup(&cookie);

}

void loop() {

    dbg::poll();
    if (!chgame.nextFrame()) return;
    chgame.pollButtons();

    pal::tick();
    audio::update();
    gfx_wait();                         // the last frame has gone: the bus and framebuffer are free
    Data::newFrame();                   // and the flush's buffer, which holds blocks read in this frame
    cookie.flush();                     // a changed save is written here, clear of the flush
    pal::commit();

    game.loop();                        // the original game updates and draws in one pass

    if (Data::status() != Data::Status::OK) {
        sdProblem(Data::status());      // the card was taken out, or failed
        game.invalidate();              // it covered the HUD
        return;
    }

    game.flush();                       // in play, only the play area when the HUD has not changed

}
