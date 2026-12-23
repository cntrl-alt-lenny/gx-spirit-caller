#include "ov004_wifi.h"

extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int irq);
extern int func_020a1c48(unsigned int x, unsigned int mode);
extern void func_020a3840(unsigned int id);

void func_ov004_021fb5b8(u16 id) {
    u16 mask;
    int irq;
    if (func_020a1c48(id, 1)) return;
    mask = ~(1 << id);
    irq = OS_DisableIrq();
    data_ov004_02293c48->status.connectBmp &= mask;
    data_ov004_02293c48->status.requestBmp &= mask;
    data_ov004_02293c48->status.entryBmp &= mask;
    data_ov004_02293c48->status.downloadBmp &= mask;
    data_ov004_02293c48->status.bootableBmp &= mask;
    data_ov004_02293c48->status.rebootBmp &= mask;
    OS_RestoreIrq(irq);
    func_020a3840(id);
}
