#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation.h"

int Ov002_CanActivateMainPhaseOneDiscardOnce(Ov002Effect *effect, Ov002Effect *context) {
    if (TURN.phase != MAIN_PHASE_1) {
        return 0;
    }
    if (Ov002_CanActivateOncePerTurn(effect, context) == 0) {
        return 0;
    }
    return Ov002_CanActivateWithDiscardCost(effect, context) != 0;
}
