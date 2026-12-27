#include <nnsys/snd.h>

typedef struct {
    int field_0;
    int field_4;
    char pad_8[0x4c - 8];
    int field_4c;
} data_021a524c_t;

extern data_021a524c_t data_021a516c;

void NNS_SndCaptureStopReverb(int frames) {
    data_021a524c_t *p = &data_021a516c;
    if (p->field_0 == 0) {
        goto ret1;
    }
    if (p->field_4 != 0) {
        goto ret2;
    }
    if (frames == 0) {
        NNSi_SndCaptureStop();
        return;
    }
    NNSi_SndFaderSet((char *)p + 0x3c, 0, frames);
    p->field_4c = 1;
    return;
ret1:
    return;
ret2:
    return;
}
