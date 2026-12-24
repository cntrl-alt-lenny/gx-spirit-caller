#include "game/ov008_core.h"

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
            gOv008_InfoPointer->picture = func_020211c8(data_020f8700);
            func_0202147c(gOv008_InfoPointer->picture);
            Ov008_SetInfoPack(gOv008_InfoPointer->pack, 1);
        }
        func_0202227c(PATH_PICTURE, (int)gOv008_InfoPointer->path);
        planes = (REG_DISPCNT & PLANES_MASK) >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK)
            | PLANES(planes | (PLANE_BG0 | PLANE_BG1 | PLANE_BG2));
    } else {
        if (gOv008_InfoPointer->picture != 0) {
            func_020212cc(gOv008_InfoPointer->picture);
            gOv008_InfoPointer->picture = 0;
        }
        planes = (REG_DISPCNT & PLANES_MASK) >> 8;
        REG_DISPCNT = (REG_DISPCNT & ~PLANES_MASK) | PLANES(planes & ~(PLANE_BG1 | PLANE_BG2));
    }
}
