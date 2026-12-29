#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation.h"
#include "../game/ov002_card_search.h"

int Ov002_CanActivateRemoveFromOpposingGrave(Ov002Effect *effect) {
    if (Ov002_CanRemoveFromGrave(effect->player, 1 - effect->player)) {
        return Ov002_CountListableCards(effect->player, effect->id, 0) > 0;
    }
    return 0;
}
