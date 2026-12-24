/* The frame of the window lets the picture shine through again. */
#include "../game/ov000_story.h"

void Ov000_SetBackgroundBlend(void) {
    Ov000_AddBlendPlanes(1, PLANE_BG2, PLANES_AND_BACKDROP & ~(PLANE_BG2 | PLANE_BG3));
    Ov000_SetBlendWeights(1, 14, 2);
}
