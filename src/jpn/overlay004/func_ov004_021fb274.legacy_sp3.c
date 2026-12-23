#include "ov004_wifi.h"

extern int func_020a1b54(unsigned int x, unsigned int mode);
extern void func_020a374c(unsigned int id);
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int state);

void func_ov004_021fb274(u16 id) {
    int irq;

    if (func_020a1b54(id, 0) == 0) {
        u16 mask = ~(1 << id);

        irq = OS_DisableIrq();
        data_ov004_022939e8->status.connectBmp &= mask;
        data_ov004_022939e8->status.requestBmp &= mask;
        data_ov004_022939e8->status.entryBmp &= mask;
        data_ov004_022939e8->status.downloadBmp &= mask;
        data_ov004_022939e8->status.bootableBmp &= mask;
        data_ov004_022939e8->status.rebootBmp &= mask;
        OS_RestoreIrq(irq);
        func_020a374c(id);
    } else {
        irq = OS_DisableIrq();
        data_ov004_022939e8->status.requestBmp &= ~(1 << id);
        data_ov004_022939e8->status.connectBmp &= ~(1 << id);
        OS_RestoreIrq(irq);
    }
}
