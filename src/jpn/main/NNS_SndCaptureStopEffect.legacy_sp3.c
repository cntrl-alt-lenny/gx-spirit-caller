/* NNS_SndCaptureStopEffect: sibling of 02088d84 (f4 != 1 check). */
#include <nnsys/snd.h>

struct F02088ea8 {
    void *f0;
    int f4;
};

extern struct F02088ea8 data_021a516c;

void NNS_SndCaptureStopEffect(void) {
    if (data_021a516c.f0 == 0) return;
    if (data_021a516c.f4 != 1) return;
    NNSi_SndCaptureStop();
}
