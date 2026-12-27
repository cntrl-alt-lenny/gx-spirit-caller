extern void MIi_CheckAnotherAutoDMA(int channel, unsigned int mode);
extern void MIi_CheckDma0SourceAddress(unsigned int dmaNo, unsigned int src, unsigned int size,
    unsigned int dir);
extern void MIi_DmaSetParams(unsigned int ch, unsigned int sad, unsigned int dad,
    unsigned int ctrl);

void MIi_CardDmaCopy32(unsigned int dmaNo, unsigned int src, unsigned int dest, unsigned int size) {
    unsigned int *cnt;

    MIi_CheckAnotherAutoDMA(dmaNo, -1);
    MIi_CheckDma0SourceAddress(dmaNo, src, size, 0x1000000);
    if (size == 0) {
        return;
    }
    cnt = (unsigned int *)0x040000b0 + (dmaNo * 3 + 2);
    while (*(volatile unsigned int *)cnt & 0x80000000) {
    }
    MIi_DmaSetParams(dmaNo, src, dest, 0xaf000001);
}
