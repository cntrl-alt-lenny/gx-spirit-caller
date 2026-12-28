#include "../game/ov002_field.h"
#include "../game/ov002_effect.h"

int Ov002_CanActivateMindWipe(Ov002Effect *effect) {
    int handCount = DUEL.players[(1 - effect->player) & 1].handCount;
    int allowed = 0;

    if (handCount == 0) {
        return allowed;
    }
    if ((unsigned)handCount <= 3) {
        allowed = 1;
    }
    return allowed;
}
