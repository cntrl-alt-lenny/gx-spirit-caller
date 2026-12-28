#include "../game/ov002_effect_steps.h"

#define SHUFFLE_BOTH EFFECTS.dieAttempt

extern void Ov002_QueueMoveCopyHandToDeck(int player, int index, unsigned int onTop);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_DrawCards(int player, int count);

/* Shuffle both Decks if the opponent returned a card belonging to the other player. */
int Ov002_ResolveHeavySlump(Ov002Effect *effect) {
    int opponent = 1 - effect->player;
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        SHUFFLE_BOTH = 0;
        /* fall through */
    case 0x7f: {
        if (DUEL.players[opponent & 1].handCount != 0) {
            if (opponent != DUEL.players[opponent & 1].hand[0].player) {
                SHUFFLE_BOTH = 1;
            }
            Ov002_QueueMoveCopyHandToDeck(opponent, 0, 1);
            return 0x7f;
        }
        return 0x7e;
    }
    case 0x7e:
        Ov002_QueueDeckShuffle(opponent);
        if (SHUFFLE_BOTH != 0) {
            Ov002_QueueDeckShuffle(1 - opponent);
        }
        return 0x7d;
    case 0x7d:
        Ov002_DrawCards(opponent, 2);
        return 0;
    default:
        return 0;
    }
}
