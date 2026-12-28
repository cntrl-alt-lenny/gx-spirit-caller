#include "../game/ov002_ai.h"

extern int Ov002_CountInDeck(int player, int cardId);

void Ov002_AiUsesThunderDragon(Ov002Effect *effect) {
    Ov002_CountInDeck(effect->player, effect->id);
}
