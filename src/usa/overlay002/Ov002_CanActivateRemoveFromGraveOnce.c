#include "../game/ov002_effect.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_card_search.h"

int Ov002_CanActivateRemoveFromGraveOnce(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CanActivateOncePerTurn(effect, previous) == 0) {
        return 0;
    }
    if (Ov002_CanRemoveFromGrave(effect->player, effect->player) == 0) {
        return 0;
    }
    return Ov002_CanActivateWithListableCard(effect, previous);
}
