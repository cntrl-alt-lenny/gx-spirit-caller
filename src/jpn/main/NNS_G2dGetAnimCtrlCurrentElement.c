#include "../game/cell_animation.h"
#include "../game/scene2d.h"

G2dAnimElement *NNS_G2dGetAnimCtrlCurrentElement(AnimationControl *control) {
    return control->frame->content;
}
