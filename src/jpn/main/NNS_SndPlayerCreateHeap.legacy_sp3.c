#include <nnsys/fnd.h>

struct Ent {
    char pad0[0xc];
    char list[0x18];
};
struct Blk {
    char pad0[8];
    void *f8;
    int fc;
    int f10;
};
extern struct Ent gNNSi_SndPlayers[];
extern void PlayerHeapDisposeCallback(void *o);
struct SndHeap;
extern struct Blk *NNS_SndHeapAlloc(struct SndHeap *heap, int size, int dispose, int p4, int p5);
extern void *NNS_SndHeapCreate(void *ptr, int size);

int NNS_SndPlayerCreateHeap(int idx, void *pool, int size) {
    struct Blk *b;
    void *r;

    b = NNS_SndHeapAlloc(pool, size + 0x14, (int)PlayerHeapDisposeCallback, 0, 0);
    if (b == 0) {
        return 0;
    }
    b->fc = 0;
    b->f10 = idx;
    b->f8 = 0;
    r = NNS_SndHeapCreate((char *)b + 0x14, size);
    if (r == 0) {
        return 0;
    }
    b->f8 = r;
    NNS_FndAppendListObject(gNNSi_SndPlayers[idx].list, b);
    return 1;
}
