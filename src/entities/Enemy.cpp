#include "Enemy.h"

#include "../utils/Constants.h"
#include "../utils/Utils.h"
#include "../data/Formations.h"

Enemy::Enemy() { }

int16_t Enemy::getX() {

    return Pixels(this->x);

}

q8_t Enemy::getXDelta() {

    constexpr q8_t limit = 320;             // 1.25 pixels a frame

    if (this->xDelta > limit)   return this->flipHorizontal ? -limit : limit;
    if (this->xDelta < -limit)  return this->flipHorizontal ? limit : -limit;

    return this->flipHorizontal ? -this->xDelta : this->xDelta;

}

int16_t Enemy::getY() {

    return Pixels(this->y);

}

int16_t Enemy::getX_Formation() {

    return this->x_Formation;

}

int16_t Enemy::getY_Formation() {

    return this->y_Formation;

}

int8_t Enemy::getGridPosition() {

    return this->gridPosition;

}

EnemyType Enemy::getEnemyType() {

    if (this->enemyType == EnemyType::Player && this->poofIndex >= 4) {
        return EnemyType::Cyan;
    }

    return this->enemyType;

}

uint8_t Enemy::getImageIndex() {

    if (this->imageIndex <= 12) {
        return this->imageIndex;
    }
    else {
        return 24 - this->imageIndex;
    }

}

uint8_t Enemy::getImageIndex_Raw() {

    return this->imageIndex;

}

SequenceType Enemy::getSequenceType() {

    return this->sequenceType;

}

bool Enemy::getImageFlip() {

    if (!flipHorizontal) {
        return (this->imageIndex > 12);
    }
    else {
        return (this->imageIndex <= 12);
    }

}

uint8_t Enemy::getRepeat() {

    return this->repeat;

}

uint32_t Enemy::getWidth() {

    return 14; //TODO: Fix widths / heights

}

uint32_t Enemy::getHeight() {

    return 14;

}

uint8_t Enemy::getPoofIndex() {

    return this->poofIndex;

}

bool Enemy::isEnabled() {

    return this->enabled;

}

bool Enemy::isVisible() {

    return this->visible && (this->explosionCounter < 5);

}

bool Enemy::isTractorEnabled() {

    return this->tractorEnabled;

}

bool Enemy::getEnemyHasBeenCaptured() {

    return this->enemyHasBeenCaptured;

}

uint8_t Enemy::getTractorImage() {

    return this->tractor;

}

uint8_t Enemy::getTractorImageHighlight() {

    return this->tractorHighlight;

}

CapturedPlayer Enemy::getCapturedPlayer() {

    return this->capturedPlayer;

}

const SequenceData * Enemy::getSequence() {

    return this->sequence;

}

uint8_t Enemy::getHealth() {

    return this->health;

}

void Enemy::setX(int16_t x) {

    this->x = Q8(x);
    this->x_Orig = this->x;

}

void Enemy::setY(int16_t y) {

    this->y = Q8(y);
    this->y_Orig = this->y;

}

void Enemy::setX_Formation(int16_t x) {

    this->x_Formation = x;

}

void Enemy::setY_Formation(int16_t y) {

    this->y_Formation = y;

}

void Enemy::setGridPosition(int8_t gridPosition) {

    this->gridPosition = gridPosition;

}

void Enemy::setEnemyHasBeenCaptured(bool enemyHasBeenCaptured) {

    this->enemyHasBeenCaptured = enemyHasBeenCaptured;

}

void Enemy::setEnemyType(EnemyType enemyType) {

    //                          Butterfly  Butterfly_Boss, Bee  Purple, Cyan  Scorpion, Midori, Galaxian, Tonbo, Momiji, Enterprise, Player
    static const uint8_t health[] = { 1,   2,              1,   2,      2,    1,        1,      1,        1,     1,       1,         1 };

    // (The challenge formations' PlaceHolder, kept off the top of the screen,
    // is past the table's end: the original read whatever came after it.)

    this->health = enemyType < EnemyType::Count ? health[static_cast<uint8_t>(enemyType)] : 1;
    this->enemyType = enemyType;

}

void Enemy::setImageIndex(uint8_t imageIndex) {

    this->imageIndex = imageIndex;

}

void Enemy::setSequence(uint8_t sequenceIndex) {

    this->setSequence(Formations::sequences[sequenceIndex]);

}

void Enemy::setSequence(const SequenceData * sequence) {

    this->sequence = sequence;
    this->sequenceCounter = 0;
    this->attacking = false;                // setOriginToFormation() follows for an attack
    this->repeat = 0;
    this->poofIndex = 0;
    this->enemyHasBeenCaptured = false;
    this->wasInSequence = false;

    if (sequence != nullptr) {
        this->visible = true;
        this->explosionCounter = 0;
    }

}

void Enemy::setOriginToFormation() {

    // (The original measured them from where the wave came in, so an enemy
    // that had flown in from below the screen came back on low down, from
    // the side, instead of at the top.)

    this->x_Orig = Q8(this->x_Formation);
    this->y_Orig = Q8(this->y_Formation);
    this->attacking = true;

}

void Enemy::setRepeat(uint8_t repeat) {

    this->repeat = repeat;

}

void Enemy::setPoofIndex(uint32_t poofIndex) {

    this->poofIndex = poofIndex;

}

void Enemy::setFormationData(const FormationData &formationData, EnemyType enemyType) {

    const int16_t x = formationData.x();
    const int16_t y = formationData.y();

    this->gridPosition = formationData.gridPosition();
    this->setEnemyType(enemyType);
    this->x = Q8(x);
    this->y = Q8(y);
    this->x_Orig = this->x;
    this->y_Orig = this->y;


    if (x <= -20 || x >= SCREEN_WIDTH || y <= -20 || y >= SCREEN_HEIGHT) {

        this->visible = false;

    }
    else {

        this->visible = true;

    }

}

void Enemy::setEnabled(bool enabled) {

    this->enabled = enabled;

    if (!enabled) {

        this->enemyHasBeenCaptured = false;

    }

}

void Enemy::setVisible(bool visible) {

    this->visible = visible;

}

void Enemy::setCapturedPlayer(CapturedPlayer capturedPlayer) {

    this->capturedPlayer = capturedPlayer;

}

void Enemy::setFlipHorizontal(bool flipHorizontal) {

    this->flipHorizontal = flipHorizontal;

}


bool Enemy::inSequence() {

    return (this->sequence != nullptr);

}

bool Enemy::isUprightPosition() {

    return (this->imageIndex % 6 == 0);

}

bool Enemy::isExploding() {

    return (this->explosionCounter > 0);

}

uint32_t Enemy::getExplosionImageIndex() {

    return (this->explosionCounter - 1) / 3;

}

uint32_t Enemy::getExplosionImageOffset() {

    static const uint8_t offsets[] = { 10, 8, 6, 0, 0 };

    return offsets[(this->explosionCounter - 1) / 3];

}

uint32_t Enemy::killEnemy() {

    if (this->explosionCounter == 0) this->explosionCounter = 1;
    if (this->enemyType == EnemyType::Cyan) this->enemyType = EnemyType::Purple;

    if (this->health > 0) this->health--;

    return this->getScore();

}

void Enemy::updatePosition(bool alternateFrame) {

    if (this->explosionCounter > 0) {

        this->explosionCounter++;

        if (this->health > 0 && this->explosionCounter == 5) {

            this->explosionCounter = 0;

        }

        if (this->explosionCounter == 16) {

            this->enabled = false;
            this->explosionCounter = 0;
            this->tractorEnabled = false;
            this->tractor = 0;
            this->capturedPlayer = CapturedPlayer::None;
            this->wasInSequence = !(this->sequence == nullptr);
            this->sequence = nullptr;
            this->enemyHasBeenCaptured = false;

        }

        return;

    }

    if (this->sequence != nullptr) {

        if (this->repeat > 0) {

            if (this->rotateToUpright) {

                if (alternateFrame) {

                    this->repeat--;
                    this->imageIndex = this->imageIndex + this->rotateFactor;
                    if (this->imageIndex == 24) this->imageIndex = 0;

                }

            }
            else {

                this->repeat--;

            }

        }
        else {

            const SequenceData &step = this->sequence[this->sequenceCounter];

            this->wrapHorizontally = false;
            this->moveToGrid = false;
            this->rotateToUpright = false;
            this->stepX = step.x();
            this->stepY = step.y();
            this->xDelta = this->stepX;
            this->sequenceCounter++;
            this->sequenceType = step.patternType;

            switch (step.patternType) {

                case SequenceType::Normal:

                    imageIndex = step.imageIndex;
                    this->repeat = step.repeat;

                    break;

                case SequenceType::PosAbsolute:

                    imageIndex = step.imageIndex;

                    if (!flipHorizontal) {
                        this->x = this->stepX;
                        this->y = this->stepY;
                    }
                    else {
                        this->x = Q8(SCREEN_WIDTH_HALF) - this->stepX;
                        this->y = this->stepY;
                    }

                    this->stepX = 0;
                    this->stepY = 0;

                    return;

                case SequenceType::PosRelative:

                    imageIndex = step.imageIndex;

                    if (!flipHorizontal) {
                        this->x = this->x + this->stepX;
                        this->y = this->y + this->stepY;
                    }
                    else {
                        this->x = this->x - this->stepX;
                        this->y = this->y - this->stepY;
                    }

                    this->stepX = 0;
                    this->stepY = 0;

                    return;

                case SequenceType::PosOffset:

                    imageIndex = step.imageIndex;

                    this->x = this->x_Orig + this->stepX;
                    this->y = this->y_Orig + this->stepY;

                    // An attacker comes back in from above the top: the grid's
                    // lower rows, less the step's offset, are still on screen.

                    if (this->attacking && this->y > Q8(-(int16_t)this->getHeight())) {
                        this->y = Q8(-(int16_t)this->getHeight());
                    }

                    this->stepX = 0;
                    this->stepY = 0;

                    return;

                case SequenceType::RotateToUpright:

                    this->rotateToUpright = true;

                    if (this->imageIndex > 12) {
                        this->repeat = 24 - imageIndex;
                        this->rotateFactor = 1;
                    }
                    else {
                        this->repeat = imageIndex;
                        this->rotateFactor = -1;
                    }

                    return;

                case SequenceType::MoveToGridPos:
                    {
                        imageIndex = step.imageIndex;

                        const q8_t deltaX = this->x - Q8(this->x_Formation);
                        const q8_t deltaY = this->y - Q8(this->y_Formation);


                        // The step's x and y are the speeds: the move takes |delta| / (speed + 1) frames.

                        uint32_t incX = Utils::absT(deltaX) / (uint32_t)(this->stepX + 256);
                        uint32_t incY = Utils::absT(deltaY) / (uint32_t)(this->stepY + 256);
                        uint32_t steps = (incX > incY ? incX : incY);

                        this->repeat = (steps > 255 ? 255 : steps);
                        this->moveToGrid = true;
                        this->xDelta = deltaX;


                        // Work out which image to use ..

                        getImageIndexFromGrad(deltaX, deltaY);

                        if (this->repeat == 0) {

                            this->stepX = 0;            // (snapped to the grid below)
                            this->stepY = 0;

                        }
                        else if (!flipHorizontal) {

                            this->stepX = -(deltaX / this->repeat);
                            this->stepY = -(deltaY / this->repeat);

                        }
                        else {

                            this->stepX = (deltaX / this->repeat);
                            this->stepY = -(deltaY / this->repeat);

                        }

                    }

                    break;

                case SequenceType::WrapHorizontally:

                    imageIndex = step.imageIndex;
                    this->repeat = step.repeat;
                    this->wrapHorizontally = true;

                    break;

                case SequenceType::Disable:

                    this->enabled = false;

                    break;

                case SequenceType::Tractor0:

                    this->tractorEnabled = false;

                    if (this->capturedPlayer == CapturedPlayer::Initial && this->enemyHasBeenCaptured) {

                        this->capturedPlayer = CapturedPlayer::Below;

                    }

                    break;

                case SequenceType::Tractor1: case SequenceType::Tractor2: case SequenceType::Tractor3: case SequenceType::Tractor4: case SequenceType::Tractor5:

                    if (this->capturedPlayer != CapturedPlayer::Joined) {

                        this->tractor = static_cast<uint8_t>(step.patternType) - static_cast<uint8_t>(SequenceType::Tractor1);
                        this->tractorHighlight = 5;
                        this->repeat = step.repeat;
                        this->tractorEnabled = true;

                    }

                    break;

                case SequenceType::MoveCapturedAbove:

                    if (this->capturedPlayer == CapturedPlayer::Below) {

                        this->capturedPlayer = CapturedPlayer::Above;

                    }
                    else {

                        this->poofIndex = 0;
                        this->sequenceCounter = 0;
                        this->wasInSequence = !(this->sequence == nullptr);
                        this->sequence = nullptr;
                        this->imageIndex = 0;
                        this->xDelta = 0;

                    }

                    break;

                case SequenceType::TransformToBOSS_00:

                    this->poofIndex = 0;
                    break;

                case SequenceType::TransformToBOSS_01: case SequenceType::TransformToBOSS_02: case SequenceType::TransformToBOSS_03: case SequenceType::TransformToBOSS_04:
                case SequenceType::TransformToBOSS_05: case SequenceType::TransformToBOSS_06: case SequenceType::TransformToBOSS_07:

                    this->poofIndex = static_cast<uint8_t>(step.patternType) - static_cast<uint8_t>(SequenceType::TransformToBOSS_00);
                    this->repeat = step.repeat;
                    break;

                case SequenceType::TransformToBOSS_Cyan:

                    this->poofIndex = 0;
                    this->setEnemyType(EnemyType::Cyan);
                    this->setEnabled(true);
                    this->sequenceCounter = 0;
                    this->wasInSequence = !(this->sequence == nullptr);
                    this->sequence = nullptr;
                    this->imageIndex = 0;
                    this->xDelta = 0;
                    break;

                case SequenceType::End:

                    this->sequenceCounter = 0;
                    this->wasInSequence = !(this->sequence == nullptr);
                    this->sequence = nullptr;
                    this->imageIndex = 0;
                    this->xDelta = 0;

                    break;

            }

        }


        // Update the tractor beam highlight ..

        if (this->sequenceType == SequenceType::Tractor5 && repeat % 5 == 0) {

            if (this->tractorHighlight > 0) {
                this->tractorHighlight--;
            }
            else {
                this->tractorHighlight = 4;
            }

        }


        // if this is the last step of a 'moveToGrid' sequence then make sure the enemy is snapped to the grid ..

        if (this->repeat == 0 && this->moveToGrid) {

            this->x = Q8(this->x_Formation);
            this->y = Q8(this->y_Formation);

        }
        else {


            // Otherwise just move the enemy ..

            if (!flipHorizontal) {

                this->x = this->x + this->stepX;
                this->y = this->y + this->stepY;

            }
            else {

                this->x = this->x - this->stepX;
                this->y = this->y + this->stepY;

            }


            // Have we wrapped horizontally?

            if (this->wrapHorizontally) {

                if (this->x < Q8(-20)) {

                    this->x = Q8(200);
                    this->wrapHorizontally = false;

                }
                else if (this->x > Q8(200)) {

                    this->x = Q8(-20);
                    this->wrapHorizontally = false;

                }

            }

        }

    }

}


// The image facing along a move of (deltaX, deltaY): one of 24, every 15
// degrees. The original divided and compared with the tangents of 7.5, 22.5 ..
// 82.5 degrees; here both sides are multiplied out, in whole numbers.

void Enemy::getImageIndexFromGrad(q8_t deltaX, q8_t deltaY) {

    //                                 0 --------- 1 ------ 2 ------ 3 ------ 4 ------ 5 ------ 6 ------ 7 ------ 8 ------ 9 ------ 10 ----- 11 ----- 12 -----
    static const int32_t grads[] =   { -99999990, -75958,  -24142,  -13032,  -7673,   -4142,   -1317,   1317,    4142,    7673,    13032,   24142,   75957 };   // x 10,000
    static const uint8_t grads_Positive[] = { 18,  19,      20,      21,      22,      23,      0,       1,       2,       3,       4,       5,       6      };
    static const uint8_t grads_Negative[] = { 6,   7,       8,       9,       10,      11,      12,      13,      14,      15,      16,      17,      18     };

    const uint8_t *images = (deltaY >= 0 ? grads_Positive : grads_Negative);

    for (uint32_t i = 13; i > 0; i--) {

        // Is deltaX / deltaY more than grads[i - 1]? (Straight across, deltaY = 0, it is
        // infinite: more than all of them to the right, less to the left.)

        bool above;
        const int64_t lhs = (int64_t)deltaX * 10000;
        const int64_t rhs = (int64_t)grads[i - 1] * deltaY;

        if (deltaY > 0)         above = lhs > rhs;
        else if (deltaY < 0)    above = lhs < rhs;
        else                    above = deltaX > 0;

        if (above) {

            this->imageIndex = images[!flipHorizontal ? i - 1 : 13 - i];
            break;

        }

    }

}


// The points for shooting this enemy: more when it is diving at you (in a
// sequence) than sitting in the formation.
//
// (The original's table had seven entries for twelve enemy types, so from the
// Bee on each type took the next one's points, and those from the Galaxian on
// read past its end; and it gave the lower points to divers. Here each type
// has its own, as the table's comment names them.)

uint32_t Enemy::getScore() {

    //                                 Butterfly  Butterfly_Boss  Bee  Purple  Cyan  Scorpion  Midori  Galaxian  Tonbo  Momiji  Enterprise  Player
    static const uint16_t inFormation[] = { 80,   80,             50,  150,    150,  160,      160,    160,      100,   100,    100,        160 };
    static const uint16_t inSequence[] =  { 160,  160,            100, 400,    400,  160,      160,    160,      100,   100,    100,        160 };

    const uint8_t type = static_cast<uint8_t>(this->enemyType);

    if (type >= static_cast<uint8_t>(EnemyType::Count)) return 0;

    return (this->sequence != nullptr ? inSequence[type] : inFormation[type]);

}

bool Enemy::inSequenceBeforeDeath() {

    bool wasInSequence = this->wasInSequence;
    this->wasInSequence = false;

    return wasInSequence;

}
