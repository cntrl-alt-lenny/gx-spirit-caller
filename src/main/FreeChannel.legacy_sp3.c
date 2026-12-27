typedef struct Obj {
    char pad0[0x120];
    int f120;
} Obj;

extern void NNS_SndStrmFreeChannel(Obj *self);

void FreeChannel(Obj *o) {
    int c = o->f120;
    if (c == 0) {
        return;
    }
    o->f120 = c - 1;
    if (o->f120 != 0) {
        return;
    }
    NNS_SndStrmFreeChannel(o);
}
