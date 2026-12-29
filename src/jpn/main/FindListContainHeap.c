#include "../game/heap_ops.h"
#include "../game/library_objects.h"

FndList *FindListContainHeap(void *key) {
    FndList *root = &gRootHeapList;
    FndHeapHead *heap;

    heap = FindContainHeap(root, key);
    if (heap != 0) {
        /* The child list lies inside FndHeapHead.unk04 at heap offset 0xc. */
        root = (FndList *)((char *)heap + 0xc);
    }
    return root;
}
