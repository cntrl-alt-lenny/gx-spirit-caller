/* NNS_SndPlayerPause: thunk — `NNSi_SndPlayerPause(*(int *)(p + 0x0))`. */

extern int NNSi_SndPlayerPause(int v);

int NNS_SndPlayerPause(int *p, int unused1) {
    return NNSi_SndPlayerPause(*(int *)((char *)p + 0x0));
}
