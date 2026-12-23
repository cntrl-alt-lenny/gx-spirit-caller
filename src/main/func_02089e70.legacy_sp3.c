extern int NNS_SndArcGetFileAddress(void);
extern int NNS_SndArcGetCurrent(void);
extern int NNSi_SndArcLoadFile(void *a0, void *fn, int a2, void *a3, int a4);
extern void NNS_SndArcSetFileAddress(void *a0, int a1);
extern int func_02089c0c(void);

int func_02089e70(void *param0, int param1, int param2) {
    int result = NNS_SndArcGetFileAddress();
    if (result == 0) {
        int x;
        if (param2 != 0) {
            x = NNS_SndArcGetCurrent();
        } else {
            x = 0;
        }
        result = NNSi_SndArcLoadFile(param0, (void *)func_02089c0c, x, param0, param1);
        if (param2 != 0 && result != 0) {
            NNS_SndArcSetFileAddress(param0, result);
        }
    }
    return result;
}
