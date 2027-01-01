/* A script in the academy changes the place: loads its picture and lets that scene, overlay 13,
 * fade it in over the one on BG1. */
#include "game/ov013_core.h"

extern int Ov000_FindAcademyPlace(int picture);

void Ov000_SetAcademyBackground(int variant, int picture, int partOfDay) {
    gOv013_Work.place = Ov000_FindAcademyPlace(picture);
    Ov000_HidePlanes(SCREEN_SUB, PLANE_BG0);
    Ov000_UpdateScreens();
    Ov000_SetBackground(variant, picture, partOfDay);
    Ov000_ShowPlanes(SCREEN_SUB, PLANE_BG1);
    gOv013_Work.fade = 255;
    Ov000_ShowPlanes(SCREEN_SUB, PLANE_BG0);
    Ov000_AddBlendPlanes(SCREEN_SUB, PLANE_BG0, PLANE_BG1);
    Ov000_SetBlendWeights(SCREEN_SUB, 0, 16);
    gOv013_Work.step = STEP_SHOW_PICTURE;
}
