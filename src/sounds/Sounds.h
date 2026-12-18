#pragma once

// -----------------------------------------------------------------------------
//  Sound on CHGame's buzzer.
//
//  The original played five sampled effects (original/src/sounds) and
//  streamed ten recorded jingles from the SD card (original/music/galaxy*.raw).
//  CHGame plays one note at a time, so each effect is a step table shaped
//  like the sample it replaces, and the jingles are short melodies written for
//  this port, played once. The explosion, a stream on the Pokitto, is an
//  effect here.
// -----------------------------------------------------------------------------

#include <CHGame.h>

namespace Sounds {

    // A credit put in: two bright pings.
    AUDIO_STEPS(COIN) = { AUDIO_STEP(1976, 0, 50), AUDIO_STEP(2637, 0, 140) };

    // The next ship coming in: a rising call.
    AUDIO_STEPS(NEW_LIFE) = { AUDIO_STEP(523, 1047, 160), AUDIO_REST(30), AUDIO_STEP(784, 1568, 160), AUDIO_REST(30), AUDIO_STEP(1047, 2093, 240) };

    // A shot: a short falling zip.
    AUDIO_STEPS(SHOOT) = { AUDIO_STEP(3200, 1400, 45) };

    // An enemy peeling off to attack: a falling whistle.
    AUDIO_STEPS(SEQUENCE_START) = { AUDIO_STEP(2400, 1200, 140), AUDIO_STEP(1300, 900, 80) };

    // An extra ship: a quick run up, twice.
    AUDIO_STEPS(EXTRA_LIFE) = {
        AUDIO_STEP(1047, 0, 50), AUDIO_STEP(1319, 0, 50), AUDIO_STEP(1568, 0, 50), AUDIO_STEP(2093, 0, 90), AUDIO_REST(40),
        AUDIO_STEP(1047, 0, 50), AUDIO_STEP(1319, 0, 50), AUDIO_STEP(1568, 0, 50), AUDIO_STEP(2093, 0, 160),
    };

    // The fighter blown up: a long rumbling fall.
    AUDIO_STEPS(EXPLOSION) = { AUDIO_STEP(900, 300, 120), AUDIO_STEP(420, 160, 220), AUDIO_STEP(300, 90, 400) };

    // In the order of SoundEffect (src/utils/Enums.h), with the original's
    // priorities: a higher one is not cut off by a lower.
    static const audio::Effect EFFECTS[] = {
        AUDIO_EFFECT(COIN, 1),
        AUDIO_EFFECT(NEW_LIFE, 4),
        AUDIO_EFFECT(SHOOT, 1 | audio::SOFT),
        AUDIO_EFFECT(SEQUENCE_START, 2 | audio::SOFT),
        AUDIO_EFFECT(EXTRA_LIFE, 5),
        AUDIO_EFFECT(EXPLOSION, 6),
    };


    // The jingles: (MIDI note, length) pairs, 0 = a rest.

    // A stage begins: a bright march in C.
    static const uint8_t INTRO_NOTES[] = {
        84,2, 88,1, 91,1, 96,3, 0,1, 93,2, 91,1, 88,1, 89,3, 0,1,
        86,2, 89,1, 93,1, 98,3, 0,1, 96,1, 95,1, 93,1, 95,1, 96,6,
    };

    // A new best score: a fanfare.
    static const uint8_t SCORE_TOP_NOTES[] = {
        91,1, 91,1, 91,1, 96,4, 0,1, 93,1, 96,1, 100,4, 0,1,
        98,1, 96,1, 98,1, 100,2, 103,6,
    };

    // A score in the table: a shorter, gentler run.
    static const uint8_t SCORE_OTHER_NOTES[] = {
        88,1, 91,1, 93,2, 91,1, 93,1, 96,4, 0,1, 95,1, 96,5,
    };

    // A challenge stage: a call to arms.
    static const uint8_t CHALLENGE_START_NOTES[] = {
        86,1, 90,1, 93,1, 98,3, 0,1, 98,1, 97,1, 98,4,
    };

    // A challenge stage over.
    static const uint8_t CHALLENGE_FINISH_NOTES[] = {
        93,2, 91,1, 89,1, 88,2, 86,2, 88,1, 89,1, 91,4, 0,1, 84,4,
    };

    // A challenge stage cleared, every enemy hit.
    static const uint8_t CHALLENGE_PERFECT_NOTES[] = {
        84,1, 88,1, 91,1, 96,1, 100,1, 103,2, 0,1, 103,1, 101,1, 100,1, 98,1, 100,6,
    };

    // The fighter caught in the beam: a slow, sinking wail.
    static const uint8_t CAPTURED_NOTES[] = {
        93,3, 92,3, 91,3, 90,3, 89,2, 88,2, 87,2, 86,2, 85,6,
    };

    static const audio::Melody INTRO             = { INTRO_NOTES, sizeof(INTRO_NOTES) / 2, 110, 14 };
    static const audio::Melody SCORE_TOP         = { SCORE_TOP_NOTES, sizeof(SCORE_TOP_NOTES) / 2, 120, 16 };
    static const audio::Melody SCORE_OTHER       = { SCORE_OTHER_NOTES, sizeof(SCORE_OTHER_NOTES) / 2, 120, 16 };
    static const audio::Melody CHALLENGE_START   = { CHALLENGE_START_NOTES, sizeof(CHALLENGE_START_NOTES) / 2, 100, 14 };
    static const audio::Melody CHALLENGE_FINISH  = { CHALLENGE_FINISH_NOTES, sizeof(CHALLENGE_FINISH_NOTES) / 2, 120, 14 };
    static const audio::Melody CHALLENGE_PERFECT = { CHALLENGE_PERFECT_NOTES, sizeof(CHALLENGE_PERFECT_NOTES) / 2, 90, 12 };
    static const audio::Melody CAPTURED          = { CAPTURED_NOTES, sizeof(CAPTURED_NOTES) / 2, 120, 8 };

}
