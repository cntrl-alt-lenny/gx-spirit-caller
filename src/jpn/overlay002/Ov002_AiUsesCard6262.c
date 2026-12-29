#include "../game/ov002_ai.h"
#include "../game/ov002_list_actions.h"

int Ov002_AiUsesCard6262(Ov002Effect *effect) {
    int n = Ov002_GetCardListArgument(effect);

    return Ov002_CountListableCards(effect->player, effect->id, n) >= 2;
}
