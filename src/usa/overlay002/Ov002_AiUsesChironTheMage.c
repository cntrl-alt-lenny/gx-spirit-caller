#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_card_search.h"

int Ov002_AiUsesChironTheMage(Ov002Effect *effect) {
    return Ov002_CountInHand(effect->player, HAMON_LORD_OF_STRIKING_THUNDER) == 0;
}
