#include "../game/ov002_effects.h"

u16 Ov002_GetLinkedBattleSlot(int sourcePlayer, int sourceSlot) {
    int sideIndex;
    u16 index;
    char *saved = (char *)&BATTLE;

    for (sideIndex = 0; sideIndex < 2; sideIndex++, saved += sizeof(Ov002Slot)) {
        index = ((Ov002Battle *)saved)->savedSlots[0].chain;
        if (index != 0) {
            do {
                Ov002Node *node = &DUEL.nodes[index];
                index = node->next;
                if (node->kind >= FIRST_LINK_KIND) {
                    int source = node->source;
                    u8 side = source;
                    u8 slot = source >> 8;
                    if (side == sourcePlayer && slot == sourceSlot) {
                        int player, targetSlot;
                        if (sideIndex == 0) {
                            player = BATTLE.player;
                            targetSlot = BATTLE.slot;
                        } else {
                            player = BATTLE.other;
                            targetSlot = BATTLE.otherSlot;
                        }
                        return (u8)player | ((u8)targetSlot << 8);
                    }
                }
            } while (index != 0);
        }
    }
    return NO_LINK;
}
