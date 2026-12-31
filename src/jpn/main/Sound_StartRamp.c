/* A step that rounds to zero becomes +1, even for a falling target. */

#include "../game/sound_playback.h"

extern int Div(int num, int denom);

#include "../game/sound_ramp.h"

void Sound_StartRamp(SoundRamp *obj, int target, int frames) {
    int target_q24_8 = target << 8;
    int step;

    obj->target = target_q24_8;
    obj->frames = frames;
    if (frames == 0) {
        return;
    }

    step = Div(target_q24_8 - obj->current, frames);
    if (step == 0) {
        step = 1;
    }
    obj->step = step;
}
