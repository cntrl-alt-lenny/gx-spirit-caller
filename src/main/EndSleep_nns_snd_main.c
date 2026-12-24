/* EndSleep_nns_snd_main: minimal pass-through thunk to NNSi_SndCaptureEndSleep. */

extern void NNSi_SndCaptureEndSleep(void);

void EndSleep_nns_snd_main(void *p) {
    NNSi_SndCaptureEndSleep();
}
