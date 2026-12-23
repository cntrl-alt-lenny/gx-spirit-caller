#include "ov004_wifi.h"

extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int irq);
extern int func_020a1c48(unsigned int x, unsigned int mode);
extern void func_020a3840(unsigned int id);

void func_ov004_021fb190(void) {
    unsigned short i;
    unsigned short result = 0;

    for (i = 1; i < 16; i++) {
        int bit = 1 << i;
        if (data_ov004_02293c48->status.bootableBmp & bit) {
            if (func_020a1c48(i, 3)) {
                result |= bit;
            } else {
                unsigned short keep = ~bit;
                int irq = OS_DisableIrq();
                data_ov004_02293c48->status.connectBmp &= keep;
                data_ov004_02293c48->status.requestBmp &= keep;
                data_ov004_02293c48->status.entryBmp &= keep;
                data_ov004_02293c48->status.downloadBmp &= keep;
                data_ov004_02293c48->status.bootableBmp &= keep;
                data_ov004_02293c48->status.rebootBmp &= keep;
                OS_RestoreIrq(irq);
                func_020a3840(i);
            }
        }
    }
    if (result == 0) {
        func_ov004_021fae20(7);
    } else {
        func_ov004_021fae20(4);
    }
}
