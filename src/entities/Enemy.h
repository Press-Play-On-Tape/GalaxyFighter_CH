#pragma once

#include "../platform/CHGamePlatform.h"
#include "../utils/Enums.h"
#include "../utils/Structs.h"

// An enemy. Its place and its moves are in Q8 (src/utils/Structs.h): the
// Pokitto kept them as floats. getX() and getY() give whole pixels.

class Enemy {

    public:

        Enemy();


        // Properties ..

        int16_t getX();
        q8_t getXDelta();
        int16_t getY();
        int16_t getX_Formation();
        int16_t getY_Formation();
        int8_t getGridPosition();
        uint8_t getImageIndex();
        uint8_t getImageIndex_Raw();
        uint8_t getRepeat();
        bool isEnabled();
        bool isVisible();
        bool getEnemyHasBeenCaptured();
        uint8_t getPoofIndex();
        bool isTractorEnabled();
        uint8_t getTractorImage();
        uint8_t getTractorImageHighlight();
        uint8_t getHealth();
        CapturedPlayer getCapturedPlayer();
        EnemyType getEnemyType();
        SequenceType getSequenceType();
        const SequenceData * getSequence();


        void setX(int16_t x);
        void setY(int16_t y);
        void setX_Formation(int16_t x);
        void setY_Formation(int16_t y);
        void setGridPosition(int8_t gridPosition);
        void setEnemyType(EnemyType enemyType);
        void setImageIndex(uint8_t imageIndex);
        void setSequence(uint8_t sequenceIndex);
        void setSequence(const SequenceData * sequence);

        // An attack leaves the formation: its PosOffset steps (reappear at the
        // top, then back to the grid) are measured from the enemy's place in
        // the grid, not from where its wave first came in.
        void setOriginToFormation();
        void setRepeat(uint8_t repeat);
        void setEnabled(bool enabled);
        void setVisible(bool visible);
        void setEnemyHasBeenCaptured(bool enemyHasBeenCaptured);
        void setFlipHorizontal(bool flipHorizontal);
        void setCapturedPlayer(CapturedPlayer capturedPlayer);
        void setPoofIndex(uint32_t poofIndex);


        // Methods ..

        void updatePosition(bool alternateFrame);
        void setFormationData(const FormationData &formationData, EnemyType enemyType);
        bool inSequence();
        bool isUprightPosition();
        bool getImageFlip();
        void getImageIndexFromGrad(q8_t deltaX, q8_t deltaY);
        uint32_t getWidth();
        uint32_t getHeight();
        uint32_t getScore();
        bool inSequenceBeforeDeath();

        // Kill the enemy !

        uint32_t killEnemy();               // Returns score to add.
        bool isExploding();
        uint32_t getExplosionImageIndex();
        uint32_t getExplosionImageOffset();

    private:

        q8_t x = 0;
        q8_t y = 0;
        q8_t x_Orig = 0;
        q8_t y_Orig = 0;
        q8_t xDelta = 0;                    // Used to store the X delta from the current movement to allow us to have the bullets drop in the same direction.
        q8_t stepX = 0;                     // The current step's move each frame (the original's copy of the step, sequenceData.x and .y).
        q8_t stepY = 0;
        int16_t x_Formation = 0;
        int16_t y_Formation = 0;

        const SequenceData * sequence = nullptr;
        uint16_t sequenceCounter = 0;

        int8_t gridPosition = -1;
        EnemyType enemyType = EnemyType::Butterfly;
        SequenceType sequenceType = SequenceType::Normal;
        uint8_t imageIndex = 0;
        uint8_t repeat = 0;
        uint8_t health = 0;

        bool enabled = false;                  // Is the enemy active in the level?
        bool visible = false;                  // Is the enemy visible?  This will be set to false for enemies starting out of the screen at start of level but will remain true once they become visible.
        bool moveToGrid = false;               // Is the enemy currently executing a moveToGrid sequence?  If so, on the last step, make sure that the enemy is alligned exactly with grid.
        bool rotateToUpright = false;          // Is the enemy currently being rotated to the upright position?
        int8_t rotateFactor = 0;               // If the enemy is currently being rotated, which way? +ve anti-clockwise.
        bool flipHorizontal = false;           // Flip the current sequence horizontally?
        bool attacking = false;                // On an attack from the formation (setOriginToFormation)
        uint8_t explosionCounter = 0;          // Explosion counter - 0 not exploding, 1-3, 4-6, 7-9, 10-12, 13-15 are graphics indexes 0 - 4.
        bool wrapHorizontally = false;         // Wrap around screen when we get to - 20 or 200

        uint8_t poofIndex = 0;
        CapturedPlayer capturedPlayer = CapturedPlayer::None;
        bool enemyHasBeenCaptured = false;
        bool wasInSequence = false;

        bool tractorEnabled = false;
        uint8_t tractor = 0;
        uint8_t tractorHighlight = 0;

};
