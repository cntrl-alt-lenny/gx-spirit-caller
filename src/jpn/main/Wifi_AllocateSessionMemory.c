/* Allocates a cleared block with the session's allocator. The first argument is not used. */

#include "../game/wifi_link.h"

struct WifiSession;                 /* game/wifi_session.h */

void *Wifi_AllocateSessionMemory(int a, int b, int c) {
    return Wifi_AllocateClearedBlock(Wifi_GetSession(), b, c);
}
