extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int mask);
extern void DC_WaitWriteBufferEmpty(void);
extern unsigned int func_02092e38(void);
extern void func_02092940(unsigned int addr, unsigned int len);
extern void func_020928e8(unsigned int addr, unsigned int len);
extern void func_020928cc(unsigned int addr, unsigned int len);
typedef void (*IrqCallback)(int);
extern void func_020907b4(unsigned int mask, IrqCallback callback);
extern unsigned int func_020905a8(unsigned int value);
extern unsigned int func_02090624(unsigned int mask);
extern void func_0209d0f8(void);
extern void func_0209d018(void);
extern char func_01ff8000[];

typedef struct {
    char pad0[0x1c];
    unsigned int pos;
    unsigned int addr;
    unsigned int len;
    unsigned int dma;
} Cart;

typedef struct {
    char pad[0x60];
    unsigned int w60;
} Hw;

extern Cart data_021a84c0;
extern Hw *data_021026d8;

typedef struct {
    int f0;
    unsigned int ctrl;
} Req;

int func_0209cea4(Req *out) {
    Cart *const d = &data_021a84c0;
    unsigned int addr = d->addr;
    unsigned int len = d->len;
    int ok = 0;
    int aligned = 0;
    int dmaSafe = 0;
    int dmaValid = 0;
    unsigned int off = addr & 0x1f;

    if (off == 0 && d->dma <= 3) {
        dmaValid = 1;
    }
    if (dmaValid) {
        unsigned int cur = func_02092e38();
        int overlaps = 1;
        unsigned int inITCM = 0;
        unsigned int end = addr + len;
        if (end > (unsigned int)func_01ff8000 && addr < 0x2000000) {
            inITCM = 1;
        }
        if (inITCM == 0 && (cur >= end || cur + 0x4000 <= addr)) {
            overlaps = 0;
        }
        if (!overlaps) {
            dmaSafe = 1;
        }
    }
    if (dmaSafe) {
        if (((d->pos | len) & 0x1ff) == 0) {
            aligned = 1;
        }
    }
    if (aligned) {
        if (len != 0) {
            ok = 1;
        }
    }
    out->ctrl = (data_021026d8->w60 & ~0x7000000) | 0xa1000000;
    if (ok) {
        int irq = OS_DisableIrq();
        func_02092940(addr, len);
        if (off != 0) {
            addr -= off;
            func_020928e8(addr, 0x20);
            func_020928e8(addr + len, 0x20);
            len += 0x20;
        }
        func_020928cc(addr, len);
        DC_WaitWriteBufferEmpty();
        func_020907b4(0x80000, (IrqCallback)func_0209d018);
        func_020905a8(0x80000);
        func_02090624(0x80000);
        OS_RestoreIrq(irq);
        func_0209d0f8();
    }
    return ok;
}
