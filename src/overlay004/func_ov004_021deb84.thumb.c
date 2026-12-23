#pragma thumb on
#include "ov004_aoss.h"
/* Starts a scan, for one bssid or any and for one name or any. */
int func_ov004_021deb84(const u8 *bssid, const u8 *name, int nameLength, u32 channels) {
    int i;
    int irq = OS_DisableIrq();
    data_ov004_02292544 = channels;
    if (bssid != 0) {
        for (i = 0; i < 6; i++) data_ov004_02292568[i] = *bssid++;
        data_ov004_02292550 = data_ov004_02292568;
    } else {
        func_020945f4(data_ov004_02292568, 0xff, 6);
        data_ov004_02292550 = data_020bee7c;
    }
    if (name != 0 && nameLength > 0 && nameLength <= 0x20) {
        for (i = 0; i < nameLength; i++) data_ov004_02292570[i] = *name++;
        for (; i < 0x20; i++) data_ov004_02292570[i] = 0;
        data_ov004_02292554 = data_ov004_02292570;
    } else {
        func_020945f4(data_ov004_02292570, 0xff, 0x20);
        data_ov004_02292554 = data_020bee84;
    }
    if (data_ov004_02292558 == 3) {
        if (func_0207be90(data_ov004_02292550, data_ov004_02292554, data_ov004_02292544) == 3) {
            data_ov004_02292558 = 6;
            OS_RestoreIrq(irq);
            return 1;
        }
    } else if (func_ov004_021dece4() == 1) {
        data_ov004_02292558 = 6;
        OS_RestoreIrq(irq);
        return 1;
    }
    OS_RestoreIrq(irq);
    return 0;
}
