#include "../game/ov002_effect_steps.h"

/* Never for event 35. Otherwise exactly three slots must fit the effect. */
int Ov002_CanActivateWithExactlyThreeFits(Ov002Effect *effect) {
    int event = effect->event;

    if (event == EVENT_USE_SPELL_TRAP_TABLE) {
        return 0;
    }
    return Ov002_CountFittingSlots(effect) == 3;
}
