#include "../game/ov002_effects.h"
#include "../game/ov002_slot_effects.h"

int Ov002_SumSlotEffectValues(int player, int slot, int effectId) {
    int sum = 0;
    u16 index = SLOT(player, slot).chain;

    if (index == 0) {
        return 0;
    }

    do {
        Ov002Node *node = &DUEL.nodes[index];
        index = node->next;
        if (node->kind < FIRST_LINK_KIND) {
            if (node->effectId == effectId) {
                sum += node->value;
            }
        }
    } while (index != 0);

    return sum;
}
