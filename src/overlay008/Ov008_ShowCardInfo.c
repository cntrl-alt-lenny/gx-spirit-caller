#include "game/ov008_core.h"

/* Shows the card on the upper screen with its text, or closes both. */
void Ov008_ShowCardInfo(int shown) {
    if (gOv008_InfoPointer->shown == shown) {
        return;
    }
    gOv008_InfoPointer->shown = shown;
    if (gOv008_InfoPointer->shown != 0) {
        if (gOv008_InfoPointer->picture == 0) {
            gOv008_InfoPointer->picture = func_020211c8(data_020f84e0);
            func_0202147c(gOv008_InfoPointer->picture);
            Ov008_SetInfoCard(gOv008_InfoPointer->card, 1);
        }
        func_0202227c(PATH_PICTURE, (int)gOv008_InfoPointer->path);
        func_0202c948(LAYER_BG1, LAYER_BG2);
    } else {
        if (gOv008_InfoPointer->picture != 0) {
            func_020212cc(gOv008_InfoPointer->picture);
            gOv008_InfoPointer->picture = 0;
        }
    }
    func_0202c9c0(gOv008_InfoPointer->shown);
}
