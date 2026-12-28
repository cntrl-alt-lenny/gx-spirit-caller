#include "../game/ov002_effect_steps.h"

extern void Ov002_QueueRemoveFromPlayOrSendToGrave(int player, int copy, int opposingEffect);
extern void Ov002_RequestShowOtherDeck(int player);
extern void Ov002_RequestCardListChoice(int player, int effectId, int value);
extern void Ov002_QueueDeckShuffle(int player);

/* The other player picks a card of their Deck to send to the Graveyard; it is removed from play
 * if it cannot go there. With no pick (a zero reply) the Deck is shown instead. */
int Ov002_ResolveSendDeckChoiceToGrave(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        Ov002_RequestCardListChoice(1 - effect->player, effect->id, 0);
        return 0x7f;
    case 0x7f:
        if (DUEL.replyValues[0] == 0) {
            return 0x7e;
        }
        Ov002_QueueRemoveFromPlayOrSendToGrave(1 - effect->player, DUEL.replyValues[1], 1);
        return 0x7d;
    case 0x7e:
        Ov002_RequestShowOtherDeck(effect->player);
        return 0x7d;
    case 0x7d:
        Ov002_QueueDeckShuffle(1 - effect->player);
        return 0;
    }
    return 0;
}
