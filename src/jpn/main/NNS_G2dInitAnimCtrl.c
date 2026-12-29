#include "../game/cell_animation.h"
#include "../game/scene2d.h"

void NNS_G2dInitAnimCtrl(AnimationControl *self) {
    NNS_G2dInitAnimCallBackFunctor(&self->callback);
    self->frame = 0;
    self->backwards = 0;
    self->active = 1;
    self->time = 0;
    self->speed = 0x1000;
    self->mode = 0;
    self->sequence = 0;
}
