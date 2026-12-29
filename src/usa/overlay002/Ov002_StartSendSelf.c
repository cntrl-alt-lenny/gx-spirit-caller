#include "../game/ov002_effect_steps.h"
#include "../game/ov002_leave_field.h"

int Ov002_StartSendSelf(Ov002Effect *effect) {
    Ov002_SendSlotWithoutSourceId(effect, effect->player, effect->slot);
    return 1;
}
