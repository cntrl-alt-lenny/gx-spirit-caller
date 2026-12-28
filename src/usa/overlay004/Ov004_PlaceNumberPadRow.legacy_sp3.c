#include "ov004_wifi.h"
#include "ov004_setup_tables.h"

extern const UiPoint gOv004_NumberPadSmallKeyCorners[];
extern const UiPoint gOv004_NumberPadButtonCorners[];
extern const UiPoint gOv004_NumberPadKeyCorners[];

/* Move one row of the on-screen number pad to a new height while the pad slides in or out. A row
 * holds up to three digit keys, their text sprites and, on the lower rows, the wide keys. */
void Ov004_PlaceNumberPadRow(int row, int y) {
    const UiRowCounts digits = gOv004_NumberPadRowDigits.rows;
    const UiRowCounts smallKeys = gOv004_NumberPadRowSmallKeys.rows;
    const UiRowCounts wideKeys = gOv004_NumberPadRowButtons.rows;
    int key;
    int i;

    for (i = 0, key = row * 3; i < digits.count[row]; i++, key++) {
        UiOam_Show(gOv004_NumberPad->digits[key]);
        UiOam_SetPosition(gOv004_NumberPad->digits[key], gOv004_NumberPadKeyCorners[key].x, y);
    }

    if (row < 4) {
        Ov004_ArrangeCanvasSprite(gOv004_NumberPad->canvases[row],
                                  gOv004_NumberPadKeyCorners[row * 3].x, y,
                                  gOv004_NumberPad->rows[row], 2);
    }

    for (i = 0; i < smallKeys.count[row]; i++) {
        UiOam_Show(gOv004_NumberPad->smallKeys[i]);
        UiOam_SetPosition(gOv004_NumberPad->smallKeys[i], gOv004_NumberPadSmallKeyCorners[i].x, y);
    }

    for (i = 0; i < wideKeys.count[row]; i++) {
        Ov004_SetSpriteEffect(gOv004_NumberPad->wideKeys[i], UI_WHOLE_SPRITE, 0, 0);
        Ov004_SetSpritePosition(gOv004_NumberPad->wideKeys[i], UI_WHOLE_SPRITE,
                                gOv004_NumberPadButtonCorners[i].x, y);
    }
}
