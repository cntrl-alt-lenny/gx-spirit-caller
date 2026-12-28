#include <nitro/os_irq.h>
#include "../game/wifi_session.h"

/* The function to call when the session meets its first error. */
void Wifi_SetErrorCallback(WifiSession *session, WifiErrorCallback callback) {
    int irq = OS_DisableIrq();

    session->errorCallback = callback;
    OS_RestoreIrq(irq);
}
