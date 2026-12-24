/* NNS_SndPlayerPause: thunk — `NNSi_SndPlayerPause(*(int *)(p + 0x0))`. */

extern void NNSi_SndPlayerPause(int v, int);

void NNS_SndPlayerPause(int *p, int arg1) {
    NNSi_SndPlayerPause(*(int *)((char *)p + 0x0), arg1);
}
