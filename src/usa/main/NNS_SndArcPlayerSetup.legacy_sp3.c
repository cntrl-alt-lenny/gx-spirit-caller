#include "../game/sequence_player.h"
#include <nnsys/snd_arc_info.h>

typedef unsigned char u8;
typedef unsigned short u16;
extern SndArcPlayerInfo *NNS_SndArcGetPlayerInfo(int idx);
struct SndHeap;

/* When a heap is supplied, reserve one block per playable sequence for each group. */
int NNS_SndArcPlayerSetup(struct SndHeap *heap) {
    int i;
    SndArcPlayerInfo *info;
    int j;

    NNS_SndArcGetCurrent();
    for (i = 0; i < 32; i++) {
        info = NNS_SndArcGetPlayerInfo(i);
        if (info != 0) {
            NNS_SndPlayerSetPlayableSeqCount(i, info->maxPlayableSequences);
            NNS_SndPlayerSetAllocatableChannel(i, info->channelMask);
            if (info->heapSize != 0 && heap != 0) {
                for (j = 0; j < info->maxPlayableSequences; j++) {
                    if (NNS_SndPlayerCreateHeap(i, heap, info->heapSize) == 0) {
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}
