#include "ov004_wifi.h"

typedef struct {
    UiPoint position;
    UiPoint size;
} LabelRect;

extern const u8 gOv004_NumberPadSmallKeyCells[];
extern const u8 gOv004_NumberPadButtonCells[];
extern const UiPoint gOv004_NumberPadKeySize;
extern const UiPoint gOv004_NumberPadRowSize;
extern const LabelRect gOv004_NumberPadLabelArea;
extern const u16 gOv004_NumberPadCharacters[];

void Ov004_OpenNumberPad(void) {
    int i;
    int index;
    int j;
    LabelRect rect = gOv004_NumberPadLabelArea;
    int tile;
    u16 text[2];

    rect.size = gOv004_NumberPadKeySize;
    gOv004_NumberPad = Ov004_AllocCleared(sizeof(NumberPad), 4);
    gOv004_NumberPad->typed = 0x1f;
    gOv004_NumberPad->cursor = 0;
    gOv004_NumberPad->canDelete = 1;
    gOv004_NumberPad->canType = 1;
    gOv004_NumberPad->canAdvance = 1;

    for (i = 0; i < 10; i++) {
        gOv004_NumberPad->digits[i] = Ov004_CreateCellEntry(UI_BOTTOM, 0x36);
        UiOam_Hide(gOv004_NumberPad->digits[i]);
        gOv004_NumberPad->digits[i]->priority = 3;
    }
    for (i = 0; i < 2; i++) {
        gOv004_NumberPad->smallKeys[i] =
            Ov004_CreateCellEntry(UI_BOTTOM, gOv004_NumberPadSmallKeyCells[i]);
        UiOam_Hide(gOv004_NumberPad->smallKeys[i]);
        gOv004_NumberPad->smallKeys[i]->priority = 3;
    }
    for (i = 0; i < 2; i++) {
        gOv004_NumberPad->wideKeys[i] =
            Ov004_CreateCellSprite(UI_BOTTOM, gOv004_NumberPadButtonCells[i], 1);
        Ov004_SetSpriteEffect(gOv004_NumberPad->wideKeys[i], UI_WHOLE_SPRITE, UI_OAM_HIDDEN, 0);
        Ov004_SetSpritePriority(gOv004_NumberPad->wideKeys[i], UI_WHOLE_SPRITE, 3);
    }

    text[1] = 0;
    for (i = 0; i < 4; i++) {
        gOv004_NumberPad->canvases[i] = Ov004_CreateSpriteCanvas(UI_BOTTOM,
                                                                 gOv004_NumberPadRowSize.x,
                                                                 gOv004_NumberPadRowSize.y, 0,
                                                                 &tile, 0);
        index = i * 3;
        rect.position.x = 0;
        for (j = 0; j < 3; j++, index++, rect.position.x += 0x20) {
            text[0] = gOv004_NumberPadCharacters[index];
            Ov004_DrawTextInBox(gOv004_NumberPad->canvases[i], rect.position.x, rect.position.y,
                                rect.size.x, rect.size.y, UI_TEXT_COLOR, UI_TEXT_CENTRED, text);
        }
        gOv004_NumberPad->rows[i] = Ov004_AllocSprite(UI_BOTTOM, tile, 0);
    }

    gOv004_NumberPad->cursorSprite = Ov004_CreateCellSprite(UI_BOTTOM, 0x44, 1);
    Ov004_SetSpriteEffect(gOv004_NumberPad->cursorSprite, UI_WHOLE_SPRITE, UI_OAM_HIDDEN, 0);
    Ov004_SetSpritePriority(gOv004_NumberPad->cursorSprite, UI_WHOLE_SPRITE, 2);
    gOv004_NumberPad->task = Ov004_AddTask(UI_TASKS_FRAME, Ov004_SlideInDigitRow1, 0,
                                           UI_TASK_PRIORITY);
    Ov004_PlaceNumberPadRow(0, 0xc0);
}
