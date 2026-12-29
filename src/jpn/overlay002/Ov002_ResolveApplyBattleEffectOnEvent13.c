#include "../game/ov002_effect.h"
#include "../game/ov002_resolve.h"

/* Ov002_ResolveApplyBattleEffectOnEvent13: tag6 bitfield + helper-tail (return 0 variant). */

int Ov002_ResolveApplyBattleEffectOnEvent13(Ov002Effect *self, Ov002Effect *arg) {
    if (self->event != 0xd) return 0;
    return Ov002_ResolveApplySelfBattleEffect(self, arg);
}
