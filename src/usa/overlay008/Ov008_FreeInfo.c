#include "../game/ov008_core.h"

/* Closes the scripts and the 3D engine. */
void Ov008_FreeInfo(void) {
    if (gOv008_InfoPointer->picture) {
        func_02021278(gOv008_InfoPointer->picture);
        gOv008_InfoPointer->picture = 0;
    }
    if (gOv008_InfoPointer->background) {
        func_02021278(gOv008_InfoPointer->background);
        gOv008_InfoPointer->background = 0;
    }
    func_02021064();
    func_0200ad74();
}
