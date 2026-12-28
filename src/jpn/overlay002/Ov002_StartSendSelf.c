#include "../game/ov002_effect_steps.h"

extern int Ov002_SendSlotWithoutSourceId(Ov002Effect *effect, int player, int slot);

int Ov002_StartSendSelf(Ov002Effect *effect) {
    Ov002_SendSlotWithoutSourceId(effect, effect->player, effect->slot);
    return 1;
}
