extern int gNNSi_SndCaptureState;       /* its first word: not 0 while the capture runs */

int Snd_IsCaptureActive(void) {
    return gNNSi_SndCaptureState;
}
