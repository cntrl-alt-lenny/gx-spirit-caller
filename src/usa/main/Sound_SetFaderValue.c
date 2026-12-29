#include "../game/sound_playback.h"
#include "../game/sound.h"

/* Puts the ramp at a value, with no move left. */
void Sound_SetFaderValue(SoundRamp *ramp, int value) {
    int fixed = value << 8;

    ramp->target = fixed;
    ramp->current = fixed;
    ramp->frames = 0;
    ramp->step = 0;
}
