typedef struct {
    char pad0[4];
    unsigned int ctrl;
    unsigned int f8;
    char pad_c[0x20 - 0xc];
    unsigned int buf[0x80];
} Req;

typedef struct {
    char pad0[0x1c];
    unsigned int pos;
    unsigned int *dst;
    unsigned int remain;
} Cart;

extern Cart gCartridgeState;
extern void CARDi_SetRomOp(unsigned int cmd, unsigned int arg);
extern int CARDi_ReadFromCache(Req *request);

void CARDi_ReadCard(Req *req) {
    Cart *const c = &gCartridgeState;
    unsigned int *rctrl = (unsigned int *)0x040001a4;
    unsigned int *rdata = (unsigned int *)0x04100010;
    unsigned int *dst;
    unsigned int *buf = req->buf;

    for (;;) {
        unsigned int addr = c->pos & ~0x1ff;
        unsigned int i;
        unsigned int status;

        if (addr != c->pos || (((unsigned int)(dst = c->dst) & 3) != 0) || c->remain < 0x200) {
            dst = buf;
            req->f8 = addr;
        }
        CARDi_SetRomOp((addr >> 8) | 0xb7000000, addr << 24);
        i = 0;
        *(volatile unsigned int *)rctrl = req->ctrl;
        do {
            status = *(volatile unsigned int *)rctrl;
            if (status & 0x800000) {
                unsigned int word = *(volatile unsigned int *)rdata;

                if (i < 0x200) {
                    dst[i] = word;
                    i++;
                }
            }
        } while (status & 0x80000000);
        if (dst == c->dst) {
            gCartridgeState.pos += 0x200;
            gCartridgeState.dst += 0x80;
            gCartridgeState.remain -= 0x200;
            if (gCartridgeState.remain == 0) {
                return;
            }
        } else if (CARDi_ReadFromCache(req) == 0) {
            return;
        }
    }
}
