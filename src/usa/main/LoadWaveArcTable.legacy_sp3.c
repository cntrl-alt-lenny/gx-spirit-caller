#include <nitro/mi.h>
#include <nitro/os_cache.h>
#include <nnsys/snd_arc.h>
#include <nnsys/snd_arc_info.h>
#include "../game/library_objects.h"

extern int NNS_SndArcReadFile(unsigned int file, void *dst, unsigned int size, int offset);
extern void *NNS_SndHeapAlloc(SndHeap *heap, int size, SndHeapDisposeCallback dispose,
        int disposeArg1,
    int disposeArg2);
extern void WaveArcTableDisposeCallback(void *memory, int size, int arc, int file);
extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size); /* copies bytes */
extern unsigned char gSndArcWaveArcHeader[SND_WAVE_ARC_HEADER_SIZE]; /* for reading a header */

/* Loads only the header and tables of a wave archive, for loading its waves one by one. The
 * offsets of the file move to a second table and the addresses are cleared. */
void *LoadWaveArcTable(unsigned int file, SndHeap *heap, int setAddress) {
    SndWaveArc *waveArc;
    unsigned int size;
    unsigned int tableSize;
    void *arc;
    int readSize;

    waveArc = NNS_SndArcGetFileAddress(file);
    if (waveArc == 0) {
        if (NNS_SndArcReadFile(file, gSndArcWaveArcHeader, SND_WAVE_ARC_HEADER_SIZE, 0)
            != SND_WAVE_ARC_HEADER_SIZE) {
            return 0;
        }
        tableSize = ((SndWaveArc *)gSndArcWaveArcHeader)->waveCount * sizeof(*waveArc->waveOffset);
        size = tableSize * 2 + SND_WAVE_ARC_HEADER_SIZE;
        if (heap == 0) {
            return 0;
        }
        if (setAddress == 0) {
            arc = 0;
        } else {
            arc = NNS_SndArcGetCurrent();
        }
        waveArc = NNS_SndHeapAlloc(heap, size + 0x20, WaveArcTableDisposeCallback, (int)arc, file);
        if (waveArc == 0) {
            return 0;
        }
        readSize = NNS_SndArcReadFile(file, waveArc, tableSize + SND_WAVE_ARC_HEADER_SIZE, 0);
        if (readSize != tableSize + SND_WAVE_ARC_HEADER_SIZE) {
            return 0;
        }
        MI_CpuCopyBytes(waveArc->waveOffset, &waveArc->waveOffset[waveArc->waveCount], tableSize);
        MI_CpuFill8(waveArc->waveOffset, 0, tableSize);
        DC_StoreRange(waveArc, size);
        if (setAddress != 0) {
            NNS_SndArcSetFileAddress(file, waveArc);
        }
    }
    return waveArc;
}
