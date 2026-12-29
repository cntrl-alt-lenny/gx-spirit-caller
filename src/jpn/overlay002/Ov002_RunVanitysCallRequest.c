#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"

extern int Card_IsNegationException12D3Or147E(int card);

int Ov002_RunVanitysCallRequest(int unusedPlayer, int linkCount) {
    int i = linkCount - 1;
    if (i >= 0) {
        Ov002Effect *link = &LINKS[i];
        do {
            if (Card_IsNegationException12D3Or147E(link->id) == 0) {
                link->activationNegated = 1;
                link->effectNegated = link->activationNegated;
                link->sendToGrave = link->effectNegated;
            }
            link--;
            i--;
        } while (i >= 0);
    }
    return 1;
}
