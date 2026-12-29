#include "../game/ov002_effect.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_list_actions.h"

int Ov002_CanActivateOrdealOfATraveler(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CountHandExceptSource(effect, effect->player) == 0) {
        return 0;
    }
    return Ov002_CanActivateOnOpposingAttack(effect, previous);
}
