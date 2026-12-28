#include <nnsys/snd_arc_info.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef struct SndArcPlayerInfo {
    u8 maxPlayableSequences;
    u8 pad1;
    u16 channelMask;
    int heapSize;
} SndArcPlayerInfo;

extern SndArcPlayerInfo *NNS_SndArcGetPlayerInfo(int idx);
extern void NNS_SndPlayerSetPlayableSeqCount(int idx, int v);
extern void NNS_SndPlayerSetAllocatableChannel(int idx, int arg);
struct SndHeap;
extern int NNS_SndPlayerCreateHeap(int groupIndex, struct SndHeap *pool, int size);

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
