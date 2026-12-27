extern void GX_SendFifo48B(void *src, void *dst);

void G3_LoadMtx43(void *m) {
    *(volatile int *)0x4000400 = 0x17;
    GX_SendFifo48B(m, (void *)0x4000400);
}
