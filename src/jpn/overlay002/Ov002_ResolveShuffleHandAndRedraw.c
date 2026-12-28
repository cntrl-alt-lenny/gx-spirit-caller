#include "../game/ov002_effect_steps.h"

extern void Ov002_QueueMoveCopyHandToDeck(int player, int index, unsigned int flag);
extern void Ov002_QueueDeckShuffle(int player);
extern int Ov002_DrawCards(int player, int count);

int Ov002_ResolveShuffleHandAndRedraw(Ov002Effect *effect) {
    int side;

    switch (effect->id) {
    case DISTURBANCE_STRATEGY:
    case MIND_WIPE:
        side = 1 - effect->player;
        break;
    case RELOAD:
        side = effect->player;
        break;
    }
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        EFFECTS.targetIndex = 0;
        /* The die counter flags whether the other deck also needs shuffling. */
        EFFECTS.dieAttempt = 0;
    case 0x7f:
        if (DUEL.players[side & 1].handCount) {
            if (side != DUEL.players[side & 1].hand[0].player) {
                EFFECTS.dieAttempt = 1;
                if (effect->id != MIND_WIPE) {
                    EFFECTS.targetIndex++;
                }
            } else {
                EFFECTS.targetIndex++;
            }
            Ov002_QueueMoveCopyHandToDeck(side, 0, 1);
            return 0x7f;
        }
        return 0x7e;
    case 0x7e:
        Ov002_QueueDeckShuffle(side);
        if (EFFECTS.dieAttempt) {
            Ov002_QueueDeckShuffle(1 - side);
        }
        return 0x7d;
    case 0x7d:
        Ov002_DrawCards(side, EFFECTS.targetIndex);
        return 0x7c;
    }
    return 0;
}
