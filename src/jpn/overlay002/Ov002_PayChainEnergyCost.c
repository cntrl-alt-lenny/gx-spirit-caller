#include "../game/ov002_effects.h"
#include "game/card_ids.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_display_commands.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_queue.h"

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
