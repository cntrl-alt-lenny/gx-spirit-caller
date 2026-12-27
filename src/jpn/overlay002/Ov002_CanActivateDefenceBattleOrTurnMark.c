#include "../game/ov002_effect_steps.h"

extern int Ov002_SlotHasCurrentTurnEffect(int player, int slot, int effectId);
extern int Ov002_CanActivateDefenceBattleEvent(void *self, int);

int Ov002_CanActivateDefenceBattleOrTurnMark(Ov002Effect *effect, int context) {
    if (effect->event == 2) {
        return Ov002_SlotHasCurrentTurnEffect(effect->player, effect->slot, effect->id);
    }
    return Ov002_CanActivateDefenceBattleEvent(effect, context);
}
