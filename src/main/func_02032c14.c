#include "game/wifi_session.h"

/* Forward the two values from the friend library if the session has a callback. */
void func_02032c14(int a, int b, void *session, int unused) {
    void (*callback)(int, int) = ((WifiSession *)session)->unkEf4;

    if (callback != 0) {
        callback(a, b);
    }
}
