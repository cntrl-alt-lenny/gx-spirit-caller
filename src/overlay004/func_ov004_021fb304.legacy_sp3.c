#include "ov004_wifi.h"
#include <nitro/os_irq.h>

extern void MB_DisconnectChild(unsigned int id);

void func_ov004_021fb304(void) {
    u16 id;
    int irq;

    func_ov004_021fae20(3);
    for (id = 1; id < 16; id++) {
        if ((data_ov004_02293c48->status.connectBmp & (1 << id)) && !(data_ov004_02293c48->status.requestBmp & (1 << id))) {
            if (!(data_ov004_02293c48->status.entryBmp & (1 << id))) {
                u16 mask = ~(1 << id);

                irq = OS_DisableIrq();
                data_ov004_02293c48->status.connectBmp &= mask;
                data_ov004_02293c48->status.requestBmp &= mask;
                data_ov004_02293c48->status.entryBmp &= mask;
                data_ov004_02293c48->status.downloadBmp &= mask;
                data_ov004_02293c48->status.bootableBmp &= mask;
                data_ov004_02293c48->status.rebootBmp &= mask;
                OS_RestoreIrq(irq);
                MB_DisconnectChild(id);
            } else {
                func_ov004_021fb3f0(id);
            }
        }
    }
}
