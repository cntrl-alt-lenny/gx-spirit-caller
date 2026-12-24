/* Ov002_ShouldOpenHand: sequential guard chain over Ov002_CountActiveCardsOf /
 * Ov002_CountActiveCards, gated by the opponent index and D016C's rand_state. */
#include "ov002_core.h"

extern int Ov002_CountActiveCardsOf(int player, int code, int arg);
extern int Ov002_CountActiveCards(int code);

int Ov002_ShouldOpenHand(int player) {
    int other = 1 - player;

    if (Ov002_CountActiveCardsOf(other, 0x137b, -1) != 0)
        return 1;
    if (Ov002_CountActiveCards(0x1340) != 0)
        return 1;
    if (Ov002_CountActiveCardsOf(other, 0x17e7, -1) != 0)
        return 1;
    if (player == D016C->f_cec) {
        if (Ov002_CountActiveCards(0x135e) != 0)
            return 1;
    }
    return 0;
}
