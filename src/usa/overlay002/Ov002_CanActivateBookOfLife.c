#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation_summon.h"
#include "../game/ov002_card_search.h"

int Ov002_CanActivateBookOfLife(Ov002Effect *effect, Ov002Effect *previous) {
    int player = effect->player;

    if (Ov002_CanRemoveFromGrave(player, 1 - player) == 0) {
        return 0;
    }
    player = effect->player;
    if (Ov002_CountListableCards(player, effect->id, 0) == 0) {
        return 0;
    }
    player = effect->player;
    if (Ov002_CountListableCards(player, effect->id, 1) == 0) {
        return 0;
    }
    return Ov002_CanActivateSpecialSummonWithFreeZone(effect, previous);
}
