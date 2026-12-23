#include "ov004_wifi.h"

extern void func_020a374c(unsigned int id);
extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int state);

void func_ov004_021fb0a4(void) {
    u16 id;
    int irq;

    func_ov004_021fabc0(3);
    for (id = 1; id < 16; id++) {
        if ((data_ov004_022939e8->status.connectBmp & (1 << id)) && !(data_ov004_022939e8->status.requestBmp & (1 << id))) {
            if (!(data_ov004_022939e8->status.entryBmp & (1 << id))) {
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
                func_ov004_021fb190(id);
            }
        }
    }
}
