/* EndSleep_nns_snd_main: minimal pass-through thunk to NNSi_SndCaptureEndSleep. */

extern void NNSi_SndCaptureEndSleep(void *p);

void EndSleep_nns_snd_main(void *p) {
    NNSi_SndCaptureEndSleep(p);
}
