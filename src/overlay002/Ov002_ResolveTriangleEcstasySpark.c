#include "game/ov002_effect.h"
#include "game/ov002_effects.h"
#include "game/ov002_slot_effects.h"

/* Puts the effect on every fitting monster of both sides, and on the player in any case. */
int Ov002_ResolveTriangleEcstasySpark(Ov002Effect *effect) {
    int player, slot;

    for (player = 0; player < 2; player++) {
        for (slot = 0; slot < 5; slot++) {
            if (Ov002_EffectStillFitsSlot(effect, player, slot) != 0) {
                Ov002_TryAddSlotEffect(effect, player, slot, effect->id, 2, 0);
            }
        }
    }
    Ov002_QueueAddPlayerEffect(effect->player, effect->id, 1, 0);
    return 0;
}
