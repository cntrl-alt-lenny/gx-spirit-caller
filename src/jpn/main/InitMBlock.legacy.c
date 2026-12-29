#include "../game/heap_ops.h"
#include "../game/library_objects.h"

/* Writes a block header over the region [region[0], region[1]). */
FndMBlock *InitMBlock(void **region, int signature) {
    FndMBlock *block = (FndMBlock *)region[0];

    block->signature = signature;
    block->attribute = 0;
    block->size = (int)region[1] - (int)(block + 1);
    block->prev = 0;
    block->next = 0;
    return block;
}
