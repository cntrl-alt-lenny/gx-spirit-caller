#include <nitro/mi.h>
#include <nitro/os_cache.h>
#include <nnsys/snd_arc.h>
#include <nnsys/snd_arc_info.h>

typedef unsigned int u32;
extern int NNS_SndArcReadFile(u32 idx, void *dst, u32 n, int off);
extern void *NNS_SndHeapAlloc(void *self, int size, int param3, int param4, int param5);
extern void WaveArcTableDisposeCallback(int a, int unused, int b, int c);
extern void func_02094688(const void *src, void *dst, u32 n);
extern unsigned char data_021a5804[];

void *LoadWaveArcTable(u32 idx, void *pool, int flag) {
    char *result;
    u32 size;
    u32 bytes;
    void *ctx;
    int readSize;

    result = (char *)NNS_SndArcGetFileAddress(idx);
    if (result == 0) {
        if (NNS_SndArcReadFile(idx, data_021a5804, 0x3c, 0) != 0x3c) {
            return 0;
        }
        bytes = *(u32 *)(data_021a5804 + 0x38) * 4;
        size = bytes * 2 + 0x3c;
        if (pool == 0) {
            return 0;
        }
        if (flag == 0) {
            ctx = 0;
        } else {
            ctx = NNS_SndArcGetCurrent();
        }
        result = NNS_SndHeapAlloc(pool, size + 0x20, (int)WaveArcTableDisposeCallback, (int)ctx,
            idx);
        if (result == 0) {
            return 0;
        }
        readSize = NNS_SndArcReadFile(idx, result, bytes + 0x3c, 0);
        if (readSize != bytes + 0x3c) {
            return 0;
        }
        func_02094688(result + 0x3c, result + 0x3c + *(u32 *)(result + 0x38) * 4, bytes);
        MI_CpuFill8(result + 0x3c, 0, bytes);
        DC_StoreRange(result, size);
        if (flag != 0) {
            NNS_SndArcSetFileAddress(idx, (int)result);
        }
    }
    return result;
}
