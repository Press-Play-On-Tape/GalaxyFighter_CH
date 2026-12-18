#include "Sounds.h"

#include "../utils/Utils.h"
#include "../utils/GameCookie.h"


bool GameCookie::dirty = false;


// ----------------------------------------------------------------------------
//  A sound effect: audio:: keeps a higher priority one sounding, as the
//  original's playSFX_ByPriority() did.
//
void Utils::playSoundEffect(SoundEffect effect) {

    audio::sfx(effect);

}


// ----------------------------------------------------------------------------
//  One of the original's streamed jingles, as a melody (once). A captured
//  fighter rescued, or shot down, used the challenge stage's two (galaxy5
//  and galaxy6), and does here.
//
void Utils::playMusicStream(SDStream stream) {

    const audio::Melody *m = nullptr;

    switch (stream) {

        case SDStream::StageIntro:          m = &Sounds::INTRO; break;
        case SDStream::ScoreTop:            m = &Sounds::SCORE_TOP; break;
        case SDStream::ScoreOther:          m = &Sounds::SCORE_OTHER; break;
        case SDStream::ChallengeStart:      m = &Sounds::CHALLENGE_START; break;
        case SDStream::ChallengeFinish:
        case SDStream::FighterRescued:      m = &Sounds::CHALLENGE_FINISH; break;
        case SDStream::ChallengePerfect:
        case SDStream::FighterDestroyed:    m = &Sounds::CHALLENGE_PERFECT; break;
        case SDStream::FighterCaptured:     m = &Sounds::CAPTURED; break;

        case SDStream::Explosion:
            audio::sfx(SoundEffect::Explosion);
            return;

        default:
            audio::stopMusic();
            return;

    }

    audio::melody(*m, false);

}
