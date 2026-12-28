#include "../game/ov002_effect.h"

int Ov002_CanActivateForcedRequisition(Ov002Effect *effect) {
    if (effect->event == 29) {
        return effect->eventPlayer == effect->player;
    }
    return 0;
}
