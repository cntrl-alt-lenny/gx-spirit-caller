#include "../game/ov002_effects.h"

void Ov002_AppendSlotEffect(int player, int slot, int kindAndParameter, int pair, int value) {
    int newIndex;
    u16 *tail;
    u16 index;
    unsigned char kind;
    unsigned char parameter;
    Ov002Node *node;
    Ov002Player *row;

    newIndex = Ov002_FindFreeEffectNode(player);
    row = &DUEL.players[player & 1];
    node = &DUEL.nodes[newIndex];
    tail = &row->slots[slot].chain;

    index = *tail;
    while (index != 0) {
        tail = &DUEL.nodes[index].next;
        index = *tail;
    }

    *tail = (u16)newIndex;

    kind = kindAndParameter & 0xf;
    parameter = (kindAndParameter & 0xf0) >> 4;
    node->kind = kind;
    node->parameter = parameter;
    node->pair = pair;
    node->value = value;
    node->next = 0;
}
