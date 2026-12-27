#include <nnsys/fnd.h>

struct Ent {
    char pad0[0xc];
    int list[6];
};
struct Link {
    int pad0;
    int pad4;
    int f8;
};
struct Obj {
    int f0;
    int f4;
    int *f8;
    struct Link *fc;
    int f10;
};
extern struct Ent data_021a4cb4[];
extern void NNS_SndHeapDestroy(int *p);

void PlayerHeapDisposeCallback(struct Obj *o) {
    struct Link *l;

    if (o->f8 == 0) {
        return;
    }
    NNS_SndHeapDestroy(o->f8);
    l = o->fc;
    if (l != 0) {
        l->f8 = 0;
        return;
    }
    NNS_FndRemoveListObject(data_021a4cb4[o->f10].list, o);
}
