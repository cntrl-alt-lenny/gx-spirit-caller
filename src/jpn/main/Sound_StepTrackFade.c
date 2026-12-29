#include "../game/sound_playback.h"
#include "../game/sound_ramp.h"

int Sound_StepTrackFade(SoundShortRamp *a) {
    int cur = a->current;
    int tgt = a->target;
    int step;

    if ((cur >> 8) != (tgt >> 8) || a->frames != 0) {
        a->frames--;
        if (a->frames <= 0) {
            a->frames = 0;
            a->current = tgt;
        } else {
            step = a->step;
            cur += step;
            if ((step >= 0 && cur > tgt) || (step < 0 && cur < tgt)) {
                cur = tgt;
            }
            a->current = cur;
        }
        return 1;
    }
    return 0;
}
