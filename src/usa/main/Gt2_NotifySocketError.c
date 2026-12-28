#include "../game/datagrams.h"

extern char gGt2SocketAssertText[];
extern char gGt2CallbackFileName[];
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);

int Gt2_NotifySocketError(Gt2Socket *self) {
    if (self == 0) {
        Assert_Fail(gGt2SocketAssertText, gGt2CallbackFileName, 0, 0x1b);
    }
    if (self == 0) {
        return 1;
    }
    if (self->failed == 0) {
        return 1;
    }
    self->useCount += 1;
    self->failed(self);
    self->useCount -= 1;
    if (self->isFreePending != 0 && self->useCount == 0) {
        Gt2_FreeSocket(self);
        return 0;
    }
    return 1;
}
