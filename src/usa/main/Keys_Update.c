#include "../game/touch.h"
#include "../game/scene2d.h"

#define REG_KEYS (*(volatile u16 *)0x04000130)
#define EXTRA_KEYS (*(u16 *)0x027fffa8)
#define KEY_MASK 0x2fff

static inline u16 ReadKeys(void) {
    return ((REG_KEYS | EXTRA_KEYS) ^ KEY_MASK) & KEY_MASK;
}

static inline int DetectFold(void) {
    return (EXTRA_KEYS & 0x8000) >> 15;
}

void Keys_Update(void) {
    u16 current, previous;
    SharedState *state = &gSharedState;

    gKeys.previous = gKeys.held;
    gKeys.held = ReadKeys();
    if (DetectFold()) {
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
    if (state->keys.repeatFrames >= 20) {
        state->keys.repeatFrames -= 6;
        state->keys.repeated |= current;
    }
    state->keys.fastFrames++;
    if (state->keys.fastFrames >= state->keys.fastDelay) {
        state->keys.fastFrames -= state->keys.fastInterval;
        state->keys.repeatedFast |= state->keys.held;
    }
}
