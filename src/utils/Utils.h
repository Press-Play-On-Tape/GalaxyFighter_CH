#pragma once

#include "../platform/CHGamePlatform.h"
#include "Constants.h"
#include "Enums.h"


struct Rect {
    int16_t x;
    int16_t y;
    uint8_t width;
    uint8_t height;
};

namespace Utils {

    static inline bool collide(Rect rect1, Rect rect2) {
        return !(rect2.x                >= rect1.x + rect1.width  ||
                 rect2.x + rect2.width  <= rect1.x                ||
                 rect2.y                >= rect1.y + rect1.height ||
                 rect2.y + rect2.height <= rect1.y);
    }


    // This gets the length of an array at compile time
    template< typename T, size_t N > constexpr size_t ArrayLength(T (&)[N]) {
    	return N;
    }

    static inline uint16_t getFrameCount() {

        return PC::frameCount;

    }

    static inline uint16_t getFrameCount(uint16_t mod) {

        return (PC::frameCount % mod);

    }

    static inline bool getFrameCountHalf(uint16_t mod) {

        return ((PC::frameCount % mod) > (mod /2));

    }

    static inline bool isFrameCount(uint16_t mod) {

        return ((PC::frameCount % mod) == 0);

    }

    static inline bool isFrameCount(uint16_t mod, uint16_t val) {

        return ((PC::frameCount % mod) == val);

    }


    // ----------------------------------------------------------------------------
    //  A better absolute as it uses less memory than the standard one ..
    //
    template<typename T> T absT(const T & v) {

      return (v < 0) ? -v : v;

    }


    // ----------------------------------------------------------------------------
    //  Sound (src/sounds/Sounds.cpp): the Pokitto streamed its tunes from the SD
    //  card; here they are melodies for the buzzer, played once.
    //
    void playMusicStream(SDStream stream);
    void playSoundEffect(SoundEffect effect);

}
