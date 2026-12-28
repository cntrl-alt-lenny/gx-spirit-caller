#include "../game/ov002_chain.h"

/* The player must be at least 7000 life points behind. */
int Ov002_CanActivateSelfDestructButton(Ov002Effect *effect) {
    u32 player = effect->player;
    int own = player & 1;
    int other = (1 - player) & 1;

    if (DUEL.players[own].lifePoints + 7000 <= DUEL.players[other].lifePoints) {
        return 1;
    }
    return 0;
}
