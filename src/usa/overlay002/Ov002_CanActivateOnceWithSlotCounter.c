#include "../game/ov002_field.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_activation.h"

int Ov002_CanActivateOnceWithSlotCounter(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CanActivateOncePerTurn(effect, previous) != 0) {
        return SLOT(effect->player, effect->slot).counter != 0;
    }
    return 0;
}
