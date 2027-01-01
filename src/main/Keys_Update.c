#include "game/touch.h"
#include "game/hw_registers.h"
#include "game/scene2d.h"
#include "game/shared_work.h"

#define KEY_MASK 0x2fff

enum { REPEAT_DELAY = 20, REPEAT_INTERVAL = 6 };    /* frames */

static inline u16 ReadKeys(void) {
    return ((REG_KEYINPUT | SHARED_KEYS) ^ KEY_MASK) & KEY_MASK;
}

static inline int isLidClosed(void) {
    return (SHARED_KEYS & SHARED_KEYS_LID) >> 15;
}

/* gKeys is gSharedState.keys; the original uses both addresses. */
void Keys_Update(void) {
    u16 current, previous;
    SharedState *state = &gSharedState;

    gKeys.previous = gKeys.held;
    gKeys.held = ReadKeys();
    if (isLidClosed()) {
        state->keys.held = 0;
    }
    current = state->keys.held;
    previous = state->keys.previous;
    state->keys.pressed = current & (current ^ previous);
    state->keys.repeated = state->keys.pressed;
    state->keys.repeatedFast = state->keys.pressed;
    if (current != previous) {
        state->keys.repeatFrames = 0;
        state->keys.fastFrames = 0;
        return;
    }
    state->keys.repeatFrames++;
    if (state->keys.repeatFrames >= REPEAT_DELAY) {
        state->keys.repeatFrames -= REPEAT_INTERVAL;
        state->keys.repeated |= current;
    }
    state->keys.fastFrames++;
    if (state->keys.fastFrames >= state->keys.fastDelay) {
        state->keys.fastFrames -= state->keys.fastInterval;
        state->keys.repeatedFast |= state->keys.held;
    }
}
