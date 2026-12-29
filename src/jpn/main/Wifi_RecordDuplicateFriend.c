#include "../game/wifi_link.h"
#include "../game/wifi_session.h"

/* Store the duplicate friend index plus one, keeping zero for no duplicate. */

void Wifi_RecordDuplicateFriend(int friendIndex, int duplicateIndex) {
    LinkTask *r = Wifi_GetLinkTask();
    if (r != 0) {
        unsigned char *t = r->sameFriend + friendIndex;
        *t = (unsigned char)(duplicateIndex + 1);
    }
}
