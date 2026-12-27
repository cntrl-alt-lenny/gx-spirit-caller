#include <nitro/mi.h>
#include <nitro/os_cache.h>

extern void NNS_SndCaptureStopEffect(void);
extern int data_021a516c;
extern int NNSi_SndCaptureStart(int mode, void *a1, void *a2, int size, int kind, int a5, int a6,
        int flag,
                          int divisor1, int height, int a10, int a11, int divisor2, int enabled,
        int extra);

int NNS_SndCaptureStartEffect(void *buffer, int size, int a2, int a3, int a4, int callback,
    int arg) {
    NNS_SndCaptureStopEffect();

    if (data_021a516c != 0) {
        return 0;
    }

    Fill32(0, buffer, size);
    DC_FlushRange(buffer, size);
    return NNSi_SndCaptureStart(1, buffer, (char *)buffer + ((unsigned int)size >> 1),
        (unsigned int)size >> 1,
                          a2, 0, 0, 1, a3, 0x7f, 0, 0x7f, a4, callback, arg);
}
