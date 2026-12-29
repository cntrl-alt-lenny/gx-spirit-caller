#include "../game/ov002_ai.h"
#include "../game/ov002_ai_event.h"
#include "../game/ov002_counters.h"

int Ov002_AiUsesCard6250(Ov002Effect *effect, Ov002Effect *previous) {
    effect->targets[2] = Ov002_GetSlotSpellCounterCount(effect->player, effect->slot);
    return Ov002_AiHasFittingOpposingSlot(effect, previous);
}
