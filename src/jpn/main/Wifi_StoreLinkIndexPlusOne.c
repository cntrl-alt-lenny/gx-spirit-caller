#include "../game/wifi_link.h"
#include "../game/wifi_session.h"

/* Store the index plus one so index zero has a non-zero entry. */

void Wifi_StoreLinkIndexPlusOne(int p, int idx) {
    LinkTask *r = Wifi_GetLinkTask();
    if (r != 0) {
        unsigned char *t = r->sameFriend + p;
        *t = (unsigned char)(idx + 1);
    }
}
