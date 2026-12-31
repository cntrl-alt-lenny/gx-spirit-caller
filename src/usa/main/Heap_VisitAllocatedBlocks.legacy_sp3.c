/* Save the next link before handing the block to the callback. */

#include "../game/heap_ops.h"
#include "../game/library_objects.h"

void Heap_VisitAllocatedBlocks(FndHeapHead *head, void (*fn)(void *block, void *heap, int group), int arg) {
    FndExpHeapBody *body = (FndExpHeapBody *)(head + 1);
    FndMBlock *n = body->usedList.head;
    if (n == 0) {
        return;
    }
    do {
        FndMBlock *next = n->next;
        fn(n + 1, head, arg);
        n = next;
    } while (n != 0);
}
