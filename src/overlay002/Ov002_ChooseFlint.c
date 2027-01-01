#include "game/ov002_effect.h"
#include "game/ov002_choose_targets.h"
#include "ov002_core.h"

/* Chooses the monster to equip. Returns -1 without a free back-row zone or a fitting slot. */
int Ov002_ChooseFlint(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_FindFreeSpellZone(effect->player) == -1) {
        return -1;
    }
    if (Ov002_CountFittingSlots(effect) == 0) {
        return -1;
    }
    return Ov002_ChooseFieldTarget(effect, previous);
}
