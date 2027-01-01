#include "game/ov002_battle.h"
#include "game/ov002_effect.h"
#include "game/ov002_start_effect.h"

/* On battle damage nothing is asked. Any other event offers the summon from the hand. */
int Ov002_StartOptionalHandSummonExceptDamage(Ov002Effect *effect, Ov002Effect *context) {
    if (effect->event == EVENT_DAMAGE) {
        return 1;
    }
    return Ov002_StartOptionalSummonFromHand(effect, context);
}
