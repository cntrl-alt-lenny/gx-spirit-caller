#include <nnsys/snd_arc_info.h>

typedef unsigned char u8;
typedef unsigned short u16;
struct R {
    char pad0[4];
    u16 f4;
    char pad6[2];
    u8 f8;
    u8 f9;
};
extern int StartSeq(void *o, int idx, int a2, int id, struct R * r, int a5);

int NNS_SndArcPlayerStartSeqEx(void *handle, int slot, int a2, int a3, int a4) {
    struct R *r = NNS_SndArcGetSeqInfo(a4);

    if (r == 0) {
        return 0;
    }
    if (a3 < 0) {
        a3 = r->f8;
    }
    if (a2 < 0) {
        a2 = r->f4;
    }
    if (slot < 0) {
        slot = r->f9;
    }
    return StartSeq(handle, slot, a2, a3, r, a4);
}
