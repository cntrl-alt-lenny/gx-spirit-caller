#include "ov004_wifi.h"

extern const u8 gOv004_ConnectionStatusCells[4];
/* Corners of the three connections, then of their erase buttons. */
const UiPoint gOv004_ConnectionSpritePositions[2 * SLOT_COUNT] = {
    { 8, 48 }, { 90, 48 }, { 172, 48 },
    { 12, 88 }, { 94, 88 }, { 176, 88 },
};

void Ov004_LightEraseSlotButton(void) {
    int i = gOv004_ConnectionMenuItem - 4;

    Ov004_CopyCell(UI_BOTTOM, 0x32, Ov004_GetSpriteEntry(gOv004_ConnectionMenu->eraseButtons[i],
                                                         0));
    Ov004_SetSpritePosition(gOv004_ConnectionMenu->eraseButtons[i], UI_WHOLE_SPRITE,
                            gOv004_ConnectionSpritePositions[i + SLOT_COUNT].x,
                            gOv004_ConnectionSpritePositions[i + SLOT_COUNT].y);
    Ov004_SetSpritePriority(gOv004_ConnectionMenu->eraseButtons[i], UI_WHOLE_SPRITE, 3);
}

/* Erases a connection once the player has said yes. */
void Ov004_HandleEraseSlotDialogAnswer(void) {
    int slot = gOv004_ConnectionMenuItem - SLOT_CURSOR_ERASE;

    switch (Ov004_GetSetupDialogAnswer()) {
    case 1:
        Ov004_PlaySound(UI_SOUND_CONFIRM);
        Ov004_EraseSlot(slot);
        Ov004_CopyCell(UI_BOTTOM, gOv004_ConnectionStatusCells[3],
                       Ov004_GetSpriteEntry(gOv004_ConnectionMenu->slots[slot], 0));
        Ov004_SetSpritePosition(gOv004_ConnectionMenu->slots[slot], UI_WHOLE_SPRITE,
                                gOv004_ConnectionSpritePositions[slot].x,
                                gOv004_ConnectionSpritePositions[slot].y);
        Ov004_SetSpritePriority(gOv004_ConnectionMenu->slots[slot], UI_WHOLE_SPRITE, 3);
        Ov004_FreeSprite(gOv004_ConnectionMenu->eraseButtons[slot]);
        gOv004_ConnectionMenu->eraseButtons[slot] = 0;
        break;
    case 0:
        Ov004_PlaySound(UI_SOUND_BACK);
        Ov004_CopyCell(UI_BOTTOM, 0x11,
                       Ov004_GetSpriteEntry(gOv004_ConnectionMenu->eraseButtons[slot], 0));
        Ov004_SetSpritePosition(gOv004_ConnectionMenu->eraseButtons[slot], UI_WHOLE_SPRITE,
                                gOv004_ConnectionSpritePositions[slot + SLOT_COUNT].x,
                                gOv004_ConnectionSpritePositions[slot + SLOT_COUNT].y);
        Ov004_SetSpritePriority(gOv004_ConnectionMenu->eraseButtons[slot], UI_WHOLE_SPRITE, 3);
        break;
    default:
        return;
    }
    Ov004_CloseSetupDialog();
    Ov004_SetScreen(Ov004_WaitForEraseSlotDialogClosed);
}
