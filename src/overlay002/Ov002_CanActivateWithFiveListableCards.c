#include "game/ov002_effect.h"
#include "game/ov002_activation.h"
#include "game/ov002_list_actions.h"

int Ov002_CanActivateWithFiveListableCards(Ov002Effect *effect, Ov002Effect *unused1) {
    return Ov002_CountListableCards(effect->player, effect->id, 0) >= 5;
}
