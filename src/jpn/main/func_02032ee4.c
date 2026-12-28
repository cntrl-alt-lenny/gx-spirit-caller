#include <nitro/os_irq.h>
#include "../game/wifi_session.h"

int Wifi_GetFriendKey(WifiSession *session, int index, DwcRecord *key) {
    int irq = OS_DisableIrq();

    func_02094688(&session->player.friends[index], key, sizeof(DwcRecord));
    OS_RestoreIrq(irq);
    return 0;
}
