#include "../game/ov002_effect_steps.h"

extern void Ov002_RequestRandomHandChoice(int player, int removeCount);
extern void Ov002_QueueMoveCopyHandToDeck(int player, int index, unsigned int onTop);
extern void Ov002_QueueDeckShuffle(int player);

/* A random card of the other player's hand goes to the deck of its owner, which is shuffled. */
int Ov002_ResolveShuffleRandomHandCardIntoDeck(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN: {
        int other = 1 - effect->player;

        if (DUEL.players[other & 1].handCount == 0) {
            return 0;
        }
        Ov002_RequestRandomHandChoice(other, 0);
        return 0x7f;
    }
    case 0x7f: {
        int other = 1 - effect->player;
        u16 handIndex = DUEL.replyValues[0];
        int owner = DUEL.players[other & 1].hand[handIndex].player;

        Ov002_QueueMoveCopyHandToDeck(other, handIndex, 1);
        Ov002_QueueDeckShuffle(owner);
        return 0;
    }
    }
    return 0;
}
