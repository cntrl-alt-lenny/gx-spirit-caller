#include "../game/scene2d.h"
#include "game/library_objects.h"

extern int NNS_G2dResetAnimCtrlState(AnimationControl *o);

#define SEQUENCE(control) ((G2dAnimSequence *)(control)->sequence)
#define ANIM_CALLBACK(control) ((G2dAnimCallback *)(control)->callback)

/* How a sequence plays; any other value: once, in one direction. */
#define PLAY_LOOP 2
#define PLAY_THERE_AND_BACK 3
#define PLAY_THERE_AND_BACK_LOOP 4

/* The mode set in the control goes before that of the sequence. */
static inline int play_mode(AnimationControl *control) {
    return control->mode ? control->mode : SEQUENCE(control)->playMode;
}

/* Calls the callback for the end, then stops the animation or starts it again. */
static inline void end_sequence(AnimationControl *control) {
    int mode;

    if (ANIM_CALLBACK(control)->type == G2D_ANIM_CALLBACK_AT_END) {
        ANIM_CALLBACK(control)->func(ANIM_CALLBACK(control)->arg, control->time);
    }
    mode = play_mode(control);
    if (mode != PLAY_LOOP && mode != PLAY_THERE_AND_BACK_LOOP) {
        control->active = 0;
    } else {
        NNS_G2dResetAnimCtrlState(control);
    }
}

/* The frame has left the part of the sequence that plays: turns round or ends the sequence, then
 * brings the frame back between the first and the last one. */
void SequenceEdgeHandle_(AnimationControl *control) {
    switch (play_mode(control)) {
    case PLAY_THERE_AND_BACK:
    case PLAY_THERE_AND_BACK_LOOP:
        control->backwards ^= 1;
        if ((G2dAnimFrame *)control->frame <=
            SEQUENCE(control)->frames + SEQUENCE(control)->loopStartFrame - 1) {
            end_sequence(control);
        }
        break;
    default:
        end_sequence(control);
    }
    {
        G2dAnimSequence *sequence = SEQUENCE(control);
        G2dAnimFrame *frame = control->frame;
        G2dAnimFrame *last = sequence->frames + sequence->frameCount - 1;

        if (frame > last) {
            control->frame = last;
        } else if (frame < sequence->frames) {
            control->frame = sequence->frames;
        }
    }
}
