#include "ov004_wifi.h"

/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiPointColumn gOv004_NumberPadCursorX[];
extern const UiPointColumn gOv004_NumberPadCursorY[];

void Ov004_ShowNumberPadCursor(void) {
    int id = gOv004_NumberPad->cursor <= 0xb ? 0x44 : 0x45;

    Ov004_CopyCell(UI_BOTTOM, id, Ov004_GetSpriteEntry(gOv004_NumberPad->cursorSprite, 0));
    Ov004_SetSpritePriority(gOv004_NumberPad->cursorSprite, UI_WHOLE_SPRITE, 2);
    Ov004_SetSpritePosition(gOv004_NumberPad->cursorSprite, UI_WHOLE_SPRITE,
                            gOv004_NumberPadCursorX[gOv004_NumberPad->cursor][0],
                            gOv004_NumberPadCursorY[gOv004_NumberPad->cursor][0]);
}
