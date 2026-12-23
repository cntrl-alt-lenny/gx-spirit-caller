#pragma thumb on
#include "ov004_aoss.h"
/* Starts a scan, for one bssid or any and for one name or any. */
int func_ov004_021de970(const u8 *bssid, const u8 *name, int nameLength, u32 channels) {
    int i;
    int irq = OS_DisableIrq();
    data_ov004_022922e4 = channels;
    if (bssid != 0) {
        for (i = 0; i < 6; i++) data_ov004_02292308[i] = *bssid++;
        data_ov004_022922f0 = data_ov004_02292308;
    } else {
        func_02094500(data_ov004_02292308, 0xff, 6);
        data_ov004_022922f0 = data_020bed88;
    }
    if (name != 0 && nameLength > 0 && nameLength <= 0x20) {
        for (i = 0; i < nameLength; i++) data_ov004_02292310[i] = *name++;
        for (; i < 0x20; i++) data_ov004_02292310[i] = 0;
        data_ov004_022922f4 = data_ov004_02292310;
    } else {
        func_02094500(data_ov004_02292310, 0xff, 0x20);
        data_ov004_022922f4 = data_020bed90;
    }
    if (data_ov004_022922f8 == 3) {
        if (func_0207bda8(data_ov004_022922f0, data_ov004_022922f4, data_ov004_022922e4) == 3) {
            data_ov004_022922f8 = 6;
            OS_RestoreIrq(irq);
            return 1;
        }
    } else if (func_ov004_021dead0() == 1) {
        data_ov004_022922f8 = 6;
        OS_RestoreIrq(irq);
        return 1;
    }
    OS_RestoreIrq(irq);
    return 0;
}
