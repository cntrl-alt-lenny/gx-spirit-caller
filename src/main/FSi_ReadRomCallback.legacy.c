extern int data_021a8320;
extern void FSi_OnRomReadDone(void *ctx);
extern void CARDi_ReadRom(unsigned int dma, int src, void *dst, int size, void (*callback)(void *),
    void *arg, int async);

int FSi_ReadRomCallback(int a0, int a1, int a2, int a3) {
    CARDi_ReadRom(data_021a8320, a2, (void *)a1, a3, FSi_OnRomReadDone, (void *)a0, 1);
    return 6;
}
