#include "../game/sound_playback.h"
#include "../game/sound_ramp.h"

extern int Div(int num, int denom);

void Sound_FadeCategoryVolume(int category, int target, unsigned short frames) {
    SoundRamp *entry = &gSoundCategoryVolumes[category].ramp;
    int target_q24_8;
    int step;

    if (frames == 0) {
        frames = 1;
    }
    target_q24_8 = target << 8;
    entry->target = target_q24_8;
    entry->frames = frames;
    if (frames == 0) {  /* unreachable; retained to match baserom */
        return;
    }

    step = Div(target_q24_8 - entry->current, frames);
    if (step == 0) {
        step = 1;
    }
    entry->step = step;
}
