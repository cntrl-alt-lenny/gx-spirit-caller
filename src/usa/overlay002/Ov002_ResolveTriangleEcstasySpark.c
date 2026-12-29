/* Ov002_ResolveTriangleEcstasySpark: nested loop outer=0..1, inner=0..4; if
 * Ov002_EffectStillFitsSlot(effect,outer,inner), forward to
 * Ov002_TryAddSlotEffect(effect,outer,inner,effect->id,2,0). Afterward, always
 * notify Ov002_QueueAddPlayerEffect(effect->player, effect->id, 1, 0). Returns 0. */
#include "../game/ov002_effect.h"
#include "../game/ov002_effects.h"
#include "../game/ov002_slot_effects.h"

int Ov002_ResolveTriangleEcstasySpark(Ov002Effect *effect) {
    int outer, inner;

    for (outer = 0; outer < 2; outer++) {
        for (inner = 0; inner < 5; inner++) {
            if (Ov002_EffectStillFitsSlot(effect, outer, inner) != 0) {
                Ov002_TryAddSlotEffect(effect, outer, inner, effect->id, 2, 0);
            }
        }
    }
    Ov002_QueueAddPlayerEffect(effect->player, effect->id, 1, 0);
    return 0;
}
