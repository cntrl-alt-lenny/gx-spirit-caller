#include "ov004_wifi.h"

/* What the keyboard types besides characters and TYPED_DELETE. */
enum {
    TYPED_NOTHING = 0,
    TYPED_CANCEL = 0x82,
    TYPED_ENTER = 0x83,
    TYPED_SPACE_GLYPH = 0xe01d
};

/* Takes what the keyboard typed. */
void Ov004_ReadTextEntryInput(void) {
    int typed = Ov004_GetTypedKey();

    switch (typed) {
    case TYPED_NOTHING:
        break;
    case TYPED_DELETE:
        if (gOv004_TextEntry->length == 0) {
            break;
        }
        Ov004_PlaySound(UI_SOUND_DELETE);
        gOv004_TextEntry->length--;
        gOv004_TextEntry->text[gOv004_TextEntry->length] = 0;
        if (gOv004_TextEntry->length == 0) {
            Ov004_EnableDelete(FALSE);
        }
        Ov004_EnableTyping(TRUE);
        break;
    case TYPED_CANCEL:
        Ov004_PlaySound(UI_SOUND_BACK);
        gOv004_TextEntry->outcome = 0;
        Ov004_SetScreen(Ov004_CloseTextEntry);
        return;
    case TYPED_ENTER:
        if (Ov004_IsTextEntryValid()) {
            Ov004_PlaySound(UI_SOUND_DECIDE);
            gOv004_TextEntry->outcome = 1;
        } else {
            gOv004_TextEntry->outcome = 2;
            Ov004_PlaySound(UI_SOUND_REFUSED);
        }
        gOv004_TextEntry->cursor->attr01 =
            gOv004_TextEntry->cursor->attr01 & ~UI_OAM_MODE_MASK | UI_OAM_HIDDEN;
        Ov004_SetScreen(Ov004_CloseTextEntry);
        return;
    case TYPED_SPACE_GLYPH:
    default:
        if (gOv004_TextEntry->length == TEXT_MAX) {
            break;
        }
        Ov004_PlaySound(UI_SOUND_TYPE);
        gOv004_TextEntry->text[gOv004_TextEntry->length] = typed;
        gOv004_TextEntry->length++;
        Ov004_EnableDelete(TRUE);
        if (gOv004_TextEntry->length == TEXT_MAX) {
            Ov004_EnableTyping(FALSE);
        }
        break;
    }
    Ov004_DrawTextEntry();
    Ov004_PlaceTextEntryCursor();
}
