#include "../game/ov002_ai.h"
#include "../game/ov002_counters.h"

int Ov002_AiUsesCard6160(Ov002Effect *effect) {
    return Ov002_GetSlotCounterBelowLimit(effect->player, effect->slot) >= 2;
}
