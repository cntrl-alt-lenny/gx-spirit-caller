#include "game/ov002_effect_steps.h"
#include "game/ov002_activation.h"

int Ov002_CanActivateDefenceBattleOrTurnMark(Ov002Effect *effect, Ov002Effect *context) {
    if (effect->event == EVENT_STANDBY) {
        return Ov002_SlotHasCurrentTurnEffect(effect->player, effect->slot, effect->id);
    }
    return Ov002_CanActivateDefenceBattleEvent(effect, context);
}
