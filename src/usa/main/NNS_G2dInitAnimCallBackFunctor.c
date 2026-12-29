#include "../game/cell_animation.h"
#include "../game/scene2d.h"

void NNS_G2dInitAnimCallBackFunctor(G2dAnimCallback *callback) {
    callback->type = 0;
    callback->arg = 0;
    callback->func = 0;
    callback->frame = 0;
}
