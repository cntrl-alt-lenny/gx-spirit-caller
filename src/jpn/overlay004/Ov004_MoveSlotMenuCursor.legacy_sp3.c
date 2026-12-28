#include "ov004_wifi.h"

#define MENU_ENTRIES 4

/* A side of the frame around the current entry. */
#define CURSOR_SIDE(table) table[Ov004_HasOption(OPTION_JAPANESE)][gOv004_SlotMenuItem][0]

extern signed char gOv004_SlotMenuMoves[][4][4];
/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiRectColumn gOv004_SlotMenuCursorRects[2][MENU_ENTRIES];
extern const UiRectColumn gOv004_SlotMenuCursorTop[2][MENU_ENTRIES];
extern const UiRectColumn gOv004_SlotMenuCursorRight[2][MENU_ENTRIES];
extern const UiRectColumn gOv004_SlotMenuCursorBottom[2][MENU_ENTRIES];
extern signed char gOv004_SlotMenuLastItem;
extern signed char gOv004_SlotMenuItem;

void Ov004_MoveSlotMenuCursor(int dir) {
    int cur = gOv004_SlotMenuItem;
    int next = gOv004_SlotMenuMoves[Ov004_HasOption(OPTION_JAPANESE)][cur][dir];

    if (next == -1) {
        return;
    }
    if (next == 0) {
        gOv004_SlotMenuLastItem = cur;
    }
    if (next == -2) {
        gOv004_SlotMenuItem = gOv004_SlotMenuLastItem;
    } else {
        gOv004_SlotMenuItem = next;
    }
    Ov004_PlaySound(UI_SOUND_CURSOR);
    Ov004_ShowCursor(CURSOR_SIDE(gOv004_SlotMenuCursorRects),
                     CURSOR_SIDE(gOv004_SlotMenuCursorRight),
                     CURSOR_SIDE(gOv004_SlotMenuCursorTop),
                     CURSOR_SIDE(gOv004_SlotMenuCursorBottom));
}
