#include "../game/ov002_effect_steps.h"
#include "../game/ov002_card_search.h"

int Ov002_CanActivateWithMonsterInHand(Ov002Effect *effect) {
    return Ov002_CountMonstersInHand(effect->player) > 0;
}
