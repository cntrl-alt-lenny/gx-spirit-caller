#include "ov004_wifi.h"

extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int mask);

int func_ov004_021faa84(int idx)
{
    ParentStatus local;
    int irq = OS_DisableIrq();
    u16 mask = 1 << idx;
    ParentStatus *s = &data_ov004_022939e8->status;

    if (!(s->connectBmp & mask)) {
        OS_RestoreIrq(irq);
        return 0;
    }
    func_02094688(s, &local, sizeof(local));
    OS_RestoreIrq(irq);
    if (local.requestBmp & mask) return 2;
    if (local.entryBmp & mask) return 3;
    if (local.downloadBmp & mask) return 4;
    if (local.bootableBmp & mask) return 5;
    return (local.rebootBmp & mask) ? 6 : 1;
}
