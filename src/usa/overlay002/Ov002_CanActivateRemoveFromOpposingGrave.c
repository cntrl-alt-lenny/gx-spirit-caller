#include "../game/ov002_effect_steps.h"

extern int Ov002_CanRemoveFromGrave(unsigned int bit, unsigned int notbit);

int Ov002_CanActivateRemoveFromOpposingGrave(Ov002Effect *effect) {
    if (Ov002_CanRemoveFromGrave(effect->player, 1 - effect->player)) {
        return Ov002_CountListableCards(effect->player, effect->id, 0) > 0;
    }
    return 0;
}
