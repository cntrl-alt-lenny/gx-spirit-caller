#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation.h"

/* Ov002_CanActivateEffect accepts two immediately, without looking for a fitting slot. */
int Ov002_CanActivateWithoutSlotCheck(void) {
    return 2;
}
