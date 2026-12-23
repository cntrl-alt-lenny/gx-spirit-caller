#include "ov004_wifi.h"

extern int func_020a1c48(unsigned int x, unsigned int mode);
extern void func_020a3840(unsigned int id);
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int state);

void func_ov004_021fb4d4(u16 id) {
    int irq;

    if (func_020a1c48(id, 0) == 0) {
        u16 mask = ~(1 << id);

        irq = OS_DisableIrq();
        data_ov004_02293c48->status.connectBmp &= mask;
        data_ov004_02293c48->status.requestBmp &= mask;
        data_ov004_02293c48->status.entryBmp &= mask;
        data_ov004_02293c48->status.downloadBmp &= mask;
        data_ov004_02293c48->status.bootableBmp &= mask;
        data_ov004_02293c48->status.rebootBmp &= mask;
        OS_RestoreIrq(irq);
        func_020a3840(id);
    } else {
        irq = OS_DisableIrq();
        data_ov004_02293c48->status.requestBmp &= ~(1 << id);
        data_ov004_02293c48->status.connectBmp &= ~(1 << id);
        OS_RestoreIrq(irq);
    }
}
