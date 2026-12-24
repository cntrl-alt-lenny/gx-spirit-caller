/* NNS_SndWaveOutFreeChannel: thunk — `NNS_SndUnlockChannel(1 << *p)`. */

extern void NNS_SndUnlockChannel(unsigned int v);

void NNS_SndWaveOutFreeChannel(unsigned int *p) {
    NNS_SndUnlockChannel(1u << *p);
}
