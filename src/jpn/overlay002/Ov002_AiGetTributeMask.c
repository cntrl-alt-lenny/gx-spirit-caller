#include "../game/ov002_ai.h"

extern int Ov002_AiCanTributeSlot(int player, int slotPlayer, int slot, int forSummon);

unsigned int Ov002_AiGetTributeMask(int player, int forSummon) {
    unsigned int mask = 0;
    int owner = 0;
    int slot = 0;

    for (; owner < 2; owner++) {
        for (slot = 0; slot <= LAST_MONSTER_SLOT; slot++) {
            if (Ov002_AiCanTributeSlot(player, owner, slot, forSummon) != 0) {
                mask |= 1u << (slot + owner * AI_MASK_SHIFT);
            }
        }
    }
    return mask;
}
