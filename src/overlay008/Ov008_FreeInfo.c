#include "game/ov008_core.h"

/* Closes the scripts and the 3D engine. */
void Ov008_FreeInfo(void) {
    if (gOv008_InfoPointer->picture) {
        func_020212cc(gOv008_InfoPointer->picture);
        gOv008_InfoPointer->picture = 0;
    }
    if (gOv008_InfoPointer->background) {
        func_020212cc(gOv008_InfoPointer->background);
        gOv008_InfoPointer->background = 0;
    }
    func_020210b8();
    func_0200ad90();
}
