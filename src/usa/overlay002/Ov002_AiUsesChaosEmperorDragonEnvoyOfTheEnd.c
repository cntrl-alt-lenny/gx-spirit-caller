#include "../game/ov002_ai.h"

extern int Ov002_CountFieldCardsIncludingBattle(int player);

int Ov002_AiUsesChaosEmperorDragonEnvoyOfTheEnd(Ov002Effect *effect) {
    int opponent;
    int cardCount;
    int firstFieldCount = Ov002_CountFieldCardsIncludingBattle(0);

    cardCount = Ov002_CountFieldCardsIncludingBattle(1);
    opponent = (1 - effect->player) & 1;
    cardCount = firstFieldCount + cardCount + DUEL.players[0].handCount + DUEL.players[1].handCount;
    return DUEL.players[opponent].lifePoints <= cardCount * 300;
}
