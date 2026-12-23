/* Disassembly (build/eur/asm/_dsd_gap@main_8.s):
 *
 * The step-sign-aware clamp is what distinguishes this from
 * func_0203c594's step-is-always-positive clamp: here the ramp can
 * run in either direction, and the smallest meaningful step shares
 * the sign of delta.
 *
 * The unconditional `strh r2, [r5, #0xa]` after `cmp r2, #0` is
 * mwcc's schedule: the store doesn't set flags, so the pending
 * EQ-condition from the cmp survives to the streq / moveq / ldmeqia
 * three-in-a-row early-return path.
 */

extern int Div(int num, int denom);

typedef struct {
    int current;
    int target;
    unsigned short step_incr;
    unsigned short frames_left;
    int _reserved;
} anim_linear_t;

int func_020386a4(anim_linear_t *obj, int target, unsigned short frames) {
    int target_q24_8 = target << 8;
    int delta, step;

    obj->target = target_q24_8;
    obj->frames_left = frames;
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
    obj->step_incr = step;
    return 1;
}
