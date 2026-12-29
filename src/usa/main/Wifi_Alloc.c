/* WifiSession.alloc of the game's session. */
#include "../game/memory.h"
#include "../game/wifi_link.h"

void *Wifi_Alloc(int size, int align) {
    return Memory_AllocForGroup(size, align, 3);
}
