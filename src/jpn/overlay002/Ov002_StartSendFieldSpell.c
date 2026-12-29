#include "../game/ov002_effect_steps.h"
#include "../game/ov002_leave_field.h"

int Ov002_StartSendFieldSpell(Ov002Effect *effect) {
    Ov002_SendSlotWithoutSourceId(effect, effect->player, 10);
    return 1;
}
