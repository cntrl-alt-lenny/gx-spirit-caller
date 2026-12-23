extern int SND_GetWaveDataAddress(int a, int b);
extern void SND_SetWaveDataAddress(int a, int b, int c);
extern void SND_InvalidateWaveData(int a0, int a1);

void SingleWaveDisposeCallback(int a0, int a1, int a2, int a3) {
    if (SND_GetWaveDataAddress(a2, a3) == a0) {
        SND_SetWaveDataAddress(a2, a3, 0);
    }
    SND_InvalidateWaveData(a0, a0 + a1);
}
