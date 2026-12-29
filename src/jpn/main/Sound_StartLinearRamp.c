/* 22 ARM instructions, 0x58 bytes. Same SoundRamp (game/sound_ramp.h)
 * as Sound_StartRamp, but returns int (0 = snapped-already, 1 = ramp
 * computed) and knows about **signed** deltas — when Div rounds a
 * tiny negative delta to 0, the clamp goes to -1 rather than +1.
 *
 * The step-sign-aware clamp is what distinguishes this from
 * Sound_StartRamp's step-is-always-positive clamp: here the ramp can
 * run in either direction, and the smallest meaningful step shares
 * the sign of delta.
 *
 * The unconditional `strh r2, [r5, #0xa]` after `cmp r2, #0` is
 * mwcc's schedule: the store doesn't set flags, so the pending
 * EQ-condition from the cmp survives to the streq / moveq / ldmeqia
 * three-in-a-row early-return path.
 */

extern int Div(int num, int denom);

#include "../game/sound_ramp.h"

int Sound_StartLinearRamp(SoundRamp *obj, int target, int frames) {
    int target_q24_8 = target << 8;
    int delta, step;

    obj->target = target_q24_8;
    obj->frames = frames;
    if (frames == 0) {
        obj->current = target_q24_8;
        return 0;
    }

    delta = target_q24_8 - obj->current;
    step = Div(delta, frames);
    if (step == 0) {
        step = 1;
        if (delta < 0) step -= 2;
    }
    obj->step = step;
    return 1;
}
