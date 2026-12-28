extern void NNS_SndUnlockChannel(int v);

void NNS_SndWaveOutFreeChannel(unsigned int *p) {
    NNS_SndUnlockChannel(1u << *p);
}
