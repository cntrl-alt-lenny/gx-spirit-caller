#include "../game/ov002_duel.h"
#include "../game/ov002_piles.h"

/* Ov002_TakeDeckCardAt  takes a card out of the Deck */

/* Moves the top card of the Deck to the hand. Returns 0 if the Deck is empty. */
int Ov002_MoveDeckTopToHand(int player) {
    int word;
    int taken = Ov002_TakeDeckCardAt(player, 0, &word);
    if (taken == 0) {
        return taken;
    }
    return Ov002_AddToHand(player, (Ov002CardWord *)&word);
}
