#pragma once

// -----------------------------------------------------------------------------
//  The SD card's GALAXY.DAT: what does not fit in CHGame's flash.
//
//  The levels' scripts, the formations, and the three big pictures (the
//  title, GAME OVER and the high scores' banner), packed by
//  scripts/make_data.py into 512-byte blocks, none across a block's end:
//  src/data/DataIndex.h says where each is.
//
//  A level is read into RAM when it starts and a formation when the level
//  sets it. The pictures are read a strip (a block) at a time as they are
//  drawn, into CHGfx's flush buffer, which is free while the game draws: the
//  last two blocks read are kept there until the next frame.
//
//  The card shares the panel's SPI bus, so it can only be read between
//  gfx_wait() and the next flush: the game only updates and draws there
//  (GalaxyFighter_CH.ino).
// -----------------------------------------------------------------------------

#include <stdint.h>
#include "../utils/Structs.h"

namespace Data {

    enum class Status : uint8_t {
        OK,
        NoCard,         // no card, or not one CHSd can read (FAT16 / FAT32)
        NoFile,         // no GALAXY.DAT in its top folder or in SDCARD/ (or in too many pieces)
        WrongFile,      // a GALAXY.DAT from another build of the game
        ReadError,      // the card stopped answering
    };

    enum class Picture : uint8_t {
        Title,          // in the order of make_art.py's SD_PICTURES
        GameOver,
        HighScore,
    };

    // Finds the file and checks it is this build's. Call it after gfx_wait().
    Status begin();

    // What went wrong last (OK if nothing).
    Status status();
    int8_t detail();    // the SD library's error behind it (fat::Err in CHSd's Fat.h), for the problem screen

    // Each frame, after gfx_wait(): the flush has been using the block buffer.
    void newFrame();

    // A level's script, or a formation, read into RAM: valid until the next
    // call. If the card fails, an empty one (a level that ends at once, a
    // formation with no enemies), and status() says why.
    const LevelData *level(uint8_t index);
    const FormationData *formation(uint8_t index);

    // A picture, its top left at x, y on the screen.
    void draw(Picture picture, int16_t x, int16_t y);

}
