#include "../game/ov002_chain.h"

extern int Ov002_HasAttachmentFromSlot(int sourcePlayer, int sourceSlot, int player,
        int targetSlot);

/* Is the card in this slot attached to any monster on the field? */
int Ov002_FitsSlotCardAttachedToMonster(Ov002Effect *unusedEffect, int player, int slot) {
    int side;
    int monsterSlot;
    Ov002Slot *monster;

    if (SLOT(player, slot).card.id == 0) {
        return 0;
    }
    for (side = 0; side < 2; side++) {
        monster = DUEL.players[side & 1].slots;
        for (monsterSlot = 0; monsterSlot <= LAST_MONSTER_SLOT; monsterSlot++, monster++) {
            if (monster->card.id != 0) {
                if (Ov002_HasAttachmentFromSlot(player, slot, side, monsterSlot) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
