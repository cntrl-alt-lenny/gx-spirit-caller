#define VRAMCNT_CD (*(volatile unsigned short *)0x04001008)

void *G2S_GetBG0ScrPtr(void) {
    return (void *)((((VRAMCNT_CD & 0x1f00) >> 8) << 0xb) + 0x6200000);
}
