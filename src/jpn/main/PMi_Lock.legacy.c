/* PMi_Lock: IRQ-bracketed test-and-set on data_021a8304.
 * Returns 1 if it acquired (was 0, set to 1); 0 if already set.
 * Has Style A epilogue (sub sp #4 + ldmia {lr} + bx).
 */

#include <nitro/os_irq.h>

extern int  data_021a8304;

int PMi_Lock(void) {
    int saved = OS_DisableIrq();
    if (data_021a8304 != 0) {
        OS_RestoreIrq(saved);
        return 0;
    }
    data_021a8304 = 1;
    OS_RestoreIrq(saved);
    return 1;
}
