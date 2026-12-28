#include <nitro/os_cache.h>

#include "../game/library_objects.h"

extern unsigned int NNS_SndArcGetFileSize(unsigned int file);
extern void *NNS_SndHeapAlloc(SndHeap *heap, int size, SndHeapDisposeCallback dispose,
    int disposeArg1, int disposeArg2);
extern int NNS_SndArcReadFile(unsigned int file, void *dst, unsigned int size, int offset);

/* Reserve 32 extra bytes. Return zero for zero size, no heap, allocation failure or a short read. */
void *NNSi_SndArcLoadFile(int file, SndHeapDisposeCallback dispose, int disposeArg1, int disposeArg2,
    SndHeap *heap) {
    unsigned int size;
    void *memory;

    size = NNS_SndArcGetFileSize(file);
    if (size == 0) {
        return 0;
    }
    if (heap == 0) {
        return 0;
    }
    memory = NNS_SndHeapAlloc(heap, size + 32, dispose, disposeArg1, disposeArg2);
    if (memory == 0) {
        return 0;
    }
    if (size != NNS_SndArcReadFile(file, memory, size, 0)) {
        return 0;
    }
    DC_StoreRange(memory, size);
    return memory;
}
