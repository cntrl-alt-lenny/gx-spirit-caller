#include "ov004_wifi.h"

extern const UiPoint gOv004_ConnectionSpritePositions[];
extern const u8 gOv004_ConnectionStatusCells[];

void Ov004_CreateConnectionMenuSprites(void) {
    int type;
    int i;

    for (i = 0; i < 3; i++) {
        type = Ov004_GetSlotStatus(i);
        if (type == 0xff) {
            type = 3;
        } else {
            gOv004_ConnectionMenu->eraseButtons[i] = Ov004_CreateCellSprite(UI_BOTTOM, 0x11, 1);
            Ov004_SetSpritePosition(gOv004_ConnectionMenu->eraseButtons[i], UI_WHOLE_SPRITE,
                                    gOv004_ConnectionSpritePositions[i + 3].x,
                                    gOv004_ConnectionSpritePositions[i + 3].y);
            Ov004_SetSpritePriority(gOv004_ConnectionMenu->eraseButtons[i], UI_WHOLE_SPRITE, 3);
        }
        gOv004_ConnectionMenu->slots[i] =
            Ov004_CreateCellSprite(UI_BOTTOM, gOv004_ConnectionStatusCells[type], 1);
        Ov004_SetSpritePosition(gOv004_ConnectionMenu->slots[i], UI_WHOLE_SPRITE,
                                gOv004_ConnectionSpritePositions[i].x,
                                gOv004_ConnectionSpritePositions[i].y);
        Ov004_SetSpritePriority(gOv004_ConnectionMenu->slots[i], UI_WHOLE_SPRITE, 3);
    }
}
