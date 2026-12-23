/* CPSi_TcpListenRaw: self->f28 = get_seqno(); self->f8 = 1;
 * old = OS_DisableIrq(); self->f4 = 1; OS_SleepThread(0, 1);
 * OS_RestoreIrq(old). r0 = self. */

#include <nitro/os_irq.h>

typedef int OSIntrMode;

typedef struct Self {
    char _pad04[0x4];
    int           f4;       /* +0x4  (str) */
    unsigned char f8;       /* +0x8  (strb = 1) */
    char _pad28[0x28 - 0x9];
    int           f28;      /* +0x28 (str = call result) */
} Self;

extern int  get_seqno(void);
extern void OS_SleepThread(int a, int b);

void CPSi_TcpListenRaw(Self *self) {
    OSIntrMode old;
    self->f28 = get_seqno();
    self->f8 = 1;
    old = OS_DisableIrq();
    self->f4 = 1;
    OS_SleepThread(0, 1);
    OS_RestoreIrq(old);
}
