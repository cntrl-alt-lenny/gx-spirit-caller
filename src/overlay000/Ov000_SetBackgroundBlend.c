/* The frame of the window lets the picture shine through again. */
#include "game/ov000_story.h"

void Ov000_SetBackgroundBlend(void) {
    Ov000_AddBlendPlanes(SCREEN_SUB, PLANE_BG2, PLANES_AND_BACKDROP & ~(PLANE_BG2 | PLANE_BG3));
    Ov000_SetBlendWeights(SCREEN_SUB, 14, 2);
}
