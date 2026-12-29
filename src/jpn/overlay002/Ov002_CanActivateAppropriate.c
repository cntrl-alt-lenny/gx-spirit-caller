#include "../game/ov002_field.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_activation.h"

int Ov002_CanActivateAppropriate(Ov002Effect *effect) {
    if (effect->event == EVENT_CARD_DRAWN) {
        if (effect->eventPlayer == effect->player) {
            return 0;
        }
        return DUEL.phase != DRAW_PHASE;
    }
    return 0;
}
