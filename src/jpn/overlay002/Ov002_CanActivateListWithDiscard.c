#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation.h"

int Ov002_CanActivateListWithDiscard(Ov002Effect *effect, Ov002Effect *context) {
    if (Ov002_CanActivateWithDiscardCost(effect, context) == 0) {
        return 0;
    }
    return Ov002_CountListableCards(effect->player, effect->id, 0) != 0;
}
