#define VRAMCNT_E (*(volatile unsigned short *)0x0400100a)

void *G2S_GetBG1ScrPtr(void) {
    return (void *)((((VRAMCNT_E & 0x1f00) >> 8) << 0xb) + 0x6200000);
}
