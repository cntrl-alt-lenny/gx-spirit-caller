extern void DisposeCallback(void *memory, int arc, int file);
struct SndWaveArc;
extern void SND_DestroyWaveArc(struct SndWaveArc *waveArc);

void WaveArcTableDisposeCallback(void *memory, int size, int arc, int file) {
    DisposeCallback(memory, arc, file);
    SND_DestroyWaveArc(memory);
}
