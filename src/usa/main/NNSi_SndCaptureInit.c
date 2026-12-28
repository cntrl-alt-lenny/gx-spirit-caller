extern int gSndCaptureThreadCreated;
extern int gNNSi_SndCaptureState;

void NNSi_SndCaptureInit(void) {
    gSndCaptureThreadCreated = 0;
    gNNSi_SndCaptureState = 0;
}
