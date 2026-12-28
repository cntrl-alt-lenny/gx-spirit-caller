#include "../game/network_text.h"

#include "../game/datagrams.h"

#include <runtime/string.h>

extern int Gs_GetMilliseconds(void);
extern int Gt2_NotifyPingTime(Gt2Connection *self, int roundTripMs);
extern void *__memcpy(void *dest, const void *src, unsigned long size);

int Gt2_HandleTimeReply(Gt2Connection *self, unsigned char *message, int len) {
    int sentTime;
    if (self->callbacks.pinged == 0) {
        return 1;
    }
    if (len != 8) {
        return 1;
    }
    if (memcmp(message, gGt2TimeMessageTag, 4) != 0) {
        return 1;
    }
    __memcpy(&sentTime, message + 4, sizeof(sentTime));
    return Gt2_NotifyPingTime(self, Gs_GetMilliseconds() - sentTime) != 0;
}

