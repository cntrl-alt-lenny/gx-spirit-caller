#include <nitro/os_irq.h>
#include "../game/wifi_session.h"

void Wifi_SetValueCallback(WifiSession *session, int (*callback)(void)) {
    int irq = OS_DisableIrq();

    session->valueCallback = callback;
    OS_RestoreIrq(irq);
}
