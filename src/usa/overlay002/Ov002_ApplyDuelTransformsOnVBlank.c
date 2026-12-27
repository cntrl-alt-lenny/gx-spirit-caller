typedef struct {
    unsigned int w0;
    unsigned int w1;
    unsigned int w2;
    unsigned int w3;
} PendingTransform;

typedef struct {
    unsigned char pad[0x88];
    PendingTransform mainBg2;
    PendingTransform mainBg3;
    PendingTransform subBg2;
    PendingTransform subBg3;
} DuelTransforms;

typedef struct {
    volatile unsigned int w0;
    volatile unsigned int w1;
    volatile unsigned int w2;
    volatile unsigned int w3;
} TransformRegisters;

extern DuelTransforms data_ov002_022d0e4c;

void Ov002_ApplyDuelTransformsOnVBlank(void) {
    if (data_ov002_022d0e4c.mainBg2.w0 != 0) {
        TransformRegisters *mmio = (TransformRegisters *)0x04000020;
        mmio->w0 = data_ov002_022d0e4c.mainBg2.w0;
        mmio->w1 = data_ov002_022d0e4c.mainBg2.w1;
        mmio->w2 = data_ov002_022d0e4c.mainBg2.w2;
        mmio->w3 = data_ov002_022d0e4c.mainBg2.w3;
        data_ov002_022d0e4c.mainBg2.w0 = 0;
    }
    if (data_ov002_022d0e4c.mainBg3.w0 != 0) {
        TransformRegisters *mmio = (TransformRegisters *)0x04000030;
        mmio->w0 = data_ov002_022d0e4c.mainBg3.w0;
        mmio->w1 = data_ov002_022d0e4c.mainBg3.w1;
        mmio->w2 = data_ov002_022d0e4c.mainBg3.w2;
        mmio->w3 = data_ov002_022d0e4c.mainBg3.w3;
        data_ov002_022d0e4c.mainBg3.w0 = 0;
    }
    if (data_ov002_022d0e4c.subBg2.w0 != 0) {
        TransformRegisters *mmio = (TransformRegisters *)0x04001020;
        mmio->w0 = data_ov002_022d0e4c.subBg2.w0;
        mmio->w1 = data_ov002_022d0e4c.subBg2.w1;
        mmio->w2 = data_ov002_022d0e4c.subBg2.w2;
        mmio->w3 = data_ov002_022d0e4c.subBg2.w3;
        data_ov002_022d0e4c.subBg2.w0 = 0;
    }
    if (data_ov002_022d0e4c.subBg3.w0 != 0) {
        TransformRegisters *mmio = (TransformRegisters *)0x04001030;
        mmio->w0 = data_ov002_022d0e4c.subBg3.w0;
        mmio->w1 = data_ov002_022d0e4c.subBg3.w1;
        mmio->w2 = data_ov002_022d0e4c.subBg3.w2;
        mmio->w3 = data_ov002_022d0e4c.subBg3.w3;
        data_ov002_022d0e4c.subBg3.w0 = 0;
    }
}
