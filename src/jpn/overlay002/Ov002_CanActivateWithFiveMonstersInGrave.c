#include "../game/ov002_effect_steps.h"

extern int Ov002_CountMonstersInGrave(unsigned int player);

int Ov002_CanActivateWithFiveMonstersInGrave(Ov002Effect *effect) {
    if (Ov002_CountMonstersInGrave(effect->player) < 5) {
        return 0;
    }
    return Ov002_CountListableCards(effect->player, effect->id, 0) != 0;
}
