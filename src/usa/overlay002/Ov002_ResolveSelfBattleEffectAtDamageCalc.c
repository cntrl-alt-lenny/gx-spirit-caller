#include "../game/ov002_battle.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_resolve.h"

/* Apply the battle effect to this card during damage calculation. */
int Ov002_ResolveSelfBattleEffectAtDamageCalc(Ov002Effect *self, Ov002Effect *arg) {
    if (self->event != EVENT_CALCULATE_DAMAGE) {
        return 0;
    }
    return Ov002_ResolveApplySelfBattleEffect(self, arg);
}
