extern void NNSi_GfdSetTexNrmSearchArray(int a, int b, int c, int d, int e);
extern void NNS_GfdResetFrmTexVramState(void);
extern int NNS_GfdFreeFrmTexVram(void);
extern void *NNS_GfdAllocFrmTexVram(int size, unsigned int mode);
extern void *data_02102014, *data_02102018;
extern unsigned short data_021a0800;

void NNS_GfdInitFrmTexVramManager(unsigned int slots, int callbacks) {
    if (slots <= 2) {
        NNSi_GfdSetTexNrmSearchArray(4, 3, 2, 0, 1);
    } else {
        NNSi_GfdSetTexNrmSearchArray(4, 3, 0, 2, 1);
    }
    data_021a0800 = slots;
    NNS_GfdResetFrmTexVramState();
    if (callbacks) {
        data_02102014 = (void *)NNS_GfdAllocFrmTexVram;
        data_02102018 = (void *)NNS_GfdFreeFrmTexVram;
    }
}
