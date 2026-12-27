#include <nnsys/snd_arc_info.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef struct Rec {
    u8 n;
    u8 pad1;
    u16 h2;
    int f4;
} Rec;

extern Rec *NNS_SndArcGetPlayerInfo(int idx);
extern void NNS_SndPlayerSetPlayableSeqCount(int idx, int v);
extern void NNS_SndPlayerSetAllocatableChannel(int idx, int v);
extern int NNS_SndPlayerCreateHeap(int idx, int pool, int size);

int NNS_SndArcPlayerSetup(int arg) {
    int i;
    Rec *r;
    int j;

    NNS_SndArcGetCurrent();
    for (i = 0; i < 0x20; i++) {
        r = NNS_SndArcGetPlayerInfo(i);
        if (r != 0) {
            NNS_SndPlayerSetPlayableSeqCount(i, r->n);
            NNS_SndPlayerSetAllocatableChannel(i, r->h2);
            if (r->f4 != 0 && arg != 0) {
                for (j = 0; j < r->n; j++) {
                    if (NNS_SndPlayerCreateHeap(i, arg, r->f4) == 0) {
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}
