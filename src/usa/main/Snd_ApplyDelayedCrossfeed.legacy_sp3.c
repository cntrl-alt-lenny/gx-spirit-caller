#include <nitro/types.h>
#include "../game/capture_history.h"

static inline int clamp(int v)
{
    if (v < -32768) {
        v = -32768;
    } else if (v > 32767) {
        v = 32767;
    }
    return v;
}

void Snd_ApplyDelayedCrossfeed(s16 *a, s16 *b, unsigned int size, void *work)
{
    CaptureEffectState *state = work;
    u32 count = size >> 1;
    int i;
    int x;
    u32 remaining;
    int index;
    int y;
    u32 offset;

    for (offset = 0; count > offset + 24; offset += 24) {
        for (i = 0; i < 24; i++) {
            index = i + offset;
            x = a[index] + state->history[i].left;
            y = b[index] + state->history[i].right;
            a[index] = clamp(x);
            b[index] = clamp(y);
            state->history[i].left = (y + 1) >> 2;
            state->history[i].right = (x + 1) >> 2;
        }
    }
    remaining = count - offset;
    for (i = 0; i < remaining; i++) {
        index = i + offset;
        x = a[index] + state->history[i].left;
        y = b[index] + state->history[i].right;
        a[index] = clamp(x);
        b[index] = clamp(y);
    }
    for (i = 0; i < 24 - remaining; i++) {
        state->history[i].left = state->history[i + remaining].left;
        state->history[i].right = state->history[i + remaining].right;
    }
    for (i = 0; i < remaining; i++) {
        index = i + offset;
        u32 slot = i + 24 - remaining;
        state->history[slot].left = (b[index] + 1) >> 2;
        state->history[slot].right = (a[index] + 1) >> 2;
    }
}
