#include <nitro/os_cache.h>

typedef unsigned int u32;
extern int SND_GetWaveDataAddress(char *arr, int idx);
extern int SND_GetWaveDataCount(void *p);
extern void *NNS_SndHeapAlloc(void *self, int size, int param3, int param4, int param5);
extern void SingleWaveDisposeCallback(int a0, int a1, int a2, int a3);
extern int NNS_SndArcReadFile(u32 idx, void *dst, u32 n, int off);
extern void SND_SetWaveDataAddress(char *param0, int param1, int param2);

int LoadSingleWave(char *a, u32 b, u32 c, void *d) {
    u32 size;
    u32 start;
    u32 end;
    u32 count;
    int *row;
    void *buf;

    if (SND_GetWaveDataAddress(a, b) != 0) {
        return 1;
    }
    count = SND_GetWaveDataCount(a);
    row = (int *)(a + (*(int *)(a + 0x38) + b) * 4);
    start = row[15];
    if (b < count - 1) {
        end = row[16];
    } else {
        end = *(u32 *)(a + 8);
    }
    size = end - start;
    if (d == 0) {
        return 0;
    }
    buf = NNS_SndHeapAlloc(d, size + 0x20, (int)SingleWaveDisposeCallback, (int)a, b);
    if (buf == 0) {
        return 0;
    }
    if (size != NNS_SndArcReadFile(c, buf, size, start)) {
        return 0;
    }
    DC_StoreRange(buf, size);
    SND_SetWaveDataAddress(a, b, (int)buf);
    return 1;
}
