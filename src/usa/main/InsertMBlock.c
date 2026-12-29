/* InsertMBlock: doubly-linked insert-after `a2` (or at head of `a0`); patch
 * neighbour f8/f12 links; return n. */
#include "../game/heap_ops.h"
#include "../game/library_objects.h"

FndMBlock *InsertMBlock(FndMBlockList *head, FndMBlock *block, FndMBlock *previous) {
    FndMBlock *next;

    block->prev = previous;
    if (previous) {
        next = previous->next;
        previous->next = block;
    } else {
        next = head->head;
        head->head = block;
    }
    block->next = next;
    if (next) {
        next->prev = block;
    } else {
        head->tail = block;
    }
    return block;
}
