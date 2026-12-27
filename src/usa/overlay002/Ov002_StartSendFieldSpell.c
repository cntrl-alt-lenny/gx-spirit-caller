#include "../game/ov002_effect_steps.h"

extern int Ov002_SendSlotWithoutSourceId(Ov002Effect *, unsigned int bit0, unsigned int);

int Ov002_StartSendFieldSpell(Ov002Effect *effect) {
    Ov002_SendSlotWithoutSourceId(effect, effect->player, 10);
    return 1;
}
