#include "../game/ov006_core.h"

extern char gOv006_PathCardPicture[];           /* %d is the card */
#define FILE_CARD_PICTURE 41                    /* of the files for the scripts */

/* again: also when the card is the same. */
int Ov006_SetInfoCard(CardInfo *info, int card, int again) {
    if (card != info->card || again != 0) {
        void *object;

        info->card = card;
        object = Script_FindObject(info->script, OBJECT_3D, 2);
        ScriptObject_SetValue(object, VALUE_PICTURE, FILE_CARD_PICTURE);
        ScriptObject_SetValue(object, VALUE_FLAGS, OBJECT_SHOWN | 0x200);
        sprintf(info->picturePath, gOv006_PathCardPicture, info->isUnknown ? 0 : info->card);
    }
    return 1;
}
