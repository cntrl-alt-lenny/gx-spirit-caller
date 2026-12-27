#include "../game/touch.h"

typedef struct {
    short x, y;
    u16 touch, status;
} Sample;

extern void TP_RequestSamplingAsync(void);
extern int TP_WaitRawResult(Sample *out);
extern void TP_GetCalibratedPoint(Sample *dst, const Sample *src);

void Touch_Update(void) {
    Sample raw;
    Sample sample;
    TouchState *state = &data_02103c94;

    do {
        TP_RequestSamplingAsync();
    } while (TP_WaitRawResult(&raw) != 0);
    TP_GetCalibratedPoint(&sample, &raw);
    state->released = 0;
    state->pressed = state->released;
    state->history <<= 1;
    state->rawHeld = sample.touch;
    if (sample.touch != 0) {
        switch (sample.status) {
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
