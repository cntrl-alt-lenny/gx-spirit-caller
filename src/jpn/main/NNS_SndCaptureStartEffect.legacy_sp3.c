#include <nitro/mi.h>
#include <nitro/os_cache.h>

extern void NNS_SndCaptureStopEffect(void);
extern int data_021a516c;
extern int NNSi_SndCaptureStart(int a0, void *a1, void *a2, int a3, int a4, int a5, int a6, int a7,
                          int a8, int a9, int a10, int a11, int a12, int a13, int a14);

int NNS_SndCaptureStartEffect(void *a0, int a1, int a2, int a3, int a4, int a5, int a6) {
    NNS_SndCaptureStopEffect();

    if (data_021a516c != 0) {
        return 0;
    }

    Fill32(0, a0, a1);
    DC_FlushRange(a0, a1);
    return NNSi_SndCaptureStart(1, a0, (char *)a0 + ((unsigned int)a1 >> 1), (unsigned int)a1 >> 1,
                          a2, 0, 0, 1, a3, 0x7f, 0, 0x7f, a4, a5, a6);
}
