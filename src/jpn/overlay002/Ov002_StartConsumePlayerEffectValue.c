#include "../game/ov002_effect_steps.h"
#include "../game/ov002_queue.h"

/* Take over the value of the player effect with this card's ID and remove that effect. */
int Ov002_StartConsumePlayerEffectValue(Ov002Effect *effect) {
    effect->value = Ov002_GetSlotEffectValue(effect->player, PLAYER_EFFECTS, effect->id);
    Ov002_QueueRemoveSlotEffect(effect->player, PLAYER_EFFECTS, effect->id, 0);
    return 1;
}
