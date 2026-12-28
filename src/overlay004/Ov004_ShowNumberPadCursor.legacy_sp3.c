#include "ov004_wifi.h"

const UiPoint gOv004_NumberPadCursorPositions[] = {
    { 80, 74 },
    { 112, 74 },
    { 144, 74 },
    { 80, 97 },
    { 112, 97 },
    { 144, 97 },
    { 80, 120 },
    { 112, 120 },
    { 144, 120 },
    { 80, 143 },
    { 112, 143 },
    { 144, 143 },
    { 2, 168 },
    { 130, 168 },
};

void Ov004_ShowNumberPadCursor(void) {
    int id = gOv004_NumberPad->cursor <= 0xb ? 0x44 : 0x45;

    Ov004_CopyCell(UI_BOTTOM, id, Ov004_GetSpriteEntry(gOv004_NumberPad->cursorSprite, 0));
    Ov004_SetSpritePriority(gOv004_NumberPad->cursorSprite, UI_WHOLE_SPRITE, 2);
    Ov004_SetSpritePosition(gOv004_NumberPad->cursorSprite, UI_WHOLE_SPRITE,
                            gOv004_NumberPadCursorPositions[gOv004_NumberPad->cursor].x,
                            gOv004_NumberPadCursorPositions[gOv004_NumberPad->cursor].y);
}
