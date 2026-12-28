#include "../game/ov002_duel.h"

extern int Ov002_TakeDeckCardAt(int player, unsigned int index, int *out); /* takes a card out of the Deck */
extern int Ov002_AddToHand(int player, const Ov002CardWord *card);

/* Moves the top card of the Deck to the hand. Returns 0 if the Deck is empty. */
int Ov002_MoveDeckTopToHand(int arg0) {
    int local;
    int r = Ov002_TakeDeckCardAt(arg0, 0, &local);
    if (r == 0)
        return r;
    return Ov002_AddToHand(arg0, (Ov002CardWord *)&local);
}
