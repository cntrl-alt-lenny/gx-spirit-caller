#include "game/ov002_effect.h"

int Ov002_CanActivateForcedRequisition(Ov002Effect *effect) {
    if (effect->event == EVENT_DISCARD) {
        return effect->eventPlayer == effect->player;
    }
    return 0;
}
