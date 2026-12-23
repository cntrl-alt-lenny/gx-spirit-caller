#pragma thumb on
#include "ov004_warp.h"
/* Starts a scan, for one bssid or any and for one name or any. With the driver
 * idle, the bssid asked for is not data_ov004_02292374 but the buffer: all 0xff,
 * the same bytes, when any will do. */
int func_ov004_021e2724(const u8 *bssid, const u8 *name, int nameLength, u32 channels) {
    int i;
    int irq = OS_DisableIrq();
    data_ov004_02292390 = channels;
    data_ov004_02292374 = data_ov004_022923c4;
    if (bssid != 0) {
        for (i = 0; i < 6; i++) data_ov004_022923c4[i] = *bssid++;
    } else {
        func_02094500(data_ov004_022923c4, 0xff, 6);
        data_ov004_02292374 = data_020bed88;
    }
    data_ov004_02292378 = data_ov004_02292424;
    if (name != 0 && nameLength > 0 && nameLength < 0x20) {
        for (i = 0; i < nameLength; i++) data_ov004_02292424[i] = *name++;
        for (; i < 0x20; i++) data_ov004_02292424[i] = 0;
    } else {
        func_02094500(data_ov004_02292424, 0xff, 0x20);
        data_ov004_02292378 = data_020bed90;
    }
    if (data_ov004_0229235c == 3) {
        if (func_0207bda8(data_ov004_022923c4, data_ov004_02292378, data_ov004_02292390) == 3) {
            data_ov004_0229235c = 6;
            OS_RestoreIrq(irq);
            return 1;
        }
    } else if (func_ov004_021e287c() == 1) {
        data_ov004_0229235c = 6;
        OS_RestoreIrq(irq);
        return 1;
    }
    OS_RestoreIrq(irq);
    return 0;
}
