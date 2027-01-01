#include "game/ov004_cursor_moves.h"
#include "game/ov004_setup_geometry.h"
#include "ov004_wifi.h"

void Ov004_ReadConnectionMenuInput(void) {
    u32 i;

    for (i = 0; i < 7; i++) {
        if (Ov004_IsRectTouched(&gOv004_ConnectionMenuButtons[i])) {
            Ov004_AnswerButtonBar(UI_BAR_RIGHT);
            gOv004_ConnectionMenuItem = i;
            Ov004_ShowConnectionMenuCursor();
            return;
        }
    }

    if (Ov004_IsKeyPressed(UI_KEY_A)) {
        Ov004_AnswerButtonBar(UI_BAR_RIGHT);
    } else if (Ov004_IsKeyPressed(UI_KEY_B)) {
        Ov004_AnswerButtonBar(UI_BAR_LEFT);
    } else if (Ov004_IsKeyRepeated(UI_KEY_UP)) {
        Ov004_MoveConnectionMenuCursor(UI_MOVE_UP);
    } else if (Ov004_IsKeyRepeated(UI_KEY_DOWN)) {
        Ov004_MoveConnectionMenuCursor(UI_MOVE_DOWN);
    } else if (Ov004_IsKeyRepeated(UI_KEY_LEFT)) {
        Ov004_MoveConnectionMenuCursor(UI_MOVE_LEFT);
    } else if (Ov004_IsKeyRepeated(UI_KEY_RIGHT)) {
        Ov004_MoveConnectionMenuCursor(UI_MOVE_RIGHT);
    }
}
