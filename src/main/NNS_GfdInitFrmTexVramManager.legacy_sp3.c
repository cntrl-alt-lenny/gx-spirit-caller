extern void NNSi_GfdSetTexNrmSearchArray(int a, int b, int c, int d, int e);
extern void NNS_GfdResetFrmTexVramState(void);
extern int NNS_GfdFreeFrmTexVram(void);
extern unsigned int NNS_GfdAllocFrmTexVram(unsigned int size, unsigned int mode);
extern void *gNNS_GfdTexVramAllocFunc, *gGfdFreeTexVramFunc;
extern unsigned short gGfdTexVramSlotCount;

void NNS_GfdInitFrmTexVramManager(unsigned int slots, int callbacks) {
    if (slots <= 2) {
        NNSi_GfdSetTexNrmSearchArray(4, 3, 2, 0, 1);
    } else {
        NNSi_GfdSetTexNrmSearchArray(4, 3, 0, 2, 1);
    }
    gGfdTexVramSlotCount = slots;
    NNS_GfdResetFrmTexVramState();
    if (callbacks) {
        gNNS_GfdTexVramAllocFunc = (void *)NNS_GfdAllocFrmTexVram;
        gGfdFreeTexVramFunc = (void *)NNS_GfdFreeFrmTexVram;
    }
}
