#include "ov004_wifi.h"

extern const UiRect gOv004_ConnectionMenuButtons[];

void Ov004_ReadConnectionMenuInput(void) {
    u32 i;

    for (i = 0; i < 7; i++) {
        if (Ov004_IsRectTouched(&gOv004_ConnectionMenuButtons[i])) {
            Ov004_AnswerButtonBar(1);
            gOv004_ConnectionMenuItem = i;
            Ov004_ShowConnectionMenuCursor();
            return;
        }
    }

    if (Ov004_IsKeyPressed(UI_KEY_A)) {
        Ov004_AnswerButtonBar(1);
    } else if (Ov004_IsKeyPressed(UI_KEY_B)) {
        Ov004_AnswerButtonBar(0);
    } else if (Ov004_IsKeyRepeated(UI_KEY_UP)) {
        Ov004_MoveConnectionMenuCursor(1);
    } else if (Ov004_IsKeyRepeated(UI_KEY_DOWN)) {
        Ov004_MoveConnectionMenuCursor(3);
    } else if (Ov004_IsKeyRepeated(UI_KEY_LEFT)) {
        Ov004_MoveConnectionMenuCursor(0);
    } else if (Ov004_IsKeyRepeated(UI_KEY_RIGHT)) {
        Ov004_MoveConnectionMenuCursor(2);
    }
}
