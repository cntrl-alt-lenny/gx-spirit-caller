#include "../game/ov002_effect_steps.h"
#include "../game/ov002_activation.h"

int Ov002_CanActivateWithListableCard(Ov002Effect *effect, Ov002Effect *unusedContext) {
    int player = effect->player ^ effect->swapPlayer;
    int filter = Ov002_GetCardListArgument(effect);

    return Ov002_CountListableCards(player, effect->id, filter) != 0;
}
