#include "../game/datagrams.h"

extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);

extern char gGt2CallbackFileName[];
extern char data_02101414[];

int Gt2_NotifyPingTime(Gt2Connection *self, int arg1) {
    if (self == 0) {
        Assert_Fail(data_02101414, gGt2CallbackFileName, 0, 0xd9);
    }
    if (self == 0) return 1;

    if (self->callbacks.pinged == 0) return 1;

    self->useCount += 1;
    self->socket->useCount += 1;

    self->callbacks.pinged(self, arg1);

    self->useCount -= 1;
    self->socket->useCount -= 1;

    if (self->socket->isFreePending == 0) goto L_a78;
    if (self->socket->useCount != 0) goto L_a78;

    Gt2_FreeSocket(self->socket);
    return 0;
L_a78:
    return 1;
}
