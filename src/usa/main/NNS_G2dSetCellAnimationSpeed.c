#include "../game/scene2d.h"

void NNS_G2dSetCellAnimationSpeed(void *animation, int speed) {
    ((AnimationControl *)animation)->speed = speed;
}
