#include "../game/ov007_core.h"

/* Is this a frame at which the attack makes its sound? */
int Ov007_IsSoundFrame(EffectView *view) {
    const short *frames;
    int i;
    int frame;
    const Attack *attack;

    if (view->effect == 0) {
        return 0;
    }
    attack = &gOv007_Attacks[view->attack];
    frames = attack->soundFrames[view->size];
    for (i = 0;; i++) {
        frame = frames[i];
        if (frame < 0) {
            return 0;
        }
        if (view->frame == frame) {
            return 1;
        }
    }
}
