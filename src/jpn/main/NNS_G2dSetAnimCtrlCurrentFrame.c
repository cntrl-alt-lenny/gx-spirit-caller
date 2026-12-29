#include "../game/cell_animation.h"
#include "../game/scene2d.h"

int NNS_G2dSetAnimCtrlCurrentFrame(AnimationControl *controller, int frame) {
    int r = SetAnimCtrlCurrentFrameImpl_(controller, frame);
    if (r != 0) {
        controller->time = 0;
    }
    return r;
}
