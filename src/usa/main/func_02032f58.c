#include <nitro/os_irq.h>
#include "../game/wifi_session.h"

/* The function to call when the friend update finds a friend twice. */
void func_02032f58(WifiSession *session, void (*callback)(int, int)) {
    int irq = OS_DisableIrq();

    session->friendRemovedCallback = callback;
    OS_RestoreIrq(irq);
}
