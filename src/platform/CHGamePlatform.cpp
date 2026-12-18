#include "CHGamePlatform.h"

namespace CHGamePlatform {

    // -------------------------------------------------------------------------
    //  Buttons

    Buttons Core::buttons;
    uint32_t &Core::frameCount = chgame.frameCount;

    void Buttons::pollButtons() {

        const uint8_t now = chgame.buttons();
        static const uint8_t masks[NUM_BTN] = {
            LEFT_BUTTON, UP_BUTTON, RIGHT_BUTTON, DOWN_BUTTON, A_BUTTON, B_BUTTON, START_BUTTON | SELECT_BUTTON
        };

        for (uint8_t i = 0; i < NUM_BTN; i++) {

            if (now & masks[i]) {
                if (states[i] == 0xFFFF) states[i] = 0;
                if (states[i] < 0xFFFE) states[i]++;
            }
            else {
                states[i] = (states[i] != 0 && states[i] != 0xFFFF) ? 0xFFFF : 0;
            }

        }

    }


    // -------------------------------------------------------------------------
    //  Display

    void Display::printDigits(int16_t x, int16_t y, uint32_t value, uint8_t digits, uint8_t c) {

        Text t;
        text35(x, y, t.add(value, digits), c);

    }

    void Display::message(int32_t y, const char *s, uint8_t c) {

        const int16_t w = text35Width(s);
        const int16_t top = sy(y);

        gfx_fillRect(62 - w / 2, top, w + 5, 9, 0);
        text35(64 - w / 2, top + 2, s, c);

    }

}


// -----------------------------------------------------------------------------
//  Text

Text &Text::add(const char *s) {

    while (*s && n < sizeof(buffer) - 1) buffer[n++] = *s++;
    buffer[n] = 0;
    return *this;

}

Text &Text::add(uint32_t value, uint8_t digits) {

    char tmp[10];
    uint8_t len = 0;

    do {
        tmp[len++] = '0' + (value % 10);
        value /= 10;
    } while (value > 0 && len < sizeof(tmp));

    while (len < digits && len < sizeof(tmp)) tmp[len++] = '0';
    while (len > 0 && n < sizeof(buffer) - 1) buffer[n++] = tmp[--len];

    buffer[n] = 0;
    return *this;

}


// -----------------------------------------------------------------------------
//  Random numbers

static uint32_t rndState = 0x9E3779B9;

void rndSeed(uint32_t seed) {

    rndState = seed != 0 ? seed : 0x9E3779B9;

}

int32_t rnd(int32_t lo, int32_t hi) {

    if (lo >= hi) return lo;

    uint32_t x = rndState;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    rndState = x;

    return lo + (int32_t)(x % (uint32_t)(hi - lo));

}
