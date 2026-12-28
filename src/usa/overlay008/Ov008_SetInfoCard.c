#include "../game/ov008_core.h"

/* Changes the card on the upper screen. Nothing happens when it is there already, but for
 * `always`. */
void Ov008_SetInfoCard(int card, int always) {
    void *object;

    if (card == gOv008_InfoPointer->card && always == 0) {
        return;
    }
    gOv008_InfoPointer->card = card;
    object = Script_FindObject(gOv008_InfoPointer->picture, OBJECT_3D, 2);
    ScriptObject_SetValue(object, VALUE_PICTURE, PATH_PICTURE);
    ScriptObject_SetValue(object, VALUE_FLAGS, 0x41);
    OS_SPrintf(gOv008_InfoPointer->path, gOv008_CardPicturePathFormat, gOv008_InfoPointer->card);
}
