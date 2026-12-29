#include "../game/heap_ops.h"
#include "../game/library_objects.h"

/* Sets the group of an exp heap; its next blocks get the low byte of it. Returns the old one. */
unsigned short Heap_SetAllocationGroup(FndHeapHead *heap, unsigned short group) {
    FndExpHeapBody *body = (FndExpHeapBody *)(heap + 1);
    unsigned short oldGroup = body->groupId;

    body->groupId = group;
    return oldGroup;
}
