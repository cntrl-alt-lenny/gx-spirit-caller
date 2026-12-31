/* A step that rounds to zero becomes +1, even for a falling target. */

extern int Div(int num, int denom);

#include "../game/sound.h"

void Sound_FadeStreamPan(SoundStreamPlayer *outer, int target, unsigned short frames) {
    int target_q24_8;
    int step;

    if (outer == 0) {
        return;
    }

    target_q24_8 = target << 8;
    outer->pan.target = target_q24_8;
    outer->pan.frames = frames;
    if (frames == 0) {
        return;
    }

    step = Div(target_q24_8 - outer->pan.current, frames);
    if (step == 0) {
        step = 1;
    }
    outer->pan.step = step;
}
