#include "../game/ov002_turn.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_start_effect.h"

int Ov002_StartLevelUpAtStandbyOrEndPhase(Ov002Effect *effect, Ov002Effect *previous) {
    switch (effect->event) {
    case EVENT_STANDBY:
    case EVENT_END_PHASE:
        return Ov002_StartOptionalLevelUp(effect, previous);
    default:
        return 1;
    }
}
