#include "../game/ov002_effect_steps.h"
#include "../game/ov002_leave_field.h"
#include "../game/ov002_start_effect.h"

int Ov002_StartTributeSelf(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    Ov002_TributeOwnSlot(effect->player, effect->slot);
    return 1;
}
