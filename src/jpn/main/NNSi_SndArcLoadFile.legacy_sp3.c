#include <nitro/os_cache.h>

#include "game/library_objects.h"

extern unsigned int NNS_SndArcGetFileSize(unsigned int file);
extern void *NNS_SndHeapAlloc(SndHeap *heap, int size, SndHeapDisposeCallback dispose, int arg1,
    int arg2);
extern int NNS_SndArcReadFile(unsigned int file, void *dst, unsigned int size, int offset);

/* Reads a file of the sound archive into a block of the sound heap; dispose, arg1 and arg2 go
 * with the block. Returns its address, 0 on failure. */
int NNSi_SndArcLoadFile(int file, SndHeapDisposeCallback dispose, int arg1, int arg2,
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
    memory = NNS_SndHeapAlloc(heap, size + 0x20, dispose, arg1, arg2);
    if (memory == 0) {
        return 0;
    }
    if (size != NNS_SndArcReadFile(file, memory, size, 0)) {
        return 0;
    }
    DC_StoreRange(memory, size);
    return (int)memory;
}
