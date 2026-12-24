#include "ov004_wifi.h"

extern const UiPoint gOv004_ConnectionSpritePositions[2 * SLOT_COUNT];
/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiPointColumn gOv004_ConnectionSpriteY[2 * SLOT_COUNT];

void Ov004_LightEraseSlotButton(void) {
    int i = gOv004_ConnectionMenuItem - 4;

    Ov004_CopyCell(UI_BOTTOM, 0x32, Ov004_GetSpriteEntry(gOv004_ConnectionMenu->eraseButtons[i],
                                                         0));
    Ov004_SetSpritePosition(gOv004_ConnectionMenu->eraseButtons[i], UI_WHOLE_SPRITE,
                            gOv004_ConnectionSpritePositions[i + SLOT_COUNT].x,
                            gOv004_ConnectionSpriteY[i + SLOT_COUNT][0]);
    Ov004_SetSpritePriority(gOv004_ConnectionMenu->eraseButtons[i], UI_WHOLE_SPRITE, 3);
}
