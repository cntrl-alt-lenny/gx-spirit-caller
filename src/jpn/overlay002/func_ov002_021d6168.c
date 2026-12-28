#include "../game/ov002_effects.h"

extern void Ov002_QueueRemoveSlotEffectByPair(int player, int slot, int source, int all);
extern int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId);
extern int Ov002_SendSlotToGraveByCardId(int p, int slot, int q, u16 v);

/* Walks the effect list of a slot: a kind 6 link sends card 0x19ed at its source to the grave,
 * an attachment (kinds 10 to 13) is removed and destroyed. */
void Ov002_ProcessFaceDownSlotLinks(int player, int slot) {
    u16 index = DUEL.players[player & 1].slots[slot].chain;
    if (index == 0) {
        return;
    }
    do {
        Ov002Node *node = &DUEL.nodes[index];
        index = node->next;
        switch (node->kind) {
        case FIRST_LINK_KIND: {
            int sourcePlayer = node->pair & 0xff;
            int sourceSlot = (node->pair >> 8) & 0xff;
            if (SLOT(sourcePlayer, sourceSlot).card.id == 0x19ed) {
                Ov002_SendSlotToGraveByCardId(sourcePlayer, sourceSlot, 0, 0);
            }
            break;
        }
        case FIRST_ATTACHMENT_KIND:
        case 11:
        case 12:
        case CAPTURE_LINK: {
            int source = node->pair;
            Ov002_QueueRemoveSlotEffectByPair(player, slot, source, 0);
            Ov002_DestroySlotByCardId(source & 0xff, (source >> 8) & 0xff, 0, 0);
            break;
        }
        }
    } while (index != 0);
}
