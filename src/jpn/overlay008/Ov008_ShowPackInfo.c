#include "../game/ov008_core.h"

/* Shows the pack on the upper screen, or closes its script and hides the two layers with its
 * texts. */
void Ov008_ShowPackInfo(int shown) {
    u32 planes;

    if (gOv008_InfoPointer->shown == shown) {
        return;
    }
    gOv008_InfoPointer->shown = shown;
    if (gOv008_InfoPointer->shown != 0) {
        if (gOv008_InfoPointer->picture == 0) {
            gOv008_InfoPointer->picture = func_02021174(data_020f8620);
            func_02021428(gOv008_InfoPointer->picture);
            Ov008_SetInfoPack(gOv008_InfoPointer->pack, 1);
        }
        func_02022228(PATH_PICTURE, (int)gOv008_InfoPointer->path);
        planes = (REG_DISPCNT & PLANES_MASK) >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK)
            | PLANES(planes | (PLANE_BG0 | PLANE_BG1 | PLANE_BG2));
    } else {
        if (gOv008_InfoPointer->picture != 0) {
            func_02021278(gOv008_InfoPointer->picture);
            gOv008_InfoPointer->picture = 0;
        }
        planes = (REG_DISPCNT & PLANES_MASK) >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(planes & ~(PLANE_BG1 | PLANE_BG2));
    }
}
