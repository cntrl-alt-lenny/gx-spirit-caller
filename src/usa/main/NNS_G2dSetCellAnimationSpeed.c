#include "../game/scene2d.h"

void NNS_G2dSetCellAnimationSpeed(CellAnimation *animation, int speed) {
    animation->control.speed = speed;
}
