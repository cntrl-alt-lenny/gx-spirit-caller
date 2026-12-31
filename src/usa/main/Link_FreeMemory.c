#include "../game/memory.h"
#include "../game/wifi_link.h"

void Link_FreeMemory(void *p) {
    if (p == 0) {
        return;
    }
    Memory_FreeBlock(p);
}
