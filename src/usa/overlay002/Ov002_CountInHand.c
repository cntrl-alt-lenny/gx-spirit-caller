#include "../game/ov002_duel.h"
#include "../game/ov002_card_search.h"

extern int Card_HasSameName(int first, int second);

/* Cards in the player's hand with the same name as cardId. */
int Ov002_CountInHand(int player, int cardId) {
    u32 i;
    int count = 0;

    i = count;

    if (i < gOv002_Duel.players[player & 1].handCount) {
        do {
            if (Card_HasSameName(gOv002_Duel.players[player & 1].hand[i].id, cardId) != 0) {
                count++;
            }
            i++;
        } while (i < gOv002_Duel.players[player & 1].handCount);
    }
    return count;
}
