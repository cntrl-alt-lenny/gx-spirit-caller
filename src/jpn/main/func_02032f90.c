#include <nitro/os_irq.h>
#include "../game/wifi_session.h"

void Wifi_SetRatingCallback(WifiSession *session, int (*callback)(int candidate)) {
    int irq = OS_DisableIrq();

    session->ratingCallback = callback;
    OS_RestoreIrq(irq);
}
