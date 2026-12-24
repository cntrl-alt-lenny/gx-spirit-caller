#include "game/ov008_core.h"

/* Changes the card on the upper screen. Nothing happens when it is there already, but for
 * `always`. */
void Ov008_SetInfoCard(int card, int always) {
    void *object;

    if (card == gOv008_InfoPointer->card && always == 0) {
        return;
    }
    gOv008_InfoPointer->card = card;
    object = (void *)func_02021660(gOv008_InfoPointer->picture, OBJECT_3D, 2);
    func_020216b0(object, VALUE_PICTURE, PATH_PICTURE);
    func_020216b0(object, VALUE_FLAGS, 0x41);
    OS_SPrintf(gOv008_InfoPointer->path, data_ov008_021b275c, gOv008_InfoPointer->card);
}
