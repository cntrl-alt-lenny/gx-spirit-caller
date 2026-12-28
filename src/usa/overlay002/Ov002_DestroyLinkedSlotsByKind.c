#include "../game/ov002_duel.h"

extern int Ov002_DestroySlotByCardId(int player, int slot, int opposing, int cardId);

void Ov002_DestroyLinkedSlotsByKind(int player, int slot, int kind) {
    unsigned short nodeIndex = gOv002_Duel.players[player & 1].slots[slot].chain;

    if (nodeIndex == 0) {
        return;
    }
    do {
        Ov002Node *node = &gOv002_Duel.nodes[nodeIndex];
        nodeIndex = node->next;
        if (kind == node->kind) {
            int sourcePlayer = node->source & 0xff;
            int sourceSlot = (node->source >> 8) & 0xff;
            Ov002_DestroySlotByCardId(sourcePlayer, sourceSlot, 0, 0);
        }
    } while (nodeIndex != 0);
}
