/* Sound_AllocateArchiveBlock: takes memory from a heap: `size` + 32, rounded up to a multiple of 32. A negative
 * alignment takes it from the end. */
#include "../game/sound.h"
#include <nnsys/fnd_heap.h>

void *Sound_AllocateArchiveBlock(void *heap, int size, int alignment) {
    return NNS_FndAllocFromExpHeapEx(heap, (size + 0x3f) & ~0x1f, alignment);
}
