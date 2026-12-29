#include "../game/ov002_ai.h"
#include "../game/ov002_counters.h"

int Ov002_AiUsesMiracleJurassicEgg(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_GetUncappedSlotCounterCount(effect->player, effect->slot) < 5) {
        return 0;
    }
    return Ov002_AiHasListableCards(effect, previous);
}
