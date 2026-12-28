#include "../game/library_objects.h"

extern int SND_GetWaveDataAddress(SndWaveArc *waveArc, int index);
extern void SND_SetWaveDataAddress(SndWaveArc *waveArc, int index, int address);
extern void SND_InvalidateWaveData(int start, int end);

void SingleWaveDisposeCallback(void *memory, int size, int waveArc, int index) {
    if (SND_GetWaveDataAddress((SndWaveArc *)waveArc, index) == (int)memory) {
        SND_SetWaveDataAddress((SndWaveArc *)waveArc, index, 0);
    }
    SND_InvalidateWaveData((int)memory, (int)memory + size);
}
