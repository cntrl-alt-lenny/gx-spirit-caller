#include "../game/ov002_ai.h"
#include "../game/ov002_ai_targets.h"

int Ov002_AiGetTargetMask(Ov002AiFilter filter) {
    int bitmask = 0;
    int player, slot;

    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= FIELD_SLOT; slot++) {
            if (filter(player, slot, 0) != 0) {
                bitmask |= 1 << (slot + player * AI_MASK_SHIFT);
            }
        }
    }
    return bitmask;
}
