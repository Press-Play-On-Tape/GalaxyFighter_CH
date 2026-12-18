#pragma once

// The game's pictures. The sprites themselves are made from art/*.png by
// scripts/make_art.py (Sprites.h); these are the sets the game picks from by
// number, as the original's src/images/Images.h had them.

#include "Sprites.h"

namespace Images {

    extern const uint8_t * const Enemy_Bee[13];    // by rotation: 0 up, 6 right, 12 down (mirrored for the left)
    extern const uint8_t * const Enemy_Bee_Alt[13];    // the wings' other beat (0, 6 and 12)
    extern const uint8_t * const Enemy_Butterfly[13];
    extern const uint8_t * const Enemy_Butterfly_Alt[13];
    extern const uint8_t * const Enemy_Butterfly_Boss[13];
    extern const uint8_t * const Enemy_Butterfly_Boss_Alt[13];
    extern const uint8_t * const Enemy_Purple_Boss[13];
    extern const uint8_t * const Enemy_Purple_Boss_Alt[13];
    extern const uint8_t * const Enemy_Cyan_Boss[13];
    extern const uint8_t * const Enemy_Cyan_Boss_Alt[13];
    extern const uint8_t * const Enemy_Scorpion[13];
    extern const uint8_t * const Enemy_Midori[13];
    extern const uint8_t * const Enemy_Galaxian[13];
    extern const uint8_t * const Enemy_Tonbo[13];
    extern const uint8_t * const Enemy_Momiji[13];    // spins: its 7 frames, then again
    extern const uint8_t * const Enemy_Enterprise[13];
    extern const uint8_t * const Player[13];
    extern const uint8_t * const Player_Captured[13];
    extern const uint8_t * const EnemyExplosion[5];
    extern const uint8_t * const PlayerExplosion[4];
    extern const uint8_t * const Poof[7];    // the transform's puff (the original showed Poof_05 twice and never Poof_04)
    extern const uint8_t * const Tractor[10];    // the beam's five pieces, top down, then their highlights
    extern const uint8_t * const EnemyBullet[3];    // small, medium, large
    extern const uint8_t * const Asteroids[5];    // the challenge stages' backdrop

}
