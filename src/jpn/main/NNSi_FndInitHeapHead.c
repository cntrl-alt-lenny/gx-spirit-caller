/* Add the new heap to its enclosing heap or to the root list. */

#include "../game/os_state.h"
#include "../game/heap_ops.h"
#include <nnsys/fnd.h>
#include "../game/library_objects.h"

struct FndList;

void NNSi_FndInitHeapHead(FndHeapHead *heap, int tag, void *start, void *end,
    unsigned short flags) {

    heap->signature = tag;
    heap->start = start;
    heap->end = end;
    heap->optionWord = 0;
    heap->option = 0;
    heap->optionWord |= (flags & 0xff);

    NNS_FndInitList(&heap->children, 4);

    if (gRootHeapListInitialised == 0) {
        NNS_FndInitList(&gRootHeapList, 4);
        gRootHeapListInitialised = 1;
    }

    NNS_FndAppendListObject(FindListContainHeap(heap), heap);
}
