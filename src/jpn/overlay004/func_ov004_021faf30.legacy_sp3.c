#include "ov004_wifi.h"

extern int OS_DisableIrq(void);
extern void OS_RestoreIrq(int irq);
extern int func_020a1b54(unsigned int x, unsigned int mode);
extern void func_020a374c(unsigned int id);

void func_ov004_021faf30(void) {
    unsigned short i;
    unsigned short result = 0;

    for (i = 1; i < 16; i++) {
        int bit = 1 << i;
        if (data_ov004_022939e8->status.bootableBmp & bit) {
            if (func_020a1b54(i, 3)) {
                result |= bit;
            } else {
                unsigned short keep = ~bit;
                int irq = OS_DisableIrq();
                data_ov004_022939e8->status.connectBmp &= keep;
                data_ov004_022939e8->status.requestBmp &= keep;
                data_ov004_022939e8->status.entryBmp &= keep;
                data_ov004_022939e8->status.downloadBmp &= keep;
                data_ov004_022939e8->status.bootableBmp &= keep;
                data_ov004_022939e8->status.rebootBmp &= keep;
                OS_RestoreIrq(irq);
                func_020a374c(i);
            }
        }
    }
    if (result == 0) {
        func_ov004_021fabc0(7);
    } else {
        func_ov004_021fabc0(4);
    }
}
