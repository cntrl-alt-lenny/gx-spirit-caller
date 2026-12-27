#include "../game/ov002_effects.h"

void Ov002_ClearFaceDownEffects(int player, int slot) {
    int scan, otherSlot, next;
    Ov002Slot *entry = &SLOT(player, slot);

    if (entry->card.id == 0) {
        return;
    }

    scan = SLOT(player, slot).chain;
    if (scan != 0) {
        do {
            Ov002Node *node = &DUEL.nodes[scan];
            next = node->next;
            switch (node->kind) {
            case 2:
            case 3:
            case 7:
            case 9:
                Ov002_DeleteEffectNode(scan);
                break;
            }
            scan = next;
        } while (next != 0);
    }

    for (scan = 0; scan < 2; scan++) {
        for (otherSlot = 0; otherSlot <= PLAYER_EFFECTS; otherSlot++) {
            Ov002_RemoveLinksBySource(SLOT(scan, otherSlot).chain, (u8)player | ((u8)slot << 8), 1);
        }
    }

    entry->counter = 0;
    SLOT(player, slot).flags &= ~0x20;
    SLOT(player, slot).flags &= ~0x8;
}
