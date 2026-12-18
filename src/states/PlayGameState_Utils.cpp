#include "PlayGameState.h"

#include "../data/Data.h"

// ----------------------------------------------------------------------------
//  An enemy hit in a challenge stage: a whole wave hit is a bonus ..
//
void PlayGameState::challengeRecordDeath(Enemy * enemy) {

    static const uint16_t challengesScore[] = { 1000, 1500, 2000, 3000 };

    const uint8_t index = (this->challenge.level / 2 < 4 ? this->challenge.level / 2 : 3);

    this->challenge.incDeaths();

    if (this->challenge.hitsThisSequence == this->challenge.enemiesInWave) {

        this->score = this->score + challengesScore[index];
        this->checkExtraLife();

        this->challenge.rewardImageCounter = 75;
        this->challenge.rewardImageIndex = index;
        this->challenge.rewardImageX = enemy->getX();
        this->challenge.rewardImageY = enemy->getY();

        if (this->challenge.rewardImageX < 0)       this->challenge.rewardImageX = 0;
        if (this->challenge.rewardImageX > 180)     this->challenge.rewardImageX = 180;
        if (this->challenge.rewardImageY < 0)       this->challenge.rewardImageY = 0;
        if (this->challenge.rewardImageY > 164)     this->challenge.rewardImageY = 164;

    }

}


// ----------------------------------------------------------------------------
//  Increment the level .. 
//
void PlayGameState::incLevel() {

    this->counter = LEVEL_DELAY;
    this->level++;
    
    this->enemyBullets.decDelayCountdown();
    this->enemies.disableAllEnemies();
    this->stageType = Formations::levels_Type[this->level % Formations::NUMBER_OF_LEVELS];

    if (this->stageType == StageType::Challenge) {

        this->challenge.clear(true);
        this->challenge.level++;
        Utils::playMusicStream(SDStream::ChallengeStart);

    }

    this->levelStartType = LevelStartType::StartNextLevel;
    this->bulletsInPlay = this->getBulletsInPlay();

}


// ----------------------------------------------------------------------------
//  Load level details .. 
//
void PlayGameState::loadLevel(uint32_t level) {
                
    this->levelData = Data::level(level % Formations::NUMBER_OF_LEVELS);         // from the SD card, into RAM
    this->levelData_Counter = 0;
    this->levelData_Delay = 0;
    this->levelData_Delay_All = 0;
    this->levelData_Delay_AfterCompletion = 0;
    this->repeatStart = 0;
    this->levelStartType = LevelStartType::None;

    this->transform.activated = false;
    this->transform.deaths = 0;
    this->transform.counter = 0;
                
}


// ----------------------------------------------------------------------------
//  Handle player dead .. 
//
void PlayGameState::handlePlayerDead(bool suppressExplosionFX) {

    switch (this->captureController.getCapturedPlayer()) {
        
        case CapturedPlayer::Joined:
    
            if (this->player.getHealth() == 0) {

                if (!suppressExplosionFX) Utils::playMusicStream(SDStream::Explosion);
    
            }
            
            break;

        case CapturedPlayer::Dying:            
            
            if (this->player.getHealth() == 0) {

                if (!suppressExplosionFX) Utils::playMusicStream(SDStream::Explosion);
                this->captureController.setCapturedPlayer(CapturedPlayer::Dead);

            }
            
            break;

        case CapturedPlayer::Dead:

            this->player.setEnabled(true);
            this->player.setHealth(PLAYER_MAX_HEALTH);

            if (!this->player.isExploding() && this->player.getJustHitSide() == Side::Left) {

                this->player.setX(this->player.getX() + this->player.getWidth());
                this->captureController.setCapturedPlayer(CapturedPlayer::Complete);

            }

            if (!this->player.isExploding() && this->player.getJustHitSide() == Side::Right) {

                this->captureController.setCapturedPlayer(CapturedPlayer::Complete);

            }

            break;

        default:
        
            if (this->player.getHealth() == 0) {
                
                if (!suppressExplosionFX) Utils::playMusicStream(SDStream::Explosion);
                this->player.setEnabled(false);
                this->player.decLives();
    
                if (this->player.getLives() > 0) {
    
                    this->levelStartType = LevelStartType::NewLife_Init;
                    this->player.setHealth(PLAYER_MAX_HEALTH);    
                    this->player.setY(PLAYER_Y_POS);
                    this->counter = LEVEL_DELAY;
    
                }
                else {
    
                    this->levelStartType = LevelStartType::EndOfGame;
                    this->counter = LEVEL_DELAY;

                }
                
            }
            
            break;

    }

}


// ----------------------------------------------------------------------------
//  Handle player buttons .. 
//
void PlayGameState::handlePlayerButtons(bool allowShoot) {

    const CapturedPlayer capturedPlayer = this->captureController.getCapturedPlayer();

    if (capturedPlayer == CapturedPlayer::None || capturedPlayer == CapturedPlayer::Above || 
        capturedPlayer == CapturedPlayer::Joined || capturedPlayer == CapturedPlayer::Dying ||
        capturedPlayer == CapturedPlayer::Complete) {
            
        if (PC::buttons.repeat(BTN_LEFT, 1)) {
            this->player.decX();
        }
        
        if (PC::buttons.repeat(BTN_RIGHT, 1)) {
            this->player.incX();
        }

        if (PC::buttons.pressed(BTN_A) && allowShoot) {
            
            const uint32_t bulletIdx = this->bullets.getFirstDisabledBullet(this->bulletsInPlay);
        
            if (bulletIdx != NO_BULLET) {

                Bullet * bullet = this->bullets.getBullet(bulletIdx);
                bullet->setX(player.getX() + 5);
                bullet->setY(player.getY() - 8);
                bullet->setEnabled(true);

                if (capturedPlayer == CapturedPlayer::Joined) {

                    bullet = this->bullets.getBullet(bulletIdx + PLAYER_NO_OF_BULLETS);
                    bullet->setX(player.getX() + 16 + 5);          // the second ship's nose, as the first's (the original's art had it at + 23)
                    bullet->setY(player.getY() - 8);
                    bullet->setEnabled(true);

                }

                this->playSFX(SoundEffect::Shoot);

            }

        }

    }

    if (PC::buttons.pressed(BTN_C)) {

        this->gamePaused = !this->gamePaused;

    }

}


// ----------------------------------------------------------------------------
//  Handle start of play screen transitions .. 
//
void PlayGameState::handleStartOfPlay() {  

    switch (this->levelStartType) {

        case LevelStartType::StartOfGame:
        case LevelStartType::StartNextLevel:

            this->loadLevel(this->level);
            this->counter = 0;
            this->levelStartType = LevelStartType::None;
            return;

        case LevelStartType::NewLife:

            this->player.setEnabled(true);
            this->levelStartType = LevelStartType::None;
            this->counter = 0;
            return;

        default: break;

    }

}


// ----------------------------------------------------------------------------
//  Check if a free life should be granted .. 
//
void PlayGameState::checkExtraLife() {  

    if (this->score > 25000 && extraLife1 == false && this->player.getLives() <= 3) {

        extraLife1 = true;
        this->player.incLives();
        this->playSFX(SoundEffect::ExtraLife);
        this->extraLifeCounter = 120;

    }

    if (this->score > 100000 && extraLife2 == false && this->player.getLives() <= 3) {

        extraLife2 = true;
        this->player.incLives();
        this->playSFX(SoundEffect::ExtraLife);
        this->extraLifeCounter = 120;

    }

}


// ----------------------------------------------------------------------------
//  Select the enemy bullet type based on level: the chance, in sixths, of a
//  small, medium or large one ..
//
BulletType PlayGameState::getEnemyBulletType() {  

    static const uint8_t odds[5][2] = {     // sixths small, then sixths small or medium
        { 6, 6 },                           // levels 0 - 2
        { 4, 6 },                           // 3 - 6
        { 2, 4 },                           // 7 - 10
        { 1, 3 },                           // 11 - 14
        { 0, 2 },                           // 15 on
    };

    const uint8_t band = this->level < 3 ? 0 : this->level < 7 ? 1 : this->level < 11 ? 2 : this->level < 15 ? 3 : 4;
    const int32_t r = rnd(0, 6);

    if (r < odds[band][0]) return BulletType::Small;
    if (r < odds[band][1]) return BulletType::Medium;
    return BulletType::Large;

}


// ----------------------------------------------------------------------------
//  How many shots the player may have at once: one more in a challenge
//  stage (2, 6, 10, 14 ..).
//
uint8_t PlayGameState::getBulletsInPlay() {  

    if (this->level % 4 == 2) {

        return PLAYER_NO_OF_BULLETS;

    }

    return PLAYER_NO_OF_BULLETS - 1;

}


// ----------------------------------------------------------------------------
//  Handle level actions .. 
//
void PlayGameState::handleLevelActions() {  

    const LevelData action = this->levelData[this->levelData_Counter++];

    switch (action.levelType()) {

        case LevelType::SetFormation:

            this->formation = Data::formation(action.index());                     // likewise
            this->challenge.enemiesInWave = action.enemyIndex();
            this->challenge.hitsThisSequence = 0;
            this->challenge.enemiesOverall = this->challenge.enemiesOverall + action.enemyIndex();
            this->enemies.populateFormation(this->formation, this->stageType == StageType::Normal && this->level > 8);
            this->enemies.pulseFormation();

            if (this->stageType == StageType::Challenge) {
                this->challenge.sequence++;
            }

            break;

        case LevelType::LaunchSequence:
            {
                Enemy *enemy = enemies.getEnemy(action.enemyIndex());
                enemy->setFlipHorizontal(action.flipHorizontal());
                enemy->setSequence(action.index());

                this->levelData_Delay = action.delay();

            }
            break;

        case LevelType::LaunchSequenceTractor:

            if (rnd(0, 2) == 0 && this->captureController.getCapturedPlayer() == CapturedPlayer::None) {

                if (this->enemies.launchEnemies(action.enemyIndex(), EnemyFormation::Single, action.flipHorizontal(), action.index())) {
                    this->playSFX(SoundEffect::SequenceStart);
                    this->levelData_Delay = action.delay();
                }

            }
            break;

        case LevelType::LaunchSequence_Rand_1:
        case LevelType::LaunchSequence_Rand_2:
        case LevelType::LaunchSequence_Rand_4:
            {
                const EnemyFormation enemyFormation = action.levelType() == LevelType::LaunchSequence_Rand_1 ? EnemyFormation::Single :
                                                      action.levelType() == LevelType::LaunchSequence_Rand_2 ? EnemyFormation::Two : EnemyFormation::Four;

                if (rnd(0, 3) <= 1 && this->enemies.launchEnemies(action.enemyIndex(), enemyFormation, action.flipHorizontal(), action.index())) {

                    this->playSFX(SoundEffect::SequenceStart);
                    this->levelData_Delay = action.delay();
                    
                }

            }
            break;

        case LevelType::Delay:
            this->levelData_Delay = action.delay();
            break;

        case LevelType::DelayUntilAllFinished:
            this->levelData_Delay_All = 65535;
            this->levelData_Delay_AfterCompletion = action.delay();
            break;

        case LevelType::StartPulse:
            this->startPulse = true;
            this->levelData_Delay = action.delay();
            break;

        case LevelType::RepeatStart:
            this->repeatStart = this->levelData_Counter;
            this->levelData_Delay = action.delay();
            break;

        case LevelType::RepeatEnd:
            this->levelData_Counter = this->repeatStart;
            this->levelData_Delay = action.delay();
            break;

        case LevelType::Transform:
            
            if (rnd(0, 3) <= 1 && this->transform.activated == false) {

                const uint32_t enemyIdx = enemies.canTransformEnemy(action.enemyIndex());
                this->levelData_Delay = action.delay();

                if (enemyIdx != NO_ENEMY) {

                    Enemy * enemy = this->enemies.getEnemy(enemyIdx);
                    enemy->setEnabled(false);

                    for (uint8_t i = 0; i < 3; i++) {

                        Enemy * enemy2 = this->enemies.getEnemy(i);
                        enemy2->setEnabled(true);
                        enemy2->setX(enemy->getX());
                        enemy2->setY(enemy->getY());

                    }

                    this->transform.activated = true;

                }

            }
            else {

                this->levelData_Counter = this->levelData_Counter + 4;

            } 

            break;

        case LevelType::TransformLaunchSequence:

            if (this->transform.activated == true) {

                Enemy *enemy = enemies.getEnemy(action.enemyIndex());
                enemy->setFlipHorizontal(action.flipHorizontal());
                enemy->setSequence(action.index());
                this->levelData_Delay = action.delay();
        
            }
            break;

        case LevelType::DisableAll:
            this->enemies.disableAllEnemies();
            this->levelData_Delay = action.delay();
            break;

        case LevelType::End:

            if (this->stageType == StageType::Normal) {

                this->levelStartType = LevelStartType::StartNextLevel;

            }
            else {

                this->counter = CHALLENGE_RESULTS_DELAY;
                this->levelStartType = LevelStartType::ChallengeResults;

                Utils::playMusicStream(this->challenge.getNumberOfHits() != this->challenge.getNumberOfEnemies() ? SDStream::ChallengeFinish : SDStream::ChallengePerfect);

            }
            break;

        default: break;

    }

}
