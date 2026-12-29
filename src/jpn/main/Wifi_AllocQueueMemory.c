/* Wifi_AllocQueueMemory: thunk — `Memory_AllocForGroup` with r2 = 3. */

#include "../game/memory.h"
#include "../game/wifi_link.h"

void *Wifi_AllocQueueMemory(int a, int b) {
    return Memory_AllocForGroup(a, b, 3);
}
