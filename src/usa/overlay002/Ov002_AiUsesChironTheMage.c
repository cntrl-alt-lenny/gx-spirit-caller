#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CountInHand(unsigned int bit, unsigned int code);

int Ov002_AiUsesChironTheMage(Ov002Effect *effect) {
    return Ov002_CountInHand(effect->player, HAMON_LORD_OF_STRIKING_THUNDER) == 0;
}
