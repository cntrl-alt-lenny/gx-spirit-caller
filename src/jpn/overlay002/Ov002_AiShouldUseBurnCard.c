#include "../game/ov002_effect.h"
#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_field_counts.h"

int Ov002_AiShouldUseBurnCard(Ov002Effect *effect) {
    int lifeChange[2];
    int side;
    int other;
    int copiesInHand;

    if (Ov002_CountActiveCardsOf(effect->player, DARK_ROOM_OF_NIGHTMARE, -1)) {
        return 1;
    }
    Ov002_ComputeEffectLifePointChanges(effect, lifeChange);
    side = effect->player;
    other = 1 - side;
    if (lifeChange[other] == 0) {
        return 0;
    }
    if (DUEL.players[other & 1].lifePoints <= lifeChange[other]) {
        return 1;
    }
    copiesInHand = Ov002_CountInHand(side, DARK_ROOM_OF_NIGHTMARE);
    return (copiesInHand + Ov002_CountInDeck(side, DARK_ROOM_OF_NIGHTMARE)) == 0;
}
