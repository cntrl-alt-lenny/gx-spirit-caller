#include "../game/ov002_effect.h"
#include "../game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern int Ov002_CountInHand(int player, int cardId);
extern int Ov002_CountInDeck(int player, int cardId);
extern void Ov002_ComputeEffectLifePointChanges(Ov002Effect *self, int *out);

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
