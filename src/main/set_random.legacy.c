#include <nitro/cps_hash.h>
#include <nitro/os_irq.h>

typedef struct {
    unsigned char pad[0x14];
    unsigned int count_hi, count_lo;
    unsigned char buf[64];
} Ctx;

extern void CPS_SslAddRandomSeed(void *data, int size);
extern void CPSi_sha1_result_prng(void *ctx, void *out);
extern unsigned char data_021a0700[];
extern unsigned long long data_0219ef3c[];
extern unsigned char data_021a0708[];
extern unsigned char data_021a071b[];

void set_random(unsigned char *dst, int len) {
    unsigned char ctx[96];
    unsigned char bytes[20];
    unsigned int value;
    int irq, i, pos, j;
    unsigned int carry, sum;
    unsigned int byte;
    unsigned char *q;
    unsigned char *p;

    if (data_021a0700[0] == 0) {
        data_0219ef3c[0] = data_0219ef3c[1] * data_0219ef3c[0] + data_0219ef3c[2];
        value = data_0219ef3c[0] >> 32;
        CPS_SslAddRandomSeed(&value, 4);
    }
    for (i = 0, pos = 20; i < len;) {
        if (pos == 20) {
            CPSi_sha1_init((unsigned int *)ctx);
            irq = OS_DisableIrq();
            CPSi_sha1_calc((Ctx *)ctx, data_021a0708, 20);
            CPSi_sha1_result_prng(ctx, bytes);
            carry = 1;
            p = data_021a071b;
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
        if (byte != 0) {
            dst[i++] = byte;
        }
    }
}
