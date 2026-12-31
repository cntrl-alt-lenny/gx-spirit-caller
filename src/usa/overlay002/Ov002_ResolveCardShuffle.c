#include "../game/ov002_chain.h"
#include "../game/ov002_queue_moves.h"

/* targets[2] is the chosen option: 1 shuffles the player's own deck, 2 the opponent's. */
int Ov002_ResolveCardShuffle(Ov002Effect *effect) {
    switch (effect->targets[2]) {
    case 1: {
        u32 player = effect->player;

        if (DUEL.players[player & 1].deckCount != 0) {
            Ov002_QueueDeckShuffle(player);
        }
        break;
    }
    case 2: {
        u32 player = 1 - effect->player;

        if (DUEL.players[player & 1].deckCount != 0) {
            Ov002_QueueDeckShuffle(player);
        }
        break;
    }
    }
    return 0;
}
