#include "ov004_wifi.h"

extern const UiRect gOv004_TopMenuButtons[2];
/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiRectColumn gOv004_TopMenuCursorLeft[];
extern const UiRectColumn gOv004_TopMenuCursorTop[];
extern const UiRectColumn gOv004_TopMenuCursorRight[];
extern const UiRectColumn gOv004_TopMenuCursorBottom[];
extern u8 gOv004_TopMenuChoice;

/* Touch and key input for a two-button screen. A touch on either button selects it and redraws the
 * cursor frame; otherwise A confirms, B cancels, and the d-pad moves the selection. */
void Ov004_ReadTopMenuInput(void) {
    u32 i;

    for (i = 0; i < 2; i++) {
        if (Ov004_IsRectTouched(&gOv004_TopMenuButtons[i])) {
            Ov004_AnswerButtonBar(1);
            gOv004_TopMenuChoice = i;
            Ov004_ShowCursor(gOv004_TopMenuCursorLeft[gOv004_TopMenuChoice][0],
                             gOv004_TopMenuCursorRight[gOv004_TopMenuChoice][0],
                             gOv004_TopMenuCursorTop[gOv004_TopMenuChoice][0],
                             gOv004_TopMenuCursorBottom[gOv004_TopMenuChoice][0]);
            return;
        }
    }

    if (Ov004_IsKeyPressed(UI_KEY_A)) {
        Ov004_AnswerButtonBar(1);
        return;
    }
    if (Ov004_IsKeyPressed(UI_KEY_B)) {
        Ov004_AnswerButtonBar(0);
        return;
    }
    if (Ov004_IsKeyRepeated(UI_KEY_UP)) {
        Ov004_MoveTopMenuCursor(1);
        return;
    }
    if (Ov004_IsKeyRepeated(UI_KEY_DOWN)) {
        Ov004_MoveTopMenuCursor(3);
        return;
    }
    if (Ov004_IsKeyRepeated(UI_KEY_LEFT)) {
        Ov004_MoveTopMenuCursor(0);
        return;
    }
    if (Ov004_IsKeyRepeated(UI_KEY_RIGHT)) {
        Ov004_MoveTopMenuCursor(2);
    }
}
