#pragma thumb on
#include "ov004_warp.h"
/* Starts a scan, for one bssid or any and for one name or any. With the driver
 * idle, the bssid asked for is not data_ov004_022925d4 but the buffer: all 0xff,
 * the same bytes, when any will do. */
int func_ov004_021e2938(const u8 *bssid, const u8 *name, int nameLength, u32 channels) {
    int i;
    int irq = OS_DisableIrq();
    data_ov004_022925f0 = channels;
    data_ov004_022925d4 = data_ov004_02292624;
    if (bssid != 0) {
        for (i = 0; i < 6; i++) data_ov004_02292624[i] = *bssid++;
    } else {
        func_020945f4(data_ov004_02292624, 0xff, 6);
        data_ov004_022925d4 = data_020bee7c;
    }
    data_ov004_022925d8 = data_ov004_02292684;
    if (name != 0 && nameLength > 0 && nameLength < 0x20) {
        for (i = 0; i < nameLength; i++) data_ov004_02292684[i] = *name++;
        for (; i < 0x20; i++) data_ov004_02292684[i] = 0;
    } else {
        func_020945f4(data_ov004_02292684, 0xff, 0x20);
        data_ov004_022925d8 = data_020bee84;
    }
    if (data_ov004_022925bc == 3) {
        if (func_0207be90(data_ov004_02292624, data_ov004_022925d8, data_ov004_022925f0) == 3) {
            data_ov004_022925bc = 6;
            OS_RestoreIrq(irq);
            return 1;
        }
    } else if (func_ov004_021e2a90() == 1) {
        data_ov004_022925bc = 6;
        OS_RestoreIrq(irq);
        return 1;
    }
    OS_RestoreIrq(irq);
    return 0;
}
