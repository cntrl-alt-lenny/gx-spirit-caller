/* Link_AllocMemory: thunk — `Memory_AllocForGroup` with r2 = 0. */

#include "../game/memory.h"
#include "../game/wifi_link.h"

void *Link_AllocMemory(int size, int alignment) {
    return Memory_AllocForGroup(size, alignment, 0);
}
