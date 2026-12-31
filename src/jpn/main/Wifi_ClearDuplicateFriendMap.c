#include "../game/wifi_link.h"
#include "../game/wifi_session.h"


#include <nitro/mi.h>

void Wifi_ClearDuplicateFriendMap(void) {
    LinkTask *p = Wifi_GetLinkTask();
    if (p == 0) {
        return;
    }
    MI_CpuFill8(p->sameFriend, 0, sizeof(p->sameFriend));
}
