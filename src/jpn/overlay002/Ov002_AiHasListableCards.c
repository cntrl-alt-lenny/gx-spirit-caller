#include "../game/ov002_ai.h"

extern int Ov002_GetCardListArgument(Ov002Effect *self);
extern int Ov002_CountListableCards(int player, int card, int filter);

int Ov002_AiHasListableCards(Ov002Effect *effect, Ov002Effect *previous) {
    int argument = Ov002_GetCardListArgument(effect);

    return Ov002_CountListableCards(effect->player, effect->id, argument) > 0;
}
