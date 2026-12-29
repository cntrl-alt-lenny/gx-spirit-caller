#include "../game/ov002_ai.h"
#include "../game/ov002_ai_event.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiUsesBreakerTheMagicalWarrior(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_AiHasFittingOpposingSlot(effect, previous) != 0) {
        return Ov002_CountSpellsAndTrapsWithFilters(1 - effect->player, 1, 0, 1) > 0;
    }
    return 0;
}
