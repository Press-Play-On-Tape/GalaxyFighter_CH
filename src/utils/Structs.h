#pragma once

#include <stdint.h>
#include "Enums.h"

// -----------------------------------------------------------------------------
//  Positions that move by fractions of a pixel are kept in fixed point, Q8:
//  256 is one pixel (CHGame has no floating-point hardware, and soft float
//  costs kilobytes of flash). The Pokitto kept them as floats.
// -----------------------------------------------------------------------------

typedef int32_t q8_t;

constexpr q8_t Q8(int32_t pixels)                       { return pixels * 256; }
constexpr int16_t Pixels(q8_t v)                        { return (int16_t)(v >> 8); }


// -----------------------------------------------------------------------------
//  The level, formation and sequence tables (src/data/) are written as the
//  original wrote them, and packed at compile time by these constructors: they
//  are constexpr, so the numbers (floats included) are worked out by the
//  compiler and only the packed bytes reach the flash. A number that does not
//  fit is a compile error (outOfRange() is not constexpr).
// -----------------------------------------------------------------------------

namespace Pack {

    int outOfRange();                                   // never defined: a value that does not fit stops the build

    constexpr int check(int v, int lo, int hi)          { return (v < lo || v > hi) ? outOfRange() : v; }
    constexpr int round(double v)                       { return (int)(v < 0 ? v - 0.5 : v + 0.5); }

}


// One step of a level (3 bytes; the Pokitto's took 5):
//
//   b0: level type (4 bits), flip (1), formation / sequence index bits 0-2
//   b1: enemy index or position flags (6 bits), index bits 3-4
//   b2: delay
struct LevelData {

    uint8_t b0, b1, b2;

    // (Some of the original's steps give no delay: as an aggregate, it was 0.)
    constexpr LevelData(LevelType levelType, int enemyIndex, int index, bool flipHorizontal, int delay = 0)
        : b0((uint8_t)((uint8_t)levelType | (flipHorizontal ? 0x10 : 0) | ((Pack::check(index, 0, 31) & 7) << 5))),
          b1((uint8_t)(Pack::check(enemyIndex, 0, 63) | ((index >> 3) << 6))),
          b2((uint8_t)Pack::check(delay, 0, 255)) {}

    LevelType levelType() const                         { return (LevelType)(b0 & 15); }
    bool flipHorizontal() const                         { return (b0 & 0x10) != 0; }
    uint8_t index() const                               { return (uint8_t)((b0 >> 5) | ((b1 >> 6) << 3)); }
    uint8_t enemyIndex() const                          { return (uint8_t)(b1 & 63); }
    uint8_t delay() const                               { return b2; }

};


// A formation entry (5 bytes; the Pokitto's took 12): a grid position, its
// enemy type and repeat, and a starting place (x and y + 128, 10 bits each).
struct FormationData {

    uint8_t grid, typeRepeat, xLo, yLo, hi;

    constexpr FormationData(int gridPosition, int x, int y, EnemyType enemyType, int repeat)
        : grid((uint8_t)Pack::check(gridPosition, 0, 255)),
          typeRepeat((uint8_t)((uint8_t)enemyType | (Pack::check(repeat, 0, 15) << 4))),
          xLo((uint8_t)(Pack::check(x + 128, 0, 1023) & 255)),
          yLo((uint8_t)(Pack::check(y + 128, 0, 1023) & 255)),
          hi((uint8_t)(((x + 128) >> 8) | (((y + 128) >> 8) << 2))) {}

    int8_t gridPosition() const                         { return (int8_t)grid; }
    EnemyType enemyType() const                         { return (EnemyType)(typeRepeat & 15); }
    uint8_t repeat() const                              { return (uint8_t)(typeRepeat >> 4); }
    int16_t x() const                                   { return (int16_t)((xLo | ((hi & 3) << 8)) - 128); }
    int16_t y() const                                   { return (int16_t)((yLo | ((hi >> 2) << 8)) - 128); }

};


// A step of a sequence (5 bytes; the Pokitto's took 16). The moves are in
// Q6 (64 = one pixel, so up to +/- 1.98 a frame); the PosAbsolute,
// PosRelative and PosOffset places are in whole pixels (+/- 127).
struct SequenceData {

    SequenceType patternType;
    uint8_t repeat;
    uint8_t imageIndex;
    int8_t xRaw, yRaw;

    static constexpr bool isPlace(SequenceType t) {
        return t == SequenceType::PosAbsolute || t == SequenceType::PosRelative || t == SequenceType::PosOffset;
    }

    static constexpr int8_t encode(SequenceType t, double v) {
        return (int8_t)Pack::check(isPlace(t) ? Pack::round(v) : Pack::round(v * 64), -128, 127);
    }

    constexpr SequenceData(SequenceType patternType, int repeat, double x, double y, int imageIndex)
        : patternType(patternType), repeat((uint8_t)Pack::check(repeat, 0, 255)), imageIndex((uint8_t)Pack::check(imageIndex, 0, 23)),
          xRaw(encode(patternType, x)), yRaw(encode(patternType, y)) {}

    // The numbers in Q8.
    q8_t x() const                                      { return isPlace(patternType) ? xRaw * 256 : xRaw * 4; }
    q8_t y() const                                      { return isPlace(patternType) ? yRaw * 256 : yRaw * 4; }

};


struct Transform {

    bool activated = false;
    uint8_t counter = 0;
    uint8_t deaths = 0;
    uint8_t rewardImageCounter = 0;		// Counter showing reward ..
    uint8_t rewardImageIndex = 0;		// Image to show - Scorpion = 0, Midori = 1, Galaxian = 2 ..
    int16_t rewardImageX = 0;
    int16_t rewardImageY = 0;

};

struct Challenge {

    uint8_t level;
    uint32_t score = 0;
    uint32_t hitsOverall = 0;
    int8_t sequence = -1;
    uint8_t hitsThisSequence = 0;
    uint8_t rewardImageCounter = 0;		// Counter showing reward ..
    uint8_t rewardImageIndex = 0;		// Image to show - Scorpion = 0, Midori = 1, Galaxian = 2 ..
    int16_t rewardImageX = 0;
    int16_t rewardImageY = 0;
    uint8_t enemiesInWave = 0;
    uint8_t enemiesOverall = 0;

    void clear(bool retainLevel) {

        this->sequence = -1;
        this->score = 0;
        this->hitsOverall = 0;
        this->hitsThisSequence = 0;
        this->enemiesOverall = 0;

        if (!retainLevel) {
            level = 0;
        }

    }

    uint32_t getNumberOfHits() {

        return this->hitsOverall;

    }

    uint32_t getNumberOfEnemies() {

        return this->enemiesOverall;

    }

    uint32_t getScore() {

        return this->score;

    }

    void incDeaths() {

        this->hitsThisSequence++;
        this->hitsOverall++;
        this->score = this->score + 100;

    }

    void decScore() {

        if (this->score > 0) this->score = this->score - 100;

    }

};
