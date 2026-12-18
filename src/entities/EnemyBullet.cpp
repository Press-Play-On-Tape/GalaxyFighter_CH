#include "EnemyBullet.h"

#include "../utils/Constants.h"
#include "../utils/Structs.h"
#include "../utils/Enums.h"

EnemyBullet::EnemyBullet() {} 
    
int16_t EnemyBullet::getX() {

    return Pixels(this->x);

}

q8_t EnemyBullet::getXDelta() {

    return this->xDelta;

}

uint8_t EnemyBullet::getY() {

    return this->y;

}

BulletType EnemyBullet::getBulletType() {

    return this->bulletType;

}

bool EnemyBullet::isEnabled() {

    return this->enabled;

}

void EnemyBullet::setX(int16_t x) {

    this->x = Q8(x);

}

void EnemyBullet::setXDelta(q8_t xDelta) {

    this->xDelta = xDelta;

}

void EnemyBullet::setY(uint8_t y) {

    this->y = y;

}

void EnemyBullet::setEnabled(bool enabled) {

    this->enabled = enabled;

}

void EnemyBullet::setBulletType(BulletType bulletType) {

    this->bulletType = bulletType;

}

void EnemyBullet::move() {

    this->x = this->x + this->xDelta;

}
