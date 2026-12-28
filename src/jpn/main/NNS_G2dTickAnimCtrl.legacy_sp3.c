#include "../game/scene2d.h"
#include "game/library_objects.h"

extern void SequenceEdgeHandle_(AnimationControl *control);
extern int Runtime_AbsoluteInt(int x);

#define SEQUENCE(control) ((G2dAnimSequence *)(control)->sequence)
#define ANIM_CALLBACK(control) ((G2dAnimCallback *)(control)->callback)

/* time and speed have 12 fraction bits; a frame lasts G2dAnimFrame.frames. */
static inline int needs_step(AnimationControl *control) {
    if (control->active &&
        control->time >= ((G2dAnimFrame *)control->frame)->frames << 12) {
        return 1;
    }
    return 0;
}

/* Whether the frame has left the part of the sequence that plays. */
static inline int at_end(AnimationControl *control) {
    G2dAnimFrame *frame = control->frame;

    if ((control->speed > 0) ^ control->backwards) {
        return frame >= SEQUENCE(control)->frames + SEQUENCE(control)->frameCount;
    }
    return frame <= SEQUENCE(control)->frames + SEQUENCE(control)->loopStartFrame - 1;
}

static inline unsigned int frame_index(AnimationControl *control) {
    return ((unsigned int)((char *)control->frame - (char *)SEQUENCE(control)->frames) << 13) >> 16;
}

static inline void run_callback(AnimationControl *control) {
    int type = ANIM_CALLBACK(control)->type;
    unsigned int frame = frame_index(control);

    switch (type) {
    case G2D_ANIM_CALLBACK_AT_FRAME:
        if (frame == ANIM_CALLBACK(control)->frame) {
            ANIM_CALLBACK(control)->func(ANIM_CALLBACK(control)->arg, frame);
        }
        break;
    case G2D_ANIM_CALLBACK_EVERY_FRAME:
        ANIM_CALLBACK(control)->func(ANIM_CALLBACK(control)->arg, frame);
        break;
    }
}

/* Lets step ticks pass. Returns 1 when at least one frame step was taken. */
int NNS_G2dTickAnimCtrl(AnimationControl *control, int step) {
    int changed = 0;

    if (control->active != 1) {
        return 0;
    }
    control->time +=
        Runtime_AbsoluteInt((int)(((long long)control->speed * step + 0x800) >> 12));
    while (needs_step(control)) {
        int end;

        changed = 1;
        control->time -= ((G2dAnimFrame *)control->frame)->frames << 12;
        if ((control->speed > 0) ^ control->backwards) {
            control->frame = (G2dAnimFrame *)control->frame + 1;
        } else {
            control->frame = (G2dAnimFrame *)control->frame - 1;
        }
        end = at_end(control);
        if (end) {
            SequenceEdgeHandle_(control);
        }
        if (ANIM_CALLBACK(control)->type) {
            run_callback(control);
        }
    }
    return changed;
}
