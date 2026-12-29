#include "../game/sound_ramp.h"

/* Set the current and target track volumes and clear the fade. */
void Sound_InitTrackFade(SoundShortRamp *fade, int value) {
    fade->target = value << 8;
    fade->current = fade->target;   /* copy the truncated halfword */
    fade->frames = 0;
    fade->step = 0;
}
