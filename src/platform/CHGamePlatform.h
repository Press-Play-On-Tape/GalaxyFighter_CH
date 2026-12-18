#pragma once

// -----------------------------------------------------------------------------
//  The parts of the Pokitto library Galaxy Fighters used, rebuilt on CHGame's.
//
//  The game keeps the Pokitto's coordinates for everything it moves and
//  collides, so it plays as it did: its play area is 200 x 176 (the Pokitto's
//  HUD took the last 20 of its 220 columns). Display draws them through one
//  scale, S = 164 / 256 (about 0.64), the same across and down: the play
//  area's 200 columns fill CHGame's 128 and its 176 rows take the top 113,
//  so nothing is squashed. The HUD is the 15 rows under it (Layout, in
//  src/utils/Layout.h). The art in art/ is drawn at that scale
//  (scripts/convert_pokitto_art.py).
// -----------------------------------------------------------------------------

#include <Arduino.h>
#include <CHGame.h>

#define BTN_LEFT    0
#define BTN_UP      1
#define BTN_RIGHT   2
#define BTN_DOWN    3
#define BTN_A       4
#define BTN_B       5
#define BTN_C       6
#define NUM_BTN     7

namespace CHGamePlatform {

    // The Pokitto's buttons: a count of the frames each has been held
    // (0 = up, 1 = went down this poll, 0xFFFF = came up this poll). C is
    // START or SELECT.
    class Buttons {

        public:

            void pollButtons();

            bool pressed(uint8_t b) const                   { return states[b] == 1; }
            bool released(uint8_t b) const                  { return states[b] == 0xFFFF; }

            // Held: on every period-th frame of holding it (every frame for 1).
            bool repeat(uint8_t b, uint16_t period) const {
                if (states[b] == 0xFFFF || states[b] == 0) return false;
                return period <= 1 ? true : (states[b] % period) == 1;
            }

        private:

            uint16_t states[NUM_BTN] = {};

    };

    struct Core {

        static Buttons buttons;
        static uint32_t &frameCount;

    };

    class Display {

        public:

            // The scale, as a fraction of 256.
            static constexpr int32_t S = 164;

            // Pokitto pixels to the screen's: a place, and a length.
            static int16_t sx(int32_t x)                    { return (int16_t)((x * S) >> 8); }
            static int16_t sy(int32_t y)                    { return (int16_t)((y * S) >> 8); }
            static int16_t len(int32_t n)                   { return (int16_t)((n * S + 128) >> 8); }

            static void clear()                             { gfx_clear(0); }

            // A sprite (src/images/Sprites.h) at a Pokitto place, mirrored or not ..
            static void drawBitmap(int32_t x, int32_t y, const uint8_t *image, bool flip = false) {
                sprite4(image, sx(x), sy(y), nullptr, 256, flip ? SPR_FLIP_H : 0);
            }

            // .. or at a place on the screen.
            static void drawImage(int16_t x, int16_t y, const uint8_t *image) { sprite4(image, x, y); }

            // On the screen.
            static void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint8_t c) { gfx_fillRect(x, y, w, h, c); }

            // Text in the 3 x 5 font, on the screen; centred on cx.
            static int16_t print(int16_t x, int16_t y, const char *s, uint8_t c) { return text35(x, y, s, c); }
            static int16_t width(const char *s)             { return text35Width(s); }
            static void printCentred(int16_t cx, int16_t y, const char *s, uint8_t c) { text35(cx - text35Width(s) / 2, y, s, c); }

            // A number, leading zeros and all.
            static void printDigits(int16_t x, int16_t y, uint32_t value, uint8_t digits, uint8_t c);

            // Words on a black plate, centred across the play area, at a Pokitto row.
            static void message(int32_t y, const char *s, uint8_t c = 7);

    };

}

// Text built up in a buffer: words and numbers (no printf: it costs flash).
class Text {

    public:

        Text &add(const char *s);
        Text &add(uint32_t value, uint8_t digits = 0);      // digits: at least that many, with leading zeros

        const char *str() const                             { return buffer; }
        operator const char *() const                       { return buffer; }

    private:

        char buffer[32] = {};
        uint8_t n = 0;

};

// The game's random numbers, as the Pokitto's rand() gave them (an xorshift
// here: newlib's rand() costs flash).
void rndSeed(uint32_t seed);
int32_t rnd(int32_t lo, int32_t hi);        // lo .. hi - 1

using PC = CHGamePlatform::Core;
using PD = CHGamePlatform::Display;
using PB = CHGamePlatform::Buttons;
