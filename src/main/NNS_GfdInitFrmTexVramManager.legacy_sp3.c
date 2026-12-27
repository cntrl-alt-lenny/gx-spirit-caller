extern void NNSi_GfdSetTexNrmSearchArray(int a, int b, int c, int d, int e);
extern void NNS_GfdResetFrmTexVramState(void);
extern int NNS_GfdFreeFrmTexVram(void);
extern void *NNS_GfdAllocFrmTexVram(int size, unsigned int mode);
extern void *data_021020f4, *data_021020f8;
extern unsigned short data_021a08e0;

void NNS_GfdInitFrmTexVramManager(unsigned int slots, int callbacks) {
    if (slots <= 2) {
        NNSi_GfdSetTexNrmSearchArray(4, 3, 2, 0, 1);
    } else {
        NNSi_GfdSetTexNrmSearchArray(4, 3, 0, 2, 1);
    }
    data_021a08e0 = slots;
    NNS_GfdResetFrmTexVramState();
    if (callbacks) {
        data_021020f4 = (void *)NNS_GfdAllocFrmTexVram;
        data_021020f8 = (void *)NNS_GfdFreeFrmTexVram;
    }
}
