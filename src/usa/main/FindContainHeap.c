#include "../game/heap_ops.h"
#include <nnsys/fnd.h>

#include "../game/library_objects.h"

FndHeapHead *FindContainHeap(FndList *node, void *key) {
    void *address;
    FndList *root;
    FndHeapHead *heap;

    address = key;
    root = node;
    heap = NNS_FndGetNextListObject(node, 0);
    while (heap != 0) {
        if ((unsigned int)heap->start <= (unsigned int)address && (unsigned int)address < (unsigned int)heap->end) {
            /* The child list lies inside FndHeapHead.unk04 at heap offset 0xc. */
            FndHeapHead *child = FindContainHeap((FndList *)((char *)heap + 0xc), address);

            if (child == 0) {
                child = heap;
            }
            return child;
        }
        heap = NNS_FndGetNextListObject(root, heap);
    }
    return 0;
}
