/* If the quotient is zero, use -1 for a negative delta and +1 for a zero or positive delta. */

#include "../game/sound_playback.h"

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
        if (delta < 0) {
            step -= 2;
        }
    }
    obj->step = step;
    return 1;
}
