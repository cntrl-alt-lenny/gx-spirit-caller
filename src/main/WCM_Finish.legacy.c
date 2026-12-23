/* WCM_Finish: IRQ-guarded guard chain. If data_021a088c is set and
 * its field at +0x2260 equals 1, clear data_021a088c and return 0;
 * otherwise return 1. Never assessed as a C-match target before this
 * round (brief 655 review found no duplicate-address evidence).
 */

#include <nitro/os_irq.h>

extern void *data_021a088c;

int WCM_Finish(void) {
    int saved = OS_DisableIrq();
    void *p = data_021a088c;

    if (p == 0) {
        OS_RestoreIrq(saved);
        return 1;
    }

    if (*(int *)((char *)p + 0x2260) != 1) {
        OS_RestoreIrq(saved);
        return 1;
    }

    data_021a088c = 0;
    OS_RestoreIrq(saved);
    return 0;
}
