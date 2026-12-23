/* func_020322fc: IRQ-bracketed global u32 getter — `return *data_0219b1d4`. */

#include <nitro/os_irq.h>

extern int  data_0219b1d4;

int func_020322fc(void) {
    int saved = OS_DisableIrq();
    int v = data_0219b1d4;
    OS_RestoreIrq(saved);
    return v;
}
