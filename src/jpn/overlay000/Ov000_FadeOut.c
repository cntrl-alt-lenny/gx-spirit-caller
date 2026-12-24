#include "../game/ov000_story.h"

void Ov000_FadeOut(int white, int frames) {
    void *work = &gOv000_Fade;      /* only through a second pointer is the code the same */
    Fade *fade = work;

    fade->left = 255;
    fade->out = 1;
    fade->white = white;
    fade->step = ((frames >> 1) + 255) / frames;
    Ov000_UpdateScreens();
}
