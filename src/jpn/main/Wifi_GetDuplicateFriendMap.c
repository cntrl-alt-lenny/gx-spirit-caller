#include "../game/wifi_link.h"
#include "../game/wifi_session.h"


unsigned char *Wifi_GetDuplicateFriendMap(void) {
    LinkTask *r = Wifi_GetLinkTask();
    if (r == 0) {
        return 0;
    }
    return r->sameFriend;
}
