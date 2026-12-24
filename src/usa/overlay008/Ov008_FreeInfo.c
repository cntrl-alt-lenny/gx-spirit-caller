#include "../game/ov008_core.h"

/* Closes the scripts and the 3D engine. */
void Ov008_FreeInfo(void) {
    if (gOv008_InfoPointer->picture) {
        Script_Close(gOv008_InfoPointer->picture);
        gOv008_InfoPointer->picture = 0;
    }
    if (gOv008_InfoPointer->background) {
        Script_Close(gOv008_InfoPointer->background);
        gOv008_InfoPointer->background = 0;
    }
    ScriptPlayer_Finish();
    Object3d_Finish();
}
