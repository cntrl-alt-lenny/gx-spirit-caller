#include "../game/cell_animation.h"
#include "../game/scene2d.h"

/* Gives the control a sequence and resets it (NNS_G2dResetAnimCtrlState). */
int NNS_G2dBindAnimCtrl(void *animation, const void *sequence) {
    ((AnimationControl *)animation)->sequence = (SpriteSequence *)sequence;
    return NNS_G2dResetAnimCtrlState((AnimationControl *)animation);
}
