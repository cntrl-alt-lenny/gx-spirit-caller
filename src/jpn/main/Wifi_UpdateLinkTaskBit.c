#include "../game/wifi_session.h"

extern LinkTask *Wifi_GetLinkTask(void);

/* The callback for a friend's status; ignores the location. */
void Wifi_UpdateLinkTaskBit(int idx, int set, char *location) {
    LinkTask *f = Wifi_GetLinkTask();

    if (f == 0) {
        return;
    }
    if (set != 0) {
        f->friendOnline[idx / 32] |= 1 << (idx % 32);
    } else {
        f->friendOnline[idx / 32] &= ~(1 << (idx % 32));
    }
}
