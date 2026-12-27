#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CountActiveCards(int id);

int Ov002_AiCanAffordChainEnergy(int player) {
    int cost = Ov002_CountActiveCards(CHAIN_ENERGY) * 500;
    int lifePoints = DUEL.players[player & 1].lifePoints;

    return lifePoints > cost;
}
