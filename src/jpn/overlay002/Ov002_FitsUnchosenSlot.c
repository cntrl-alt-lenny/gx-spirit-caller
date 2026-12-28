#include "../game/ov002_effect_steps.h"

extern int Ov002_HasChosenSlot(Ov002Effect *effect, u32 player, u32 slot);

/* The slot fits the effect and has not been chosen yet. */
int Ov002_FitsUnchosenSlot(Ov002Effect *effect, int player, int slot) {
    if (Ov002_EffectFitsSlot(effect, player, slot) == 0) {
        return 0;
    }
    return Ov002_HasChosenSlot(effect, player, slot) == 0;
}
