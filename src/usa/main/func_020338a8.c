#include <nitro/os_irq.h>

#include "../game/wifi_session.h"

extern int Dwc_GetPlayerCount(void);

/* 1 in a match with at least one other player, else 0. */
int Wifi_IsMatchConnected(WifiSession *session) {
    int irq;
    int isFound;                /* a variable of its own: the original makes the 0 or 1 first */
    int result = 1;

    irq = OS_DisableIrq();
    isFound = (session->flags & SESSION_MATCH_FOUND) ? 1 : 0;
    if (isFound == 0) {
        result = 0;
    } else {
        if (Dwc_GetPlayerCount() <= 1) {
            result = 0;
        }
    }
    OS_RestoreIrq(irq);
    return result;
}
