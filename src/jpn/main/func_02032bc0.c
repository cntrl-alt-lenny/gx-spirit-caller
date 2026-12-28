#include "../game/wifi_session.h"

/* Given to the friend library with func_020329c4: hands its first two values on to the game's
 * callback at 0xef4, if one is set.
 * It is kept as DwcFriendsWork.unk54. */
void func_02032bc0(int a, int b, void *session, int unused) {
    void (*callback)(int, int) = ((WifiSession *)session)->unkEf4;

    if (callback != 0) {
        callback(a, b);
    }
}
