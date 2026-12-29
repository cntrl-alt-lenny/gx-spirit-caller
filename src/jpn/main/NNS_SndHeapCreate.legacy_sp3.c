#include "../game/heap_ops.h"
#include "../game/sequence_player.h"
#include "../game/library_objects.h"

/* Reserve the aligned header first. The remaining space holds the frame heap. */
void *NNS_SndHeapCreate(char *ptr, int size) {
    char *end = ptr + size;
    char *aligned = (char *)(((int)ptr + 3) & ~3);
    unsigned int available;
    void *heap;

    if (aligned > end) {
        return 0;
    }

    available = end - aligned;
    if (available < sizeof(SndHeap)) {
        return 0;
    }

    heap = NNS_FndCreateFrmHeapEx(aligned + sizeof(SndHeap), available - sizeof(SndHeap), 0);
    if (heap == 0) {
        return 0;
    }

    if (InitHeap((SndHeap *)aligned, heap) != 0) {
        return aligned;
    }

    NNS_FndDestroyFrmHeap(heap);
    return 0;
}
