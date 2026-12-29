#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_ai_event.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiCanAffordChainEnergy(int player) {
    int cost = Ov002_CountActiveCards(CHAIN_ENERGY) * 500;
    int lifePoints = DUEL.players[player & 1].lifePoints;

    return lifePoints > cost;
}
