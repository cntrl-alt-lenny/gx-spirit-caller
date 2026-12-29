/* NNS_FndCreateExpHeapEx: round [start, start + len) inward to 4 bytes; when at least
 * 0x4c bytes remain, hand the range (and flags) to InitExpHeap, else return 0. */
#include "../game/heap_ops.h"
#include "../game/library_objects.h"

void *NNS_FndCreateExpHeapEx(void *address, unsigned int len, unsigned short flags) {
    unsigned int start = (unsigned int)address;
    unsigned int end = (len + start) & ~3u;
    unsigned int s = (start + 3) & ~3u;
    if (s > end || end - s < 0x4c) {
        return 0;
    }
    return InitExpHeap((FndHeapHead *)s, (void *)end, flags);
}
