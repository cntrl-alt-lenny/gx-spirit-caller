#include "../game/touch.h"
#include "game/touch_panel.h"

extern void TP_RequestSamplingAsync(void);
extern int TP_WaitRawResult(TouchSample *out);
extern void TP_GetCalibratedPoint(TouchSample *result, const TouchSample *raw);

void Touch_Update(void) {
    TouchSample raw;
    TouchSample sample;
    TouchState *state = &gTouchState;

    do {
        TP_RequestSamplingAsync();
    } while (TP_WaitRawResult(&raw) != 0);
    TP_GetCalibratedPoint(&sample, &raw);
    state->released = 0;
    state->pressed = state->released;
    state->history <<= 1;
    state->rawHeld = sample.touch;
    if (sample.touch != 0) {
        switch (sample.validity) {
        case 0:
            if (state->previousX - (u16)sample.x > 2 ||
                state->previousX - (u16)sample.x < -2 ||
                state->previousX == (u16)sample.x) {
                state->previousX = state->x;
                state->x = (u16)sample.x;
            }
            if (state->previousY - (u16)sample.y > 2 ||
                state->previousY - (u16)sample.y < -2 ||
                state->previousY == (u16)sample.y) {
                state->previousY = state->y;
                state->y = (u16)sample.y;
            }
            break;
        case 1:
        case 2:
        case 3:
            return;
        }
    }
    if (state->held != sample.touch) {
        /* If either coordinate matches the last release, wait one sample. */
        if ((state->releaseX != state->x && state->releaseY != state->y) || state->pending) {
            switch (sample.touch) {
            case 0:
                state->released = 1;
                state->releaseX = state->x;
                state->releaseY = state->y;
                break;
            case 1:
                state->pressed = 1;
                state->history |= 1;
                state->startX = state->x;
                state->startY = state->y;
                break;
            }
            state->held = sample.touch;
            state->pending = 0;
        } else {
            state->pending = 1;
        }
    }
}
