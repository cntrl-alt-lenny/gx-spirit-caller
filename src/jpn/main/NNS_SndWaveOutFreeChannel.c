/* NNS_SndWaveOutFreeChannel: thunk — `NNS_SndUnlockChannel(1 << *p)`. */

extern int NNS_SndUnlockChannel(unsigned int v);

int NNS_SndWaveOutFreeChannel(unsigned int *p) {
    return NNS_SndUnlockChannel(1u << *p);
}
