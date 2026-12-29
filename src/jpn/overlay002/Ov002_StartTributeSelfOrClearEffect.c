#include "../game/ov002_effect_steps.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_start_effect.h"

int Ov002_StartTributeSelfOrClearEffect(Ov002Effect *effect) {
    if (effect->category != OFF_FIELD_TRIGGER) {
        Ov002_TributeOwnSlot(effect->player, effect->slot);
    } else {
        Ov002_QueueRemoveSlotEffect(effect->player, PLAYER_EFFECTS, effect->id, 0);
    }
    return 1;
}
