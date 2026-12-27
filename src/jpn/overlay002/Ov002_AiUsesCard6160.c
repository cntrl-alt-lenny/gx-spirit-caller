#include "../game/ov002_ai.h"

extern int Ov002_GetSlotCounterBelowLimit(unsigned int player, unsigned int idx);

int Ov002_AiUsesCard6160(Ov002Effect *effect) {
    return Ov002_GetSlotCounterBelowLimit(effect->player, effect->slot) >= 2;
}
