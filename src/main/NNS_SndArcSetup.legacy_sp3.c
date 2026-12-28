#include <nitro/fs.h>

typedef struct Obj {
    char pad0[0x10];
    int off10;
    int len14;
    int off18;
    int len1c;
    int off20;
    int len24;
    char pad28[0xc];
    char strm[0x50];
    void *p84;
    void *p88;
    void *p8c;
} Obj;

extern void *NNS_SndHeapAlloc(void *self, int size, void *cb, void *obj, int z);
extern void SymbolDisposeCallback(void *memory, int size, int arc, int unused);
extern void FatDisposeCallback(void *memory, int size, int arc, int unused);
extern void InfoDisposeCallback(void *memory, int size, int arc, int unused);

int NNS_SndArcSetup(Obj *o, void *ctx, int flag) {
    int n;

    if (!FS_SeekFile(o->strm, 0, 0)) {
        return 0;
    }
    if (FS_ReadFile(o->strm, o, 0x30) != 0x30) {
        return 0;
    }
    if (ctx) {
        o->p8c = NNS_SndHeapAlloc(ctx, o->len1c, InfoDisposeCallback, o, 0);
        if (!o->p8c) {
            return 0;
        }
        if (!FS_SeekFile(o->strm, o->off18, 0)) {
            return 0;
        }
        n = FS_ReadFile(o->strm, o->p8c, o->len1c);
        if (n != o->len1c) {
            return 0;
        }
        o->p84 = NNS_SndHeapAlloc(ctx, o->len24, FatDisposeCallback, o, 0);
        if (!o->p84) {
            return 0;
        }
        if (!FS_SeekFile(o->strm, o->off20, 0)) {
            return 0;
        }
        n = FS_ReadFile(o->strm, o->p84, o->len24);
        if (n != o->len24) {
            return 0;
        }
        if (flag && o->len14) {
            o->p88 = NNS_SndHeapAlloc(ctx, o->len14, SymbolDisposeCallback, o, 0);
            if (!o->p88) {
                return 0;
            }
            if (!FS_SeekFile(o->strm, o->off10, 0)) {
                return 0;
            }
            n = FS_ReadFile(o->strm, o->p88, o->len14);
            if (n != o->len14) {
                return 0;
            }
        }
    }
    return 1;
}
