#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"

/* Only in the opponent's turn and with 1000 LP or less. Returns 2 when allowed, else 0. */
int Ov002_CanActivateLastTurn(Ov002Effect *effect) {
    unsigned int player = effect->player;
    int lifePoints = DUEL.players[player & 1].lifePoints;

    if (lifePoints > 1000) {
        return 0;
    }
    if (TURN.turnPlayer == player) {
        return 0;
    }
    return 2;
}
