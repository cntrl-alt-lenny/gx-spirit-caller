#include "../game/library_objects.h"

extern FndList gRootHeapList;
extern FndHeapHead *FindContainHeap(FndList *node, void *key);

FndList *FindListContainHeap(void *key) {
    FndList *root = &gRootHeapList;
    FndHeapHead *r;

    r = FindContainHeap(root, key);
    if (r != 0) {
        root = (FndList *)((char *)r + 0xc);
    }
    return root;
}
