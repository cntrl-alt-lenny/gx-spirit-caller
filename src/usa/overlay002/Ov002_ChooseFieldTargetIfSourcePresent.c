#include "../game/ov002_effect_steps.h"
#include "../game/ov002_choose_targets.h"

int Ov002_ChooseFieldTargetIfSourcePresent(Ov002Effect *effect, Ov002Effect *previous) {
    Ov002Slot *slot = &DUEL.players[effect->player & 1].slots[effect->slot];

    if (effect->copy != (COPY(slot->card))) {
        return 1;
    }
    return Ov002_ChooseFieldTarget(effect, previous);
}
