#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation.h"

int Ov002_CanActivateMoveToAdjacentZoneOnce(Ov002Effect *effect, Ov002Effect *context) {
    unsigned int n;

    if (Ov002_CanActivateOncePerTurn(effect, context) == 0) {
        return 0;
    }
    n = effect->slot;
    if (n < 4) {
        if (Ov002_IsZoneFreeIncludingBattle(effect->player, n + 1) != 0) {
            return 1;
        }
    }
    n = effect->slot;
    if (n != 0) {
        if (Ov002_IsZoneFreeIncludingBattle(effect->player, n - 1) != 0) {
            return 1;
        }
    }
    return 0;
}
