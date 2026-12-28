#include "../game/ov002_ai.h"

extern int Ov002_AiAcceptsFieldDuplicate(Ov002Effect *effect, Ov002Effect *previous);

/* Category 0 is the card itself. Its other effect is used with fewer than 20 cards in the deck. */
int Ov002_AiUsesArchfiendsOath(Ov002Effect *effect, Ov002Effect *previous) {
    if (effect->category == 0) {
        return Ov002_AiAcceptsFieldDuplicate(effect, previous);
    }
    return DUEL.players[effect->player & 1].deckCount < 20;
}
