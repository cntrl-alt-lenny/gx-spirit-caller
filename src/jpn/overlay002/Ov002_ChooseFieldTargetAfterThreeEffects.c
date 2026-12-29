#include "../game/ov002_chain.h"
#include "../game/ov002_choose_targets.h"
#include "../game/ov002_slot_effects.h"

/* Nothing to choose until the source copy holds three nodes of its own effect. */
int Ov002_ChooseFieldTargetAfterThreeEffects(Ov002Effect *effect, Ov002Effect *previous) {
    int count = Ov002_CountCopyEffects(effect->copy, effect->id);
    if (count < 3) {
        return 1;
    }
    return Ov002_ChooseFieldTarget(effect, previous);
}
