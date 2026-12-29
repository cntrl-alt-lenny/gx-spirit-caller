#include "../game/sequence_player.h"
#include "../game/sound_files.h"
#include <nnsys/fnd.h>

#include "../game/library_objects.h"

extern SndPlayerGroup gNNSi_SndPlayers[];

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
