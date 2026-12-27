#include "../game/ov002_effects.h"

void Ov002_UpdateEffectNode(int unusedPlayer, int unusedSlot, int index, int kind, int value) {
    Ov002Node *node = &DUEL.nodes[index];

    if (kind == 0) {
        node->parameter = 0;
        node->pair = 0;
        kind = 1;
    } else if (node->kind >= FIRST_LINK_KIND && kind < FIRST_LINK_KIND) {
        int sourcePlayer = (unsigned char)node->source;
        int sourceSlot = (node->source >> 8) & 0xff;
        node->effectId = SLOT(sourcePlayer, sourceSlot).card.id;
    }
    node->kind = (u16)kind;
    node->value = value;
}
