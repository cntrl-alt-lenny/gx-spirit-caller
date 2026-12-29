#include "../game/peer_socket.h"
#include "../game/datagrams.h"

extern char gGt2CallbackFileName[];
extern char gGt2CallbackConnectionAssertText[];

int Gt2_NotifyPingTime(Gt2Connection *self, int roundTripMs) {
    if (self == 0) {
        Assert_Fail(gGt2CallbackConnectionAssertText, gGt2CallbackFileName, 0, 217);
    }
    if (self == 0) {
        return 1;
    }

    if (self->callbacks.pinged == 0) {
        return 1;
    }

    self->useCount += 1;
    self->socket->useCount += 1;

    self->callbacks.pinged(self, roundTripMs);

    self->useCount -= 1;
    self->socket->useCount -= 1;

    if (self->socket->isFreePending != 0 && self->socket->useCount == 0) {
        Gt2_FreeSocket(self->socket);
        return 0;
    }
    return 1;
}
