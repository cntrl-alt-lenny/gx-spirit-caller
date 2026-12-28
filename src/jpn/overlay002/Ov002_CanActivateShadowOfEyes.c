#include "../game/ov002_summon.h"
#include "../game/ov002_effect_steps.h"

/* When the opponent's monster arrives face-down in Defence Position and can be targeted.
 * Returns 2 then. */
int Ov002_CanActivateShadowOfEyes(Ov002Effect *effect) {
    if (effect->event == EVENT_SPECIAL_SUMMON || effect->event == EVENT_SET_MONSTER) {
        Ov002SummonEvent *summon = (Ov002SummonEvent *)&effect->value;
        int player = summon->player;
        int slot = summon->slot;

        if (!summon->position) {
            return 0;
        }
        if (summon->faceUp) {
            return 0;
        }
        if (player == effect->player) {
            return 0;
        }
        if (!SLOT(player, slot).card.id) {
            return 0;
        }
        if (!SLOT(player, slot).battlePosition) {
            return 0;
        }
        if (SLOT(player, slot).faceUp) {
            return 0;
        }
        if (Ov002_CanTargetSlot(effect, player, slot)) {
            return 2;
        }
        return 0;
    }
    return 0;
}
