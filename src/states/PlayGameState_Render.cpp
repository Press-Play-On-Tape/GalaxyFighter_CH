#include "PlayGameState.h"

#include "../data/Data.h"
#include "../utils/Layout.h"
#include "../utils/Palettes.h"


// ----------------------------------------------------------------------------
//  An enemy's picture at a rotation. The original drew the bosses and the
//  newer enemies a pixel left of their place.
//
static const uint8_t *enemyImage(Enemy *enemy, uint8_t rot, bool wingsAlt, int8_t &dx) {

    dx = -1;

    switch (enemy->getEnemyType()) {

        case EnemyType::Butterfly:
            dx = 0;
            return (wingsAlt ? Images::Enemy_Butterfly_Alt : Images::Enemy_Butterfly)[rot];

        case EnemyType::Butterfly_Boss:
            dx = 0;
            if (enemy->getHealth() == 2) return (wingsAlt ? Images::Enemy_Butterfly_Boss_Alt : Images::Enemy_Butterfly_Boss)[rot];
            return (wingsAlt ? Images::Enemy_Butterfly_Alt : Images::Enemy_Butterfly)[rot];

        case EnemyType::Bee:
            dx = 0;
            return (wingsAlt ? Images::Enemy_Bee_Alt : Images::Enemy_Bee)[rot];

        case EnemyType::Purple:         return (wingsAlt ? Images::Enemy_Purple_Boss_Alt : Images::Enemy_Purple_Boss)[rot];
        case EnemyType::Cyan:           return (wingsAlt ? Images::Enemy_Cyan_Boss_Alt : Images::Enemy_Cyan_Boss)[rot];
        case EnemyType::Scorpion:       return Images::Enemy_Scorpion[rot];
        case EnemyType::Midori:         return Images::Enemy_Midori[rot];
        case EnemyType::Galaxian:       return Images::Enemy_Galaxian[rot];
        case EnemyType::Tonbo:          return Images::Enemy_Tonbo[rot];
        case EnemyType::Momiji:         return Images::Enemy_Momiji[rot];
        case EnemyType::Enterprise:     return Images::Enemy_Enterprise[rot];
        case EnemyType::Player:         return Images::Player[rot];
        default:                        return nullptr;

    }

}


// ----------------------------------------------------------------------------
//  Render the state: the play area, clipped to its 113 rows, then the HUD
//  under it. The framebuffer keeps what was drawn, so only the play area is
//  cleared: the HUD is drawn again only when it changes ..
//
void PlayGameState::render() {

    gfx_fillRect(0, 0, 128, Layout::Play_H, 0);

    gfx_setClip(0, 0, 128, Layout::Play_H);

    this->renderStarField(this->starFieldSpeed);


    // Render background for challenge ..

    if (this->stageType == StageType::Challenge && this->counter == 0) {

        static const uint8_t asteroids[5][2] = { { 5, 50 }, { 40, 38 }, { 95, 48 }, { 133, 60 }, { 171, 60 } };

        for (uint8_t i = 0; i < 5; i++) {
            PD::drawBitmap(asteroids[i][0], asteroids[i][1], Images::Asteroids[i]);
        }

    }

    this->renderEnemies();
    

    // Draw player bullets ..
                
    for (uint32_t x = 0; x < (PLAYER_NO_OF_BULLETS * 2); x++) {
        
        Bullet * bullet = this->bullets.getBullet(x);
        
        if (bullet->isEnabled()) {

            // The bullets are 1 x 4 on the screen. They leave from 5 to the
            // right of the ship (or enemy), so they are drawn 5 to the right of
            // its place on the screen: the same column as its nose every time,
            // whichever way the scale rounds. A pixel down: the middle of the
            // original's 10 rows.

            PD::drawImage(PD::sx(bullet->getX() - 5) + 5, PD::sy(bullet->getY()) + 1, Images::Bullet);

        }

    }
    
    
    // Draw enemy bullets ..
            
    for (uint32_t x = 0; x < ENEMY_NO_OF_BULLETS; x++) {
        
        EnemyBullet * bullet = this->enemyBullets.getBullet(x);
        
        if (bullet->isEnabled()) {

            PD::drawImage(PD::sx(bullet->getX() - 5) + 5, PD::sy(bullet->getY()) + 1, Images::EnemyBullet[static_cast<uint8_t>(bullet->getBulletType()) - 2]);       // as the player's

        }

    }     


    // Draw captured player if it is re-joining the player ..

    if (this->captureController.getCapturedPlayer() == CapturedPlayer::Joining) {

        PD::drawBitmap(this->captureController.getX(), this->captureController.getY(), Images::Player[this->captureController.getImage()], this->captureController.getImageFlip());

    }

    this->renderPlayer();


    // Render the points for a transformed trio, or a challenge wave, all hit ..

    if (this->transform.rewardImageCounter > 0) {

        static const char * const points[] = { "1000", "2000", "3000" };
        PD::print(PD::sx(this->transform.rewardImageX), PD::sy(this->transform.rewardImageY), points[this->transform.rewardImageIndex], Colour::Blue);

    }

    if (this->challenge.rewardImageCounter > 0) {

        static const char * const points[] = { "1000", "1500", "2000", "3000" };
        PD::print(PD::sx(this->challenge.rewardImageX), PD::sy(this->challenge.rewardImageY), points[this->challenge.rewardImageIndex], Colour::Blue);

    }

    this->renderOverlays();

    gfx_resetClip();

    this->renderHUD();

}


// ----------------------------------------------------------------------------
//  The enemies: those in formation, those flying, the tractor beams, the
//  transform's puffs and the explosions ..
//
void PlayGameState::renderEnemies() {

    const bool alt = !this->gamePaused && Utils::getFrameCountHalf(64);
    Enemy * const captor = this->captureController.getEnemy();
    const CapturedPlayer capturedPlayer = this->captureController.getCapturedPlayer();

    for (uint8_t pass = 0; pass < 2; pass++) {

        for (uint32_t x = 0; x < ENEMY_COUNT; x++) {
            
            Enemy *enemy = this->enemies.getEnemy(x);

            if (!enemy->isEnabled()) continue;

            int16_t ex, ey;
            uint8_t rot;
            bool flip, wingsAlt;

            if (pass == 0) {

                // In formation: upright, the wings beating.

                if (!enemy->isVisible() || enemy->inSequence()) continue;

                ex = enemy->getX_Formation();
                ey = enemy->getY_Formation();
                rot = 0;
                flip = false;
                wingsAlt = !(enemy->isUprightPosition() && alt);

            }
            else {

                // Flying.

                if (!enemy->inSequence()) continue;

                ex = enemy->getX();
                ey = enemy->getY();
                rot = enemy->getImageIndex();
                flip = enemy->getImageFlip();
                wingsAlt = enemy->isUprightPosition() && alt;

            }

            int8_t dx;
            const uint8_t *image = enemyImage(enemy, rot, wingsAlt, dx);

            if (image) PD::drawBitmap(ex + dx, ey, image, flip);


            // If the enemy has a captured player: drawn where the boss is drawn,
            // in formation or flying, and with the same shift, so it stays
            // centred on it. (The original drew it by the boss's flying place,
            // which drifted from the boss as the formation breathed.)

            if (enemy == captor) {

                if (capturedPlayer == CapturedPlayer::Below) {
                    PD::drawBitmap(ex + dx, ey + 17, Images::Player_Captured[rot], flip);
                }
                else if (capturedPlayer == CapturedPlayer::Above) {
                    PD::drawBitmap(ex + dx, ey - 17, Images::Player_Captured[rot], flip);
                }

            }

        }

    }



    // Render tractor beams and poofs ..

    for (uint32_t x = ENEMY_BOSS_INDEX_START; x <= ENEMY_BOSS_INDEX_END; x++) {
        
        Enemy *enemy = this->enemies.getEnemy(x);

        if (enemy->isEnabled() && enemy->isTractorEnabled()) {

            static const uint8_t pieceY[5] = { 17, 37, 53, 69, 89 };

            const uint8_t tractorImage = enemy->getTractorImage();
            const uint8_t tractorHighlight = enemy->getTractorImageHighlight();
            const bool showHighlight = (enemy->getSequenceType() == SequenceType::Tractor5);

            for (uint8_t i = 0; i <= tractorImage && i < 5; i++) {

                // A screen pixel right of the original's place: centred under the boss.
                PD::drawImage(PD::sx(enemy->getX() - 15) + 1, PD::sy(enemy->getY() + pieceY[i]), Images::Tractor[i + (showHighlight && tractorHighlight == i ? 5 : 0)]);

            }

        }

        if (enemy->getPoofIndex() > 0) {

            PD::drawBitmap(enemy->getX(), enemy->getY(), Images::Poof[enemy->getPoofIndex() - 1]);

        }

    }



    // Render any enemies that are exploding ..

    for (uint32_t x = 0; x < ENEMY_COUNT; x++) {
        
        Enemy *enemy = this->enemies.getEnemy(x);
        
        if (enemy->isExploding()) {

            const int16_t offset = enemy->getExplosionImageOffset() - 8;
            const bool formation = !enemy->inSequence();

            PD::drawBitmap((formation ? enemy->getX_Formation() : enemy->getX()) + offset, (formation ? enemy->getY_Formation() : enemy->getY()) + offset, Images::EnemyExplosion[enemy->getExplosionImageIndex()]);
            
        }

    }

}


// ----------------------------------------------------------------------------
//  The words over the play area ..
//
void PlayGameState::renderOverlays() {

    if (this->gamePaused) {

        PD::message(80, "PAUSED");
        return;

    }

    if (this->captureController.getCapturedPlayer() == CapturedPlayer::Initial) {

        PD::message(50, "FIGHTER CAPTURED", Colour::Red);
        return;

    }

    switch (this->levelStartType) {

        case LevelStartType::StartOfGame_Init:
        case LevelStartType::StartOfGame:
        
            this->renderStageDetails();
            break;

        case LevelStartType::StartNextLevel:
        
            if (this->stageType == StageType::Normal) {
                this->renderStageDetails();
            }
            else {
                this->renderChallengeStageDetails();
            }
            break;

        case LevelStartType::NewLife:
        
            if (this->counter > 30) {

                Text t;
                PD::message(80, t.add("LIVES LEFT ").add(this->player.getLives()));

            }

            break;

        case LevelStartType::EndOfGame:
        
            if (this->counter > 30) {

                Data::draw(Data::Picture::GameOver, PD::sx(11), PD::sy(58));

            }

            break;

        case LevelStartType::ChallengeResults:
        
            if (this->counter < 30) {

                Text t;
                PD::message(70, t.add("ENEMIES HIT ").add(this->challenge.getNumberOfHits()).add(" OF ").add(this->challenge.getNumberOfEnemies()));

                if (this->challenge.getScore() > 0) {

                    Text b;
                    PD::message(90, b.add("BONUS ").add(this->challenge.getScore()).add(" POINTS"), Colour::Yellow);

                }

            }

            break;

        default: break;

    }

}


// ----------------------------------------------------------------------------
//  Draw the player ..
//
void PlayGameState::renderPlayer() {  
    
    const CapturedPlayer capturedPlayer = this->captureController.getCapturedPlayer();
    const bool twin = (capturedPlayer == CapturedPlayer::Joined || capturedPlayer == CapturedPlayer::Dying);
    const int16_t px = this->player.getX();
    const int16_t py = this->player.getY();

    if (this->player.isEnabled()) {

        if (this->player.isJustHit()) {

            const bool right = (this->player.getJustHitSide() == Side::Right);
        
            PD::drawBitmap(px + (right ? 16 : 0), py, Images::Player_Red);

            if (twin) PD::drawBitmap(px + (right ? 0 : 16), py, Images::Player[0]);

        }
        else if (capturedPlayer == CapturedPlayer::Initial) {

            // Lifted towards the boss's place: with the boss's own shift, so it
            // ends centred under it.

            int8_t dx = 0;
            Enemy * const captor = this->captureController.getEnemy();
            if (captor) enemyImage(captor, 0, false, dx);

            PD::drawBitmap(px + dx, py, Images::Player_Captured[this->captureController.getImage()], this->captureController.getImageFlip());

        }
        else if (capturedPlayer != CapturedPlayer::Below) {

            PD::drawBitmap(px, py, Images::Player[0]);
            
            if (twin) PD::drawBitmap(px + 16, py, Images::Player[0]);

        }
    
    }
    else if (this->levelStartType == LevelStartType::NewLife) {
            
        PD::drawBitmap(px, py, Utils::getFrameCountHalf(32) ? Images::Player[0] : Images::Player_00_Alt);

    }
        
    if (this->player.isExploding()) {

        const bool pair = (twin || capturedPlayer == CapturedPlayer::Dead);
        const bool right = (this->player.getJustHitSide() == Side::Right);
        const int16_t offset = (pair && right) ? 16 : 0;

        PD::drawBitmap(px - this->player.getExplosionImageOffset() + offset, py - this->player.getExplosionImageOffset(), Images::PlayerExplosion[player.getExplosionImageIndex()]);


        // If exploding on the left of a twin, render the right one ..

        if (pair && this->player.getJustHitSide() == Side::Left) { 

            PD::drawBitmap(px + 16, py, Images::Player[0]);

        }

    }
    
}


// ----------------------------------------------------------------------------
//  The HUD, across the bottom: the score, the spare ships and the health.
//  The Pokitto stood it up along the right of the screen, between two pairs
//  of grey lines; here the lines run across. Drawn only when one of them
//  changes (hudWasDrawn says whether it was) ..
//
void PlayGameState::renderHUD() {

    const bool healthShown = this->levelStartType != LevelStartType::NewLife_Init && this->levelStartType != LevelStartType::NewLife_Sounds;

    HUD now;
    now.score = this->score;
    now.lives = this->player.getLives();
    now.health = healthShown ? this->player.getHealth() / 2 : 0xFF;
    now.flashOff = ((this->extraLifeCounter / 20) % 2) != 0;
    now.valid = true;

    this->hudWasDrawn = !this->hud.valid || now.score != this->hud.score || now.lives != this->hud.lives || now.health != this->hud.health || now.flashOff != this->hud.flashOff;
    if (!this->hudWasDrawn) return;

    this->hud = now;

    gfx_fillRect(0, Layout::HUD_Y, 128, 128 - Layout::HUD_Y, 0);
    gfx_fillRect(0, Layout::HUD_Y, 128, 1, Colour::DarkGrey);
    gfx_fillRect(0, Layout::HUD_Y + 1, 128, 1, Colour::LightGrey);
    gfx_fillRect(0, 126, 128, 1, Colour::LightGrey);
    gfx_fillRect(0, 127, 128, 1, Colour::DarkGrey);


    // Score ..

    PD::printDigits(Layout::HUD_Score_X, Layout::HUD_Score_Y, this->score, 8, Colour::White);


    // The spare ships: a new one flashes for a while ..

    {
        const uint8_t livesLeft = now.lives;
        const bool flashOff = now.flashOff;

        for (uint8_t i = 1; i < 4; i++) {

            if (livesLeft > i && (livesLeft > i + 1 || !flashOff)) {

                PD::drawImage(Layout::HUD_Lives_X + (i - 1) * 8, Layout::HUD_Lives_Y, Images::Life);

            }

        }

    }


    // Health: red, then yellow, then green ..
    
    if (healthShown) {

        static const uint8_t colour[] = { Colour::Red, Colour::Red, Colour::Yellow, Colour::Yellow, Colour::Yellow, Colour::Yellow, Colour::Yellow, Colour::Green, Colour::Green, Colour::Green };
        const uint8_t health = now.health;

        for (uint8_t x = 0; x < health && x < 10; x++) {
            
            gfx_fillRect(Layout::HUD_Health_X + x * 4, Layout::HUD_Health_Y, 3, Layout::HUD_Health_H, colour[x]);
            
        }

    }
    
}
    

// ----------------------------------------------------------------------------
//  The stage's number, then READY ..
//
void PlayGameState::renderStageDetails() {

    if (this->counter >= 30 && this->counter <= 89) {
            
        PD::message(80, "READY");

    }
    else if (this->counter >= 100 && this->counter <= 300) {

        Text t;
        PD::message(80, t.add("STAGE ").add(this->level + 1));

    }

}


// ----------------------------------------------------------------------------
//  CHALLENGE, over the stage's number ..
//
void PlayGameState::renderChallengeStageDetails() {

    if (this->counter > 30) {
        
        PD::message(50, "CHALLENGE", Colour::Yellow);
        this->renderStageDetails();

    }

}
