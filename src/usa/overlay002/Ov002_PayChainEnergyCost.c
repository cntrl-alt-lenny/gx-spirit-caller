#include "../game/ov002_effects.h"
#include "game/card_ids.h"

extern int Ov002_CountActiveCards(int id);
extern void Ov002_QueueShowActiveCardEffects(int player, int cardId);
extern void Ov002_QueueLoseLifePointsAsCost(int player, int amount);

void Ov002_PayChainEnergyCost(int player) {
    int i;
    int activeCopies;

    activeCopies = Ov002_CountActiveCards(CHAIN_ENERGY);
    if (activeCopies <= 0) {
        return;
    }
    Ov002_QueueShowActiveCardEffects(-1, CHAIN_ENERGY);
    for (i = 0; i < activeCopies; i++) {
        Ov002_QueueLoseLifePointsAsCost(player, 500);
    }
}
