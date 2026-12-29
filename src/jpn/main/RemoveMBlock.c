#include "../game/heap_ops.h"
#include "../game/library_objects.h"

/* Return the preceding block so the caller can insert a replacement after it. */
FndMBlock *RemoveMBlock(FndMBlockList *list, FndMBlock *block) {
    FndMBlock *prev = block->prev;
    FndMBlock *next = block->next;

    if (prev) {
        prev->next = next;
    } else {
        list->head = next;
    }
    if (next) {
        next->prev = prev;
    } else {
        list->tail = prev;
    }
    return prev;
}
