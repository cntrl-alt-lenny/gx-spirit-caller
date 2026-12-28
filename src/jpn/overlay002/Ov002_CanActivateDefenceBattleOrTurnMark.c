#include "../game/ov002_effect_steps.h"

extern int Ov002_SlotHasCurrentTurnEffect(int player, int slot, int effectId);
extern int Ov002_CanActivateDefenceBattleEvent(Ov002Effect *self, Ov002Effect *previous);

int Ov002_CanActivateDefenceBattleOrTurnMark(Ov002Effect *effect, Ov002Effect *context) {
    if (effect->event == 2) {
        return Ov002_SlotHasCurrentTurnEffect(effect->player, effect->slot, effect->id);
    }
    return Ov002_CanActivateDefenceBattleEvent(effect, context);
}
