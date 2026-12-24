#include "../game/ov004_core.h"

/* Are the consoles still connected, with another duel of the match to come? */
int Ov004_IsMatchRunning(void) {
    if (Link_IsConnected() != 0 && Wireless_GetActivity() == LINK_MATCH && gSharedState.duelResult == 0) {
        return 1;
    }
    return 0;
}
