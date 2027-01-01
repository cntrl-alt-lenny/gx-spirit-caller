#include "game/ov002_effect.h"
#include "game/ov002_battle.h"
#include "game/ov002_activation_summon.h"

/* Always on battle damage. Else the player needs a hand and must be able to Special Summon. */
int Ov002_CanActivateDamageOrHandSummon(Ov002Effect *effect, Ov002Effect *context) {
    if (effect->event == EVENT_DAMAGE) {
        return 1;
    }
    return Ov002_CanActivateWithHandAndSummonPermission(effect, context);
}
