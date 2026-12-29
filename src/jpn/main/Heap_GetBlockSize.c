#include "../game/heap_ops.h"
#include "../game/library_objects.h"

/* The size in bytes of a block from an exp heap; its header stands in front of the memory. */
int Heap_GetBlockSize(void *block) {
    return ((FndMBlock *)block - 1)->size;
}
