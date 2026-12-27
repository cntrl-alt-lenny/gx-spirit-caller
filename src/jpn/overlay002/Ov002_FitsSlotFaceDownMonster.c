#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

int Ov002_FitsSlotFaceDownMonster(Ov002Effect *unusedEffect, int player, int targetSlot) {
    if (targetSlot >= 5) {
        return 0;
    }
    int slotOffset = targetSlot * (int)sizeof(Ov002Slot);
    int playerOffset = (player & 1) * (int)sizeof(Ov002Player);
    int row = (int)&DUEL + playerOffset;
    Ov002Slot *slot = (Ov002Slot *)(row + slotOffset + 0x30);

    if (slot->card.id == 0) {
        return 0;
    }
    int faceUpBase = (int)data_ov002_022cf0c4 + playerOffset;
    return *(unsigned short *)(slotOffset + faceUpBase) == 0;
}
