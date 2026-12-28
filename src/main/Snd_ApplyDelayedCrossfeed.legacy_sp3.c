#include <nitro/types.h>
typedef struct { int x, y; } Pair;
typedef struct { u8 pad[0x18]; Pair history[24]; } State;

static inline int clamp(int v)
{
    if (v < -32768) v = -32768;
    else if (v > 32767) v = 32767;
    return v;
}

void Snd_ApplyDelayedCrossfeed(s16 *a, s16 *b, unsigned int size, void *work)
{
    State *state = work;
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
            x = a[index] + state->history[i].x;
            y = b[index] + state->history[i].y;
            a[index] = clamp(x);
            b[index] = clamp(y);
            state->history[i].x = (y + 1) >> 2;
            state->history[i].y = (x + 1) >> 2;
        }
    }
    remaining = count - offset;
    for (i = 0; i < remaining; i++) {
        index = i + offset;
        x = a[index] + state->history[i].x;
        y = b[index] + state->history[i].y;
        a[index] = clamp(x);
        b[index] = clamp(y);
    }
    for (i = 0; i < 24 - remaining; i++) {
        state->history[i].x = state->history[i + remaining].x;
        state->history[i].y = state->history[i + remaining].y;
    }
    for (i = 0; i < remaining; i++) {
        index = i + offset;
        u32 slot = i + 24 - remaining;
        state->history[slot].x = (b[index] + 1) >> 2;
        state->history[slot].y = (a[index] + 1) >> 2;
    }
}
