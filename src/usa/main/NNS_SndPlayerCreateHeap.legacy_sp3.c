#include <nnsys/fnd.h>

#include "../game/library_objects.h"

extern SndPlayerGroup gNNSi_SndPlayers[];
extern void PlayerHeapDisposeCallback(SndPlayerHeap *o);
extern void *NNS_SndHeapAlloc(SndHeap *heap, int size, SndHeapDisposeCallback dispose,
    int disposeArg1, int disposeArg2);
extern void *NNS_SndHeapCreate(char *ptr, int size);

int NNS_SndPlayerCreateHeap(int groupIndex, SndHeap *pool, int size) {
    SndPlayerHeap *playerHeap;
    void *heap;

    playerHeap = NNS_SndHeapAlloc(pool, size + sizeof(*playerHeap),
        (SndHeapDisposeCallback)PlayerHeapDisposeCallback, 0, 0);
    if (playerHeap == 0) {
        return 0;
    }
    playerHeap->player = 0;
    playerHeap->groupNo = groupIndex;
    playerHeap->heap = 0;
    heap = NNS_SndHeapCreate((char *)(playerHeap + 1), size);
    if (heap == 0) {
        return 0;
    }
    playerHeap->heap = heap;
    NNS_FndAppendListObject(&gNNSi_SndPlayers[groupIndex].heapList, playerHeap);
    return 1;
}
