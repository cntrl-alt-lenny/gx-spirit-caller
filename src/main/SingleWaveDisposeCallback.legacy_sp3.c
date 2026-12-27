extern int SND_GetWaveDataAddress(int arr, int idx);
extern void SND_SetWaveDataAddress(int a, int b, int c);
extern void SND_InvalidateWaveData(int start, int end);

void SingleWaveDisposeCallback(int a0, int a1, int a2, int a3) {
    if (SND_GetWaveDataAddress(a2, a3) == a0) {
        SND_SetWaveDataAddress(a2, a3, 0);
    }
    SND_InvalidateWaveData(a0, a0 + a1);
}
