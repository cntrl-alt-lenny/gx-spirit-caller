#include "../game/ov002_chain.h"

/* The effect's player is at least 2000 Life Points behind the other player. */
int Ov002_CanActivateFrozenSoul(Ov002Effect *effect) {
    int player = effect->player;
    int own = DUEL.players[player & 1].lifePoints;
    int other = DUEL.players[(1 - player) & 1].lifePoints;

    return own + 2000 <= other;
}
