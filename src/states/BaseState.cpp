#include "BaseState.h"

#include "../utils/Constants.h"
#include "../utils/Enums.h"
#include "../utils/Structs.h"
#include "../utils/Utils.h"


// ----------------------------------------------------------------------------
//  Update star field .. 
//
void BaseState::updateStarField(uint8_t speed) {

    for (uint32_t x = 0; x < STAR_COUNT; x++) {
        
        this->stars[x] = this->stars[x] + speed;
        if (this->stars[x] > 180) this->stars[x] = -rnd(0, 120) - (50 * (speed / 20));
        
    }

}


// ----------------------------------------------------------------------------
//  Update star field .. 
//
void BaseState::initStarField() {

    // Populate star field ..

    for (uint32_t x = 0; x < STAR_COUNT; x++) {
        
        this->stars[x] = rnd(0, 220) - 50;
        
    }

}


// ----------------------------------------------------------------------------
//  Render the star field: the Pokitto's columns 7 apart, so 32 across (four
//  beyond the play area's 200 are not drawn). In play every third column is
//  left out, to keep the stars from crowding the smaller screen ..
//
void BaseState::renderStarField(uint8_t speed, bool wholeScreen) {

    for (uint32_t x = 0; x < STAR_COUNT; x++) {

        if (!wholeScreen && x % 3 == 2) continue;

        const uint8_t colour = (x % 2 == 0 ? 6 : 5);
        const int16_t sx = PD::sx(x * STAR_SPACING);
        const int16_t sy = wholeScreen ? (this->stars[x] * 186) >> 8 : PD::sy(this->stars[x]);    // 176 rows to 128, or through the scale
        const int16_t h = PD::len(speed);

        if (sx >= 128) continue;

        if (h <= 1) {
            gfx_pixel(sx, sy, colour);
        }
        else {
            gfx_vline(sx, sy, h, colour);
        }

    }

}


// ----------------------------------------------------------------------------
//  Play a sound effect. The Pokitto's let a higher priority one carry on; on
//  CHGame the sound library does that (the priorities are in Sounds::EFFECTS).
//
void BaseState::playSFX(SoundEffect effect) {

    Utils::playSoundEffect(effect);

}
