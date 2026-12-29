#include "../game/cell_animation.h"
#include "../game/scene2d.h"

unsigned int NNS_G2dGetAnimCtrlCurrentFrame(AnimationControl *control) {
    int diff = (char *)control->frame - (char *)control->sequence->frames;
    return ((unsigned int)diff << 13) >> 16;
}
