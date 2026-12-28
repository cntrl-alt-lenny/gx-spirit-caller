#include <nitro/os_irq.h>

#include "../game/wifi_session.h"

/* Copies the player's DwcUserData, to be saved. Always returns 0. */
int Wifi_GetUserRecord(WifiSession *session, DwcUserData *userData) {
    int irq = OS_DisableIrq();

    func_02094688(&session->player.userData, userData, sizeof(DwcUserData));
    OS_RestoreIrq(irq);
    return 0;
}
