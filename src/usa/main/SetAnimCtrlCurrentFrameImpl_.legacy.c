#include "../game/cell_animation.h"
#include "../game/scene2d.h"

int SetAnimCtrlCurrentFrameImpl_(AnimationControl *p, unsigned int idx) {
    SpriteSequence *inner = p->sequence;
    if (idx < inner->frameCount) {
        p->frame = &inner->frames[idx];
        return 1;
    }
    return 0;
}
