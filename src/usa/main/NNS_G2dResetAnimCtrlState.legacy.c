/* NNS_G2dResetAnimCtrlState: puts the cursor at the sequence's last frame or its loop start
 * (by speed and direction), clears the time and continues with NNS_G2dTickAnimCtrl. */
#include "../game/scene2d.h"
#include "../game/library_objects.h"

#define SEQUENCE(control) ((G2dAnimSequence *)(control)->sequence)

extern int NNS_G2dTickAnimCtrl(AnimationControl *control, int step);

int NNS_G2dResetAnimCtrlState(AnimationControl *control) {
    if ((control->speed > 0) ^ control->backwards) {
        control->frame = SEQUENCE(control)->frames + SEQUENCE(control)->loopStartFrame;
    } else {
        control->frame = SEQUENCE(control)->frames + SEQUENCE(control)->frameCount - 1;
    }
    control->time = 0;
    return NNS_G2dTickAnimCtrl(control, 0);
}
