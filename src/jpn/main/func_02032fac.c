#include <nitro/os_irq.h>
#include "../game/wifi_session.h"

/* The function to call when a friend's status changes. */
void Wifi_SetFriendStatusCallback(WifiSession *session, WifiFriendStatusCallback callback) {
    int irq = OS_DisableIrq();

    session->friendStatusCallback = callback;
    OS_RestoreIrq(irq);
}
