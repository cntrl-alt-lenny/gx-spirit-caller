#include "../game/scene2d.h"
extern int SetAnimCtrlCurrentFrameImpl_(AnimationControl *p, unsigned int idx);

int NNS_G2dSetAnimCtrlCurrentFrame(AnimationControl *controller, int frame) {
    int r = SetAnimCtrlCurrentFrameImpl_(controller, frame);
    if (r != 0) {
        controller->time = 0;
    }
    return r;
}
