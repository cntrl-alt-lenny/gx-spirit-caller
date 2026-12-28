#include "ov004_wifi.h"

extern const UiRect gOv004_OptionsMenuButtons[];
/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiRectColumn gOv004_OptionsMenuCursorRects[];
extern const UiRectColumn gOv004_OptionsMenuCursorTop[];
extern const UiRectColumn gOv004_OptionsMenuCursorRight[];
extern const UiRectColumn gOv004_OptionsMenuCursorBottom[];
extern u8 gOv004_OptionsMenuChoice;

void Ov004_ReadOptionsMenuInput(void) {
    int i;

    for (i = 0; i < 3U; i++) {
        if (Ov004_IsRectTouched(&gOv004_OptionsMenuButtons[i])) {
            Ov004_AnswerButtonBar(1);
            gOv004_OptionsMenuChoice = i;
            Ov004_ShowCursor(gOv004_OptionsMenuCursorRects[gOv004_OptionsMenuChoice][0],
                             gOv004_OptionsMenuCursorRight[gOv004_OptionsMenuChoice][0],
                             gOv004_OptionsMenuCursorTop[gOv004_OptionsMenuChoice][0],
                             gOv004_OptionsMenuCursorBottom[gOv004_OptionsMenuChoice][0]);
            return;
        }
    }
    if (Ov004_IsKeyPressed(UI_KEY_A)) {
        Ov004_AnswerButtonBar(1);
    } else if (Ov004_IsKeyPressed(UI_KEY_B)) {
        Ov004_AnswerButtonBar(0);
    } else if (Ov004_IsKeyRepeated(UI_KEY_UP)) {
        Ov004_MoveOptionsMenuCursor(1);
    } else if (Ov004_IsKeyRepeated(UI_KEY_DOWN)) {
        Ov004_MoveOptionsMenuCursor(3);
    }
}
