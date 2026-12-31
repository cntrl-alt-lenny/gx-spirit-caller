#include "../game/sound_playback.h"
#include "../game/sound.h"

extern int Div(int num, int denom);

/* Sound_StartLinearRamp for a ramp of short values: moves it to target over some frames. Returns 0
 * if it is there at once. The difference is taken from all 32 bits of the target, before the member
 * cuts it to 16. */
int Sound_StartShortRamp(SoundShortRamp *ramp, int target, unsigned short frames) {
    int target_q8_8 = target << 8;
    int delta, step;

    ramp->target = (short)target_q8_8;
    ramp->frames = frames;
    if (frames == 0) {
        ramp->current = (short)target_q8_8;
        return 0;
    }

    delta = target_q8_8 - ramp->current;
    step = Div(delta, frames);
    if (step == 0) {
        step = 1;
        if (delta < 0) {
            step -= 2;
        }
    }
    ramp->step = (short)step;
    return 1;
}
