#include "../game/wifi_link.h"
#include "../game/wifi_session.h"

int Wifi_HasOnlineFriend(void){
    LinkTask *p = Wifi_GetLinkTask();
    if (!p) {
        return 0;
    }
    return (p->friendOnline[0] != 0 || p->friendOnline[1] != 0) ? 1 : 0;
}
