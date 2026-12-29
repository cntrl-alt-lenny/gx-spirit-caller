#include "../game/ov002_effect.h"
#include "../game/ov002_card_search.h"

int Ov002_CanActivateSystemDown(Ov002Effect *effect) {
    if (Ov002_CanRemoveFromGrave(effect->player, 1 - effect->player) &&
            Ov002_CountInGraveByType(1 - effect->player, 7)) {
        return 2;
    }
    return 1;
}
