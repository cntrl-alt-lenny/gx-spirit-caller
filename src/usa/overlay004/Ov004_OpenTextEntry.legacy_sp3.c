#include "ov004_wifi.h"

extern const u8 gOv004_TextEntryMessages[2];

void Ov004_OpenTextEntry(void) {
    int mode;
    int option;
    u8 messages[2] = {gOv004_TextEntryMessages[0], gOv004_TextEntryMessages[1]};

    gOv004_TextEntry = Ov004_AllocCleared(sizeof(TextScreen), 4);
    Ov004_GetScreenArgs(&mode, &option);
    if (mode == 0) {
        Ov004_GetNetworkName(gOv004_TextEntry->text);
        gOv004_TextEntry->length = Ov004_GetBoundedLength(gOv004_TextEntry->text, 0x20);
    }
    Ov004_LoadTextEntry();
    Ov004_ShowTitle(mode + 9);
    if (option == 1) {
        Ov004_OpenTopMessage(MSG_WEP_KEY_NEEDED, -1, 0);
    } else {
        Ov004_OpenTopMessage(messages[mode], -1, 0);
    }
    Ov004_EnterStep(UI_STEP_3);
    gOv004_TextEntry->canvas = Ov004_CreateDisplayCanvas(UI_BOTTOM, UI_FONT_M);
    gOv004_TextEntry->cursor = Ov004_CreateCellEntry(UI_BOTTOM, 0x3e);
    gOv004_TextEntry->cursor->priority = 3;
    Ov004_PlaceTextEntryCursor();
    Ov004_DrawTextEntry();
    Ov004_SetScreen(Ov004_FadeInTextEntry);
}
