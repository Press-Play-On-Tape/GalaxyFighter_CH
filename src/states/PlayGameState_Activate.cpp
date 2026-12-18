#include "PlayGameState.h"


// ----------------------------------------------------------------------------
//  Initialise state ..
//
void PlayGameState::activate() {

    this->levelStartType = LevelStartType::StartOfGame_Init;
    this->counter = LEVEL_DELAY;
    this->level = 0;
    this->score = 0;
    this->stageType = StageType::Normal;
    this->startPulse = false;
    
    this->enemies.reset();
    this->player.reset(true);
    this->bullets.reset();
    this->enemyBullets.reset();

    this->initStarField();

    this->challenge.clear(false);
    this->transform = Transform();
    this->gamePaused = false;
    this->captureController.reset();

    this->extraLife1 = false;
    this->extraLife2 = false;
    this->extraLifeCounter = 0;
    this->starFieldSpeed = 1;
    this->bulletsInPlay = this->getBulletsInPlay();
    this->invalidateHUD();
    
}
