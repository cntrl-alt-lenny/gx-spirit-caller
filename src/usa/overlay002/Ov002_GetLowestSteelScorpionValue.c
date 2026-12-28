#include "../game/ov002_effects.h"

extern Ov002Node *Ov002_FindSlotNodeWhere(
        int player, int slot, int (*test)(Ov002Node *, void *), void *context);
extern int Ov002_KeepLowestSteelScorpionValue(Ov002Node *node, void *context);

/* The lowest value among the slot's STEEL_SCORPION nodes, or 0 if there is none: the start value
 * 0x10000 is cut to its low half. */
int Ov002_GetLowestSteelScorpionValue(int player, int slot) {
    int lowest = 0x10000;

    Ov002_FindSlotNodeWhere(player, slot, Ov002_KeepLowestSteelScorpionValue, &lowest);
    return (u16)lowest;
}
