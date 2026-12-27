#include "../game/ov002_ai.h"

extern int Ov002_GetCardListArgument(Ov002Effect *self);
extern int Ov002_CountListableCards(unsigned int player, unsigned int card, int filter);

int Ov002_AiUsesCard6262(Ov002Effect *effect) {
    int n = Ov002_GetCardListArgument(effect);

    return Ov002_CountListableCards(effect->player, effect->id, n) >= 2;
}
