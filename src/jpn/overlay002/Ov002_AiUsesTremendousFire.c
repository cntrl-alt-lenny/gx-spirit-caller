#include "../game/ov002_ai.h"

/* Yes if the opponent has fewer life points than the computer has plus 500. */
int Ov002_AiUsesTremendousFire(Ov002Effect *effect) {
    int player = effect->player;
    int opponent = 1 - player;
    int ownLife, opponentLife;

    player &= 1;
    opponent &= 1;
    ownLife = DUEL.players[player].lifePoints;
    opponentLife = DUEL.players[opponent].lifePoints;
    return opponentLife < ownLife + 500;
}
