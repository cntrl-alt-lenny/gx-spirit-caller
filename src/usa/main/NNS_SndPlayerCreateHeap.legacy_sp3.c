#include <nnsys/fnd.h>

#include "../game/library_objects.h"

extern SndPlayerGroup gNNSi_SndPlayers[];
extern void PlayerHeapDisposeCallback(SndPlayerHeap *o);
extern void *NNS_SndHeapAlloc(SndHeap *heap, int size, SndHeapDisposeCallback dispose, int arg1,
    int arg2);
extern void *NNS_SndHeapCreate(char *ptr, int size);

int NNS_SndPlayerCreateHeap(int idx, SndHeap *pool, int size) {
    SndPlayerHeap *b;
    void *r;

    b = NNS_SndHeapAlloc(pool, size + 0x14, (SndHeapDisposeCallback)PlayerHeapDisposeCallback, 0, 0);
    if (b == 0) {
        return 0;
    }
    b->player = 0;
    b->groupNo = idx;
    b->heap = 0;
    r = NNS_SndHeapCreate((char *)b + 0x14, size);
    if (r == 0) {
        return 0;
    }
    b->heap = r;
    NNS_FndAppendListObject(&gNNSi_SndPlayers[idx].heapList, b);
    return 1;
}
