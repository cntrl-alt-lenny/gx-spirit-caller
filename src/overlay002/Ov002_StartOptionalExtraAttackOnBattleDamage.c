#include "game/ov002_battle.h"
#include "game/ov002_effect.h"
#include "game/ov002_start_effect.h"

/* Only battle damage offers the extra attack. Any other event needs nothing here. */
int Ov002_StartOptionalExtraAttackOnBattleDamage(Ov002Effect *effect, Ov002Effect *context) {
    if (effect->event != EVENT_DAMAGE) {
        return 1;
    }
    return Ov002_StartOptionalExtraAttack(effect, context);
}
