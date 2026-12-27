#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

int Ov002_AiUsesCard5976(Ov002Effect *effect) {
    int player = effect->player & 1;
    Ov002Player *row = &DUEL.players[player];

    return THE_SANCTUARY_IN_THE_SKY == row->slots[FIELD_SLOT].card.id;
}
