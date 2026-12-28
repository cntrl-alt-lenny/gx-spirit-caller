#include <nitro/os_irq.h>
#include "../game/wifi_session.h"

void func_02032f74(WifiSession *session, int (*callback)(void)) {
    int irq = OS_DisableIrq();

    session->unkEd4 = callback;
    OS_RestoreIrq(irq);
}
