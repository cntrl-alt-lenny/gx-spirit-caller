#include <nitro/os_irq.h>
#include "../game/wifi_session.h"

/* The function to call with data from another player. */
void Wifi_SetReceiveCallback(WifiSession *session, void (*callback)(int, unsigned char *, unsigned int)) {
    int irq = OS_DisableIrq();

    session->receiveCallback = callback;
    OS_RestoreIrq(irq);
}
