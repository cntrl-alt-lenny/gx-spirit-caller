#include "../game/ov002_ai.h"
#include "../game/ov002_card_search.h"

void Ov002_AiUsesThunderDragon(Ov002Effect *effect) {
    Ov002_CountInDeck(effect->player, effect->id);
}
