#include <nnsys/snd.h>

struct F02088ea8 {
    void *f0;
    int f4;
};
extern struct F02088ea8 gNNSi_SndCaptureState;

void NNS_SndCaptureStopEffect(void) {
    if (gNNSi_SndCaptureState.f0 == 0) {
        return;
    }
    if (gNNSi_SndCaptureState.f4 != 1) {
        return;
    }
    NNSi_SndCaptureStop();
}
