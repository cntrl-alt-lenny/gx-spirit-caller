#include "../game/ov002_effect_steps.h"

int Ov002_CanActivateHiddenBookOfSpell(Ov002Effect *effect) {
    if (TURN.turnPlayer != effect->player) {
        return 0;
    }
    return Ov002_CountListableCards(effect->player, effect->id, 0) >= 2;
}
