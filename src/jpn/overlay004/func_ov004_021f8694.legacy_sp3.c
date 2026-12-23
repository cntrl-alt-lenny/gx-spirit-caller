#include "ov004_wifi.h"

void func_ov004_021f8694(const u8 *key) {
    u8 *dst;
    int i;
    int length;

    func_02094500(data_ov004_022939d0->current.data.wepKeys, 0, 0x10);
    length = func_ov004_022004e0(key, 0x20);
    switch (length) {
    case 0:
    case 10:
    case 26:
    case 32:
        data_ov004_022939d0->current.data.wepFormat = 0;
        dst = data_ov004_022939d0->current.data.wepKeys[0];
        for (i = 0; i < length; i += 2, dst++) {
            int high = func_ov004_021f7d28(key[i]);
            int low = func_ov004_021f7d28(key[i + 1]);
            *dst = (high << 4) + low;
        }
        break;
    default:
        data_ov004_022939d0->current.data.wepFormat = 1;
        func_02094688(key, data_ov004_022939d0->current.data.wepKeys, 0x10);
        break;
    }

    switch (length) {
    case 0:
        data_ov004_022939d0->current.data.wepMode = 0;
        break;
    case 5:
    case 10:
        data_ov004_022939d0->current.data.wepMode = 1;
        break;
    case 13:
    case 26:
        data_ov004_022939d0->current.data.wepMode = 2;
        break;
    default:
        data_ov004_022939d0->current.data.wepMode = 3;
        break;
    }
}
