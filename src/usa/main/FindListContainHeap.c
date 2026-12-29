#include "../game/heap_ops.h"
#include "../game/library_objects.h"

FndList *FindListContainHeap(void *key) {
    FndList *root = &gRootHeapList;
    FndHeapHead *heap;

    heap = FindContainHeap(root, key);
    if (heap != 0) {
        root = &heap->children;
    }
    return root;
}
