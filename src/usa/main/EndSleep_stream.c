#include <nitro/os_irq.h>

struct S88000 {
    char _pad00[0x24];
    unsigned int f24; /* +0x24 (bitfield source) */
    char _pad28[0x38 - 0x28];
    int f38; /* +0x38 */
    char _pad3c[0x40 - 0x3c];
    int f40; /* +0x40 shift amount */
    int f44; /* +0x44 handle */
};
extern void StrmCallback(struct S88000 *p, int v);
extern void SND_StartTimer(int channels, int capture, int alarms, int a3);

void EndSleep_stream(struct S88000 *p) {
    if ((((int)(p->f24 << 30)) >> 31) == 0) {
        return;
    }
    if (p->f38 != 0) {
        do {
            int irq = OS_DisableIrq();

            StrmCallback(p, 1);
            OS_RestoreIrq(irq);
        } while (p->f38 != 0);
    }
    SND_StartTimer(p->f44, 0, 1 << p->f40, 0);
}
