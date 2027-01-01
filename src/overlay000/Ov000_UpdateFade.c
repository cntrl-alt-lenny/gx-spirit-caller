#include "game/ov000_story.h"

/* One frame of the fade. */
void Ov000_UpdateFade(void) {
    Fade *fade = &gOv000_Fade;
    int left = fade->left;
    int amount;
    int full;
    int brightness;
    u32 step;

    if (left == 0) {
        return;
    }

    amount = (fade->out == 0) ? left : (255 - left);
    full = (fade->white == 0) ? -1 : 1;
    full = full << 4;
    brightness = (amount * full) / 255;
    step = fade->step;

    Ov000_AddBrightPlanes(SCREEN_MAIN, PLANES_AND_BACKDROP);
    Ov000_AddBrightPlanes(SCREEN_SUB, PLANES_AND_BACKDROP);
    Ov000_SetBrightness(SCREEN_MAIN, brightness);
    Ov000_SetBrightness(SCREEN_SUB, brightness);

    left = left - (int)step;
    if (left < 0) {
        left = 0;
    }
    fade->left = left;
}
