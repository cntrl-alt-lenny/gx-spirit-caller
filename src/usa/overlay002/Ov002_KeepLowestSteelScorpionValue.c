#include "../game/ov002_effects.h"

/* A callback for Ov002_FindSlotNodeWhere: lowers the int at `context` to the value of each node of
 * effect 0x1130. It always returns 0, so the walk goes on to the end. */
int Ov002_KeepLowestSteelScorpionValue(Ov002Node *node, void *context) {
    int *lowest = context;

    if (node->effectId == 0x1130) {
        u16 value = node->value;
        int v = *lowest;
        if (v >= value) {
            v = value;
        }
        *lowest = v;
    }
    return 0;
}
