#include "../game/ov002_effect_steps.h"

extern int Ov002_SendSlotWithoutSourceId(Ov002Effect *, unsigned int bit, unsigned int fld);

int Ov002_StartSendSelf(Ov002Effect *effect) {
    Ov002_SendSlotWithoutSourceId(effect, effect->player, effect->slot);
    return 1;
}
