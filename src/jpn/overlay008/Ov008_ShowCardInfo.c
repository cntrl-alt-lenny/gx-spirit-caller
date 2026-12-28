#include "../game/ov008_core.h"
#include "../game/script_lists.h"

/* Shows the card on the upper screen with its text, or closes both. */
void Ov008_ShowCardInfo(int shown) {
    if (gOv008_InfoPointer->shown == shown) {
        return;
    }
    gOv008_InfoPointer->shown = shown;
    if (gOv008_InfoPointer->shown != 0) {
        if (gOv008_InfoPointer->picture == 0) {
            gOv008_InfoPointer->picture = Script_Open(gCardInfoPictureScript.words);
            Script_Start(gOv008_InfoPointer->picture);
            Ov008_SetInfoCard(gOv008_InfoPointer->card, 1);
        }
        Script_SetPath(PATH_PICTURE, gOv008_InfoPointer->path);
        CardText_Init(LAYER_BG1, LAYER_BG2);
    } else {
        if (gOv008_InfoPointer->picture != 0) {
            Script_Close(gOv008_InfoPointer->picture);
            gOv008_InfoPointer->picture = 0;
        }
    }
    CardText_SetVisible(gOv008_InfoPointer->shown);
}
