#pragma once

#include "../platform/CHGamePlatform.h"
#include "../utils/Constants.h"
#include "../utils/Enums.h"
#include "../utils/Structs.h"

// An enemy's bullet. Its x and the drift it takes from the enemy that fired it
// are in Q8 (src/utils/Structs.h); the Pokitto kept them as floats.

class EnemyBullet {

    public:

        EnemyBullet();

        
        // Properties ..
        
        int16_t getX();                     // in pixels
        q8_t getXDelta();
        uint8_t getY();
        bool isEnabled();
        BulletType getBulletType();

        void setX(int16_t x);               // in pixels
        void setXDelta(q8_t xDelta);
        void setY(uint8_t y);
        void setEnabled(bool enabled);
        void setBulletType(BulletType bulletType);

        void move();                        // by its drift

    private:

        q8_t x = 0;
        q8_t xDelta = 0;
        uint8_t y = 0;

        bool enabled = false;
        BulletType bulletType = BulletType::Small;
        
};
