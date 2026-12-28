#include "../game/ov002_effect_steps.h"
#include "../game/ov002_battle.h"

/* Once, while this card attacks a monster in defence position on its player's own turn. */
int Ov002_CanActivateExarionUniverse(Ov002Effect *effect) {
    if (effect->event == EVENT_ATTACK || effect->event == EVENT_REPLY) {
        if (TURN.turnPlayer != effect->player) {
            return 0;
        }
        if (BATTLE.slot != effect->slot) {
            return 0;
        }
        if (Ov002_SlotHasEffect(effect->player, effect->slot, effect->id) != 0) {
            return 0;
        }
        if (BATTLE.direct != 0) {
            return 0;
        }
        return SLOT(BATTLE.other, BATTLE.otherSlot).battlePosition != 0;
    }
    return 0;
}
