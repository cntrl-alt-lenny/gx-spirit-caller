#include "../game/ov002_ai.h"

extern int Ov002_GetUncappedSlotCounterCount(int player, int slot);
extern int Ov002_AiHasListableCards(Ov002Effect *effect, Ov002Effect *previous);

int Ov002_AiUsesMiracleJurassicEgg(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_GetUncappedSlotCounterCount(effect->player, effect->slot) < 5) {
        return 0;
    }
    return Ov002_AiHasListableCards(effect, previous);
}
