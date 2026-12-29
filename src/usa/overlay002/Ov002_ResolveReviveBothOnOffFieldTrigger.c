#include "../game/ov002_effect_steps.h"
#include "../game/ov002_resolve_summon.h"

/* Only the off-field trigger of the card does anything. */
int Ov002_ResolveReviveBothOnOffFieldTrigger(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->category != OFF_FIELD_TRIGGER) {
        return 0;
    }
    return Ov002_ResolveReviveForBothPlayers(effect, previous);
}
