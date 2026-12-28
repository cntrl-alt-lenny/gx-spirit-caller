#include "ov004_wifi.h"

#define MENU_ENTRIES 4

/* A side of the frame around the current entry. */
#define CURSOR_SIDE(table) table[Ov004_HasOption(OPTION_JAPANESE)][gOv004_SlotMenuItem][0]

extern s8 gOv004_SlotMenuItem;                                  /* entry the cursor is on */
extern const UiRect gOv004_SlotMenuButtons[2][MENU_ENTRIES];       /* where each entry is touched */
/* The members by their own symbols: check_references.py refuses base + offset. */
/* Where the frame is drawn: left, top, right and bottom. */
extern const UiRectColumn gOv004_SlotMenuCursorRects[2][MENU_ENTRIES];
extern const UiRectColumn gOv004_SlotMenuCursorTop[2][MENU_ENTRIES];
extern const UiRectColumn gOv004_SlotMenuCursorRight[2][MENU_ENTRIES];
extern const UiRectColumn gOv004_SlotMenuCursorBottom[2][MENU_ENTRIES];

/* Handles stylus and buttons on the connection's menu. */
void Ov004_ReadSlotMenuInput(void) {
    u32 i;

    for (i = 0; i < MENU_ENTRIES; i++) {
        if (Ov004_IsRectTouched(&gOv004_SlotMenuButtons[Ov004_HasOption(OPTION_JAPANESE)][i])) {
            Ov004_AnswerButtonBar(1);
            gOv004_SlotMenuItem = i;
            Ov004_ShowCursor(CURSOR_SIDE(gOv004_SlotMenuCursorRects),
                             CURSOR_SIDE(gOv004_SlotMenuCursorRight),
                             CURSOR_SIDE(gOv004_SlotMenuCursorTop),
                             CURSOR_SIDE(gOv004_SlotMenuCursorBottom));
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
        Ov004_MoveSlotMenuCursor(1);
        return;
    }
    if (Ov004_IsKeyRepeated(UI_KEY_DOWN)) {
        Ov004_MoveSlotMenuCursor(3);
        return;
    }
    if (Ov004_IsKeyRepeated(UI_KEY_LEFT)) {
        Ov004_MoveSlotMenuCursor(0);
        return;
    }
    if (Ov004_IsKeyRepeated(UI_KEY_RIGHT)) {
        Ov004_MoveSlotMenuCursor(2);
    }
}
