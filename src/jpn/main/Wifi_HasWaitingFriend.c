#include "../game/wifi_session.h"

extern LinkTask *Wifi_GetLinkTask(void);
int Wifi_HasWaitingFriend(void){
    LinkTask *p = Wifi_GetLinkTask();
    if (!p) return 0;
    return (p->friendOnline[0] != 0 || p->friendOnline[1] != 0) ? 1 : 0;
}
