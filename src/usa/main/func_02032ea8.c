#include <nitro/os_irq.h>
#include "../game/wifi_session.h"

int Wifi_SetFriendKey(WifiSession *session, int index, const DwcRecord *key) {
    int irq = OS_DisableIrq();

    MI_CpuCopyBytes(key, &session->player.friends[index], sizeof(DwcRecord));
    OS_RestoreIrq(irq);
    return 0;
}
