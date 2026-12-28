#include <nitro/os_cache.h>
#include "../game/library_objects.h"

extern int SND_GetWaveDataAddress(SndWaveArc *waveArc, int index);
extern int SND_GetWaveDataCount(SndWaveArc *waveArc);
extern void *NNS_SndHeapAlloc(SndHeap *heap, int size, SndHeapDisposeCallback dispose,
        int disposeArg1,
    int disposeArg2);
extern void SingleWaveDisposeCallback(void *memory, int size, int waveArc, int index);
extern int NNS_SndArcReadFile(unsigned int file, void *dst, unsigned int size, int offset);
extern void SND_SetWaveDataAddress(SndWaveArc *waveArc, int index, int address);

/* Loads one wave of a wave archive. 1 when it is in memory. With a NULL heap a missing wave is not
 * loaded and 0 is returned. */
int LoadSingleWave(SndWaveArc *waveArc, unsigned int index, unsigned int file, SndHeap *heap) {
    unsigned int size;
    unsigned int start;
    unsigned int end;
    unsigned int count;
    unsigned int *offsets;
    void *buffer;

    if (SND_GetWaveDataAddress(waveArc, index) != 0) {
        return 1;
    }
    count = SND_GetWaveDataCount(waveArc);
    /* The file offsets follow the address table. Keep the header in the load offsets. */
    offsets = (unsigned int *)((char *)waveArc + (waveArc->waveCount + index) * sizeof(*offsets));
    start = offsets[SND_WAVE_ARC_HEADER_SIZE / sizeof(*offsets)];
    if (index < count - 1) {
        end = offsets[SND_WAVE_ARC_HEADER_SIZE / sizeof(*offsets) + 1];
    } else {
        end = waveArc->fileSize;
    }
    size = end - start;
    if (heap == 0) {
        return 0;
    }
    buffer = NNS_SndHeapAlloc(heap, size + 0x20, SingleWaveDisposeCallback, (int)waveArc, index);
    if (buffer == 0) {
        return 0;
    }
    if (size != NNS_SndArcReadFile(file, buffer, size, start)) {
        return 0;
    }
    DC_StoreRange(buffer, size);
    SND_SetWaveDataAddress(waveArc, index, (int)buffer);
    return 1;
}
