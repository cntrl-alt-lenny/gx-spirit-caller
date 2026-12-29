#include "../game/ov002_effects.h"
#include "../game/ov002_slot_effects.h"

void Ov002_RemoveLinksFromSlot(int sourcePlayer, int sourceSlot) {
    int player, slot;
    unsigned int source;
    unsigned int index, next;
    Ov002Node *node;

    player = 0;
    source = (unsigned char)sourcePlayer | ((unsigned char)sourceSlot << 8);
    do {
        for (slot = 0; slot <= PLAYER_EFFECTS; slot++) {
            index = SLOT(player, slot).chain;
            while (index != 0) {
                node = &DUEL.nodes[index];
                next = node->next;
                if (node->kind >= FIRST_LINK_KIND && node->source == (u16)source) {
                    Ov002_DeleteEffectNode(index);
                }
                index = next;
            }
        }
        player++;
    } while (player < 2);
}
