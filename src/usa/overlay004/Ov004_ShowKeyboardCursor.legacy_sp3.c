#include "ov004_wifi.h"

extern const UiPoint gOv004_KeyboardCursorPositions[];
extern const UiPoint gOv004_KeyboardCursorY[];

void Ov004_ShowKeyboardCursor(void) {
    int tile;

    switch (gOv004_Keyboard->selectedKey) {
    case 0x2f:
        tile = 0x42;
        break;
    case 0x30:
        tile = 0x41;
        break;
    case 0x31:
        tile = 0x43;
        break;
    case 0x32:
        tile = 0x41;
        break;
    case 0x33:
    case 0x34:
        tile = 0x45;
        break;
    default:
        tile = 0x40;
        break;
    }

    Ov004_CopyCell(UI_BOTTOM, tile, Ov004_GetSpriteEntry(gOv004_Keyboard->cursor, 0));
    Ov004_SetSpritePriority(gOv004_Keyboard->cursor, UI_WHOLE_SPRITE, 2);
    Ov004_SetSpritePosition(gOv004_Keyboard->cursor, UI_WHOLE_SPRITE,
                            gOv004_KeyboardCursorPositions[gOv004_Keyboard->selectedKey].x,
                            gOv004_KeyboardCursorY[gOv004_Keyboard->selectedKey].x);
}
