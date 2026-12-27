#include "../game/ov002_effects.h"

void Ov002_AppendCopyEffect(int copy, int kindAndParameter, int pair, int value) {
    int newIndex;
    u16 head;
    u16 index;
    u16 *tail;
    unsigned char kind;
    unsigned char parameter;
    Ov002Node *node;

    newIndex = Ov002_FindFreeEffectNode(copy);
    head = DUEL.records[copy].chain;
    tail = &DUEL.records[copy].chain;
    node = &DUEL.nodes[newIndex];

    if (head == 0) {
        goto write;
    }

    index = head;
    do {
        tail = &DUEL.nodes[index].next;
        index = *tail;
    } while (index != 0);

write:
    *tail = (u16)newIndex;

    kind = kindAndParameter & 0xf;
    parameter = (kindAndParameter & 0xf0) >> 4;
    node->kind = kind;
    node->parameter = parameter;
    node->pair = pair;
    node->value = value;
    node->next = 0;
}
