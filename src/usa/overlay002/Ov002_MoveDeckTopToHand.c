#include "../game/ov002_duel.h"

extern int Ov002_TakeDeckCardAt(int player, unsigned int index, int *out); /* takes a card out of the Deck */
extern int Ov002_AddToHand(int player, const Ov002CardWord *card);

/* Moves the top card of the Deck to the hand. Returns 0 if the Deck is empty. */
int Ov002_MoveDeckTopToHand(int player) {
    int word;
    int taken = Ov002_TakeDeckCardAt(player, 0, &word);
    if (taken == 0) {
        return taken;
    }
    return Ov002_AddToHand(player, (Ov002CardWord *)&word);
}
