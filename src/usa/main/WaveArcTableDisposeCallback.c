extern void DisposeCallback(int memory, int arc, int file);
extern void SND_DestroyWaveArc(void *waveArc);

void WaveArcTableDisposeCallback(void *memory, int size, int arc, int file) {
    DisposeCallback((int)memory, arc, file);
    SND_DestroyWaveArc(memory);
}
