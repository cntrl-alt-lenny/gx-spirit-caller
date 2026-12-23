#include <nitro/os_irq.h>
#include <runtime/string.h>

typedef unsigned char u8;

struct S0980 {
    char _pad0[0x8];
    u8 f_8;
    char _pad1[0x33];
    int f_3c;
    int f_40;
    int f_44;
};

extern void tck_send_ack(struct S0980 *s, int code);

void CPSi_SocConsumeRaw(int arg0, struct S0980 *s) {
    int saved = OS_DisableIrq();
    int cur = s->f_44;
    int cond = 0;

    if (cur == s->f_3c) {
        if (arg0 != 0) cond = 1;
    }
    if ((unsigned)arg0 >= (unsigned)cur) {
        s->f_44 = 0;
    } else {
        int base = s->f_40;
        cur -= arg0;
        s->f_44 = cur;
        memmove((void *)base, (void *)(base + arg0), cur);
    }
    OS_RestoreIrq(saved);

    if (s->f_8 == 0xa) return;
    if (s->f_8 == 0xb) return;
    if (s->f_44 != 0 && cond == 0) return;
    tck_send_ack(s, 0x1b);
}
