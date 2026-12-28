#include <nitro/os_irq.h>
#include "../game/wifi_session.h"

/* The function to call when a connection was closed. */
void Wifi_SetDisconnectCallback(WifiSession *session, WifiClosedCallback callback) {
    int irq = OS_DisableIrq();

    session->closedCallback = callback;
    OS_RestoreIrq(irq);
}
