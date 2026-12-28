#include "../game/ov002_effect_steps.h"

extern int Ov002_ResolveLifePointChanges(Ov002Effect *effect, Ov002Effect *unusedPrevious);

int Ov002_ResolveChangeLifePointsIfActive(Ov002Effect *effect, Ov002Effect *previous) {
    Ov002Slot *row = &SLOT(effect->player, effect->slot);

    if (effect->copy != COPY(row->card)) {
        return 0;
    }
    if (SLOT(effect->player, effect->slot).faceUp == 0) {
        return 0;
    }
    return Ov002_ResolveLifePointChanges(effect, previous);
}
