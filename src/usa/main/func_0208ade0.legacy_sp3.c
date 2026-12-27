/* func_0208ade0: state-machine setter for data_021022e0 (a small struct:
 * int state @+0, function pointer @+4). No-op if arg0 equals the current
 * state; if the OLD state was 1, fire SNDi_SetSurroundDecay(0) first. Then
 * disable IRQ, call MIi_CpuClear16(0, &data_021022f8, 0xc0), store the
 * new state, and dispatch on arg0 (0-3, default) to pick the @+4
 * function pointer, mirroring the jump table's body-address order
 * (case1, case2, case3, case0, default). Restore IRQ; if arg0==1,
 * call SNDi_SetSurroundDecay(0x3000). */

#include <nitro/mi.h>
#include <nitro/os_irq.h>

extern int data_021022e0;
extern char data_021022f8[];
extern void SNDi_SetSurroundDecay(int decay);
extern void func_0208aba8(short *a, short *b, unsigned int size, void *state);
extern void func_0208a9b0(short *a, short *b, unsigned int size, void *state);
extern void func_0208a968(short *a, short *b, unsigned int size);
extern void func_0208ad48(void);

void func_0208ade0(int arg0) {
    int old;
    int irq;

    old = data_021022e0;
    if (arg0 == old)
        return;

    if (old == 1)
        SNDi_SetSurroundDecay(0);

    irq = OS_DisableIrq();
    MIi_CpuClear16(0, data_021022f8, 0xc0);
    data_021022e0 = arg0;

    switch (arg0) {
    case 1:
        *(void **)((char *)&data_021022e0 + 4) = func_0208aba8;
        break;
    case 2:
        *(void **)((char *)&data_021022e0 + 4) = func_0208a9b0;
        break;
    case 3:
        *(void **)((char *)&data_021022e0 + 4) = func_0208a968;
        break;
    case 0:
        *(void **)((char *)&data_021022e0 + 4) = func_0208ad48;
        break;
    default:
        *(void **)((char *)&data_021022e0 + 4) = func_0208ad48;
        break;
    }

    {
        int result = OS_RestoreIrq(irq);
        if (arg0 != 1)
            return;
    }

    SNDi_SetSurroundDecay(0x3000);
}
