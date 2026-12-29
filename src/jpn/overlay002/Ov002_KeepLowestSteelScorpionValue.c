#include "game/card_ids.h"
#include "../game/ov002_effects.h"

/* Keep the minimum of the incoming value and all Steel Scorpion node values.
 * Return 0 so Ov002_FindSlotNodeWhere visits every node. */
int Ov002_KeepLowestSteelScorpionValue(Ov002Node *node, void *context) {
    int *lowest = context;

    if (node->effectId == STEEL_SCORPION) {
        u16 value = node->value;
        int v = *lowest;
        if (v >= value) {
            v = value;
        }
        *lowest = v;
    }
    return 0;
}
