#include <nitro/fs.h>

#include "../game/library_objects.h"

extern void *NNS_SndHeapAlloc(SndHeap *heap, int size, SndHeapDisposeCallback dispose,
        int disposeArg1, int disposeArg2);
extern void SymbolDisposeCallback(void *memory, int size, int arc, int unused);
extern void FatDisposeCallback(void *memory, int size, int arc, int unused);
extern void InfoDisposeCallback(void *memory, int size, int arc, int unused);

int NNS_SndArcSetup(SndArc *o, SndHeap *ctx, int flag) {
    int n;

    if (!FS_SeekFile(o->file, 0, 0)) {
        return 0;
    }
    if (FS_ReadFile(o->file, o, 0x30) != 0x30) {
        return 0;
    }
    if (ctx) {
        o->info = NNS_SndHeapAlloc(ctx, o->infoSize, InfoDisposeCallback, (int)o, 0);
        if (!o->info) {
            return 0;
        }
        if (!FS_SeekFile(o->file, o->infoOffset, 0)) {
            return 0;
        }
        n = FS_ReadFile(o->file, o->info, o->infoSize);
        if (n != o->infoSize) {
            return 0;
        }
        o->fat = NNS_SndHeapAlloc(ctx, o->fatSize, FatDisposeCallback, (int)o, 0);
        if (!o->fat) {
            return 0;
        }
        if (!FS_SeekFile(o->file, o->fatOffset, 0)) {
            return 0;
        }
        n = FS_ReadFile(o->file, o->fat, o->fatSize);
        if (n != o->fatSize) {
            return 0;
        }
        if (flag && o->symbolSize) {
            o->symbols = NNS_SndHeapAlloc(ctx, o->symbolSize, SymbolDisposeCallback, (int)o, 0);
            if (!o->symbols) {
                return 0;
            }
            if (!FS_SeekFile(o->file, o->symbolOffset, 0)) {
                return 0;
            }
            n = FS_ReadFile(o->file, o->symbols, o->symbolSize);
            if (n != o->symbolSize) {
                return 0;
            }
        }
    }
    return 1;
}
