#define VRAMCNT_E (*(volatile unsigned short *)0x0400100a)

void *Vram_GetBankBaseE(void) {
    return (void *)((((VRAMCNT_E & 0x3c) >> 2) << 0xe) + 0x6200000);
}
