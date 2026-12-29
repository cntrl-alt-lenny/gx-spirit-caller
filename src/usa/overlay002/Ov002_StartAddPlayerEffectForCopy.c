#include "../game/ov002_effect_steps.h"
#include "../game/ov002_start_effect.h"

int Ov002_StartAddPlayerEffectForCopy(Ov002Effect *effect) {
    if (effect->event != EVENT_USE_SPELL_TRAP_TABLE) {
        Ov002_QueueAddPlayerEffect(effect->player, effect->id, 1, effect->copy);
    }
    return 1;
}
