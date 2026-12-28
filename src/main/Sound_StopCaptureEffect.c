/* Sound_StopCaptureEffect: minimal pass-through thunk to NNS_SndCaptureStopEffect. */

extern void NNS_SndCaptureStopEffect(void);

void Sound_StopCaptureEffect(void) {
    NNS_SndCaptureStopEffect();
}
