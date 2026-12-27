extern void DisposeCallback(int a, int b, int c);
extern void SND_DestroyWaveArc(int obj);

void WaveArcTableDisposeCallback(int a, int unused, int b, int c) {
    DisposeCallback(a, b, c);
    SND_DestroyWaveArc(a);
}
