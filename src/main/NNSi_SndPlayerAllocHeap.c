#include <nnsys/fnd.h>

struct Ent {
    char pad0[0xc];
    int list[6];
};
struct Q {
    int f0;
    int f4;
    struct Q *f8;
    struct Q *fc;
};
extern struct Ent gNNSi_SndPlayers[];
extern void NNS_SndHeapClear(struct Q * p);

struct Q *NNSi_SndPlayerAllocHeap(int idx, struct Q * o) {
    struct Ent *e = &gNNSi_SndPlayers[idx];
    struct Q *n = NNS_FndGetNextListObject(e->list, 0);

    if (n == 0) {
        return 0;
    }
    NNS_FndRemoveListObject(e->list, n);
    n->fc = o;
    o->f8 = n;
    NNS_SndHeapClear(n->f8);
    return n->f8;
}
