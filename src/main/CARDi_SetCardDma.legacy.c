typedef struct {
    char pad0[0x1c];
    unsigned int pos;
    unsigned int dst;
    unsigned int f24;
    unsigned int dma;
} Cart;

typedef struct {
    int f0;
    unsigned int ctrl;
} Ctl;

extern Cart gCartridgeState;
extern Ctl gCardRomReader;
extern void MIi_CardDmaCopy32(unsigned int dmaNo, unsigned int src, unsigned int dest,
    unsigned int size);
extern void CARDi_SetRomOp(unsigned int cmd, unsigned int arg);

void CARDi_SetCardDma(void) {
    Cart *const c = &gCartridgeState;

    MIi_CardDmaCopy32(c->dma, 0x04100010, c->dst, 0x200);
    CARDi_SetRomOp((c->pos >> 8) | 0xb7000000, c->pos << 24);
    *(volatile unsigned int *)0x040001a4 = gCardRomReader.ctrl;
}
