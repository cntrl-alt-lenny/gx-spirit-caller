/* Wifi_Free: minimal pass-through thunk to Memory_FreeBlock. */

#include "../game/memory.h"
#include "../game/wifi_link.h"

void Wifi_Free(void *p) {
    Memory_FreeBlock(p);
}
