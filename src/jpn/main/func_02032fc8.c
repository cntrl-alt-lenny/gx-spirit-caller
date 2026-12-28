#include <nitro/os_irq.h>
#include "../game/wifi_session.h"

void Wifi_SetLoginCallback(WifiSession *session, WifiLoginCallback callback) {
    int irq = OS_DisableIrq();

    session->loginCallback = callback;
    OS_RestoreIrq(irq);
}
