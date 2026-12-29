#include <nitro/os_irq.h>

#include "../game/wifi_session.h"

/* Takes over a DwcUserData, as it was saved. Always returns 0. */
int Wifi_SetUserRecord(WifiSession *session, const DwcUserData *userData) {
    int irq = OS_DisableIrq();

    MI_CpuCopyBytes(userData, &session->player.userData, sizeof(DwcUserData));
    OS_RestoreIrq(irq);
    return 0;
}
