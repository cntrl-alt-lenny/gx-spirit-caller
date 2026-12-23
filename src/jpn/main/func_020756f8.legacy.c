typedef struct {
    unsigned char pad[0x14];
    unsigned int count_hi, count_lo;
    unsigned char buf[64];
} Ctx;
extern void func_02075684(void *a0, int a1);
extern void func_020784e4(unsigned int *self);
extern void func_02078424(Ctx *c, unsigned char *data, unsigned int len);
extern void func_02078374(void *ctx, void *out);
extern int OS_DisableIrq(void);
extern int OS_RestoreIrq(int saved);
extern unsigned char data_021a0620[];
extern unsigned long long data_0219ee5c[];
extern unsigned char data_021a0628[];
extern unsigned char data_021a063b[];

void func_020756f8(unsigned char *dst, int len) {
    unsigned char ctx[96];
    unsigned char bytes[20];
    unsigned int value;
    int irq, i, pos, j;
    unsigned int carry, sum;
    unsigned int byte;
    unsigned char *q;
    unsigned char *p;
    if (data_021a0620[0] == 0) {
        data_0219ee5c[0] = data_0219ee5c[1] * data_0219ee5c[0] + data_0219ee5c[2];
        value = data_0219ee5c[0] >> 32;
        func_02075684(&value, 4);
    }
    for (i = 0, pos = 20; i < len;) {
        if (pos == 20) {
            func_020784e4((unsigned int *)ctx);
            irq = OS_DisableIrq();
            func_02078424((Ctx *)ctx, data_021a0628, 20);
            func_02078374(ctx, bytes);
            carry = 1;
            p = data_021a063b;
            j = 19;
            q = bytes + 19;
            for (; j >= 0; j--) {
                sum = *p + *q-- + carry;
                *p = sum;
                carry = sum >> 8;
                p--;
            }
            value = sum;
            OS_RestoreIrq(irq);
            pos = 0;
        }
        byte = bytes[pos++];
        if (byte != 0) dst[i++] = byte;
    }
}











