#include "../game/datagrams.h"

#include <runtime/string.h>

extern int Gs_GetMilliseconds(void);
extern int Gt2_NotifyPingTime(Gt2Connection *self, int arg1);
extern unsigned char gGt2TimeMessageTag[];
extern void *__memcpy(void *dest, const void *src, unsigned long size);

int Gt2_HandleTimeReply(Gt2Connection *self, unsigned char *p, int len) {
    int value;
    if (self->callbacks.pinged == 0) return 1;
    if (len != 8) return 1;
    if (memcmp(p, gGt2TimeMessageTag, 4) != 0) return 1;
    __memcpy(&value, p + 4, 4);
    return Gt2_NotifyPingTime(self, Gs_GetMilliseconds() - value) != 0;
}

