#include "../game/ov002_ai.h"
#include "../game/ov002_list_actions.h"

int Ov002_AiHasListableCards(Ov002Effect *effect, Ov002Effect *previous) {
    int argument = Ov002_GetCardListArgument(effect);

    return Ov002_CountListableCards(effect->player, effect->id, argument) > 0;
}
