#include "../game/ov002_effect_steps.h"

void Ov002_ChooseMarkFittingSummonSlots(Ov002Effect *effect) {
    int player;

    for (player = 0; player < 2; player++) {
        int slot;
        for (slot = 0; slot <= 4; slot++) {
            if (Ov002_EffectFitsSlot(effect, player, slot) != 0) {
                Ov002_QueueAddSlotEffect(player, slot, EFFECT_KEY_SUMMON_TARGET, 2, effect->copy);
            }
        }
    }
    effect->targets[0] = 1;
}
