#pragma thumb on
#include "ov004_warp.h"
/* Rounds an address up to a multiple of 32; the sum is a 64-bit one. */
#define ALIGN32(p) ((u32)(((u64)(u32)(p) + 31) & ~31))

/* Starts the driver, with room for `count` networks. Returns 1, or the error below
 * 0. */
int func_ov004_021e24f0(int count) {
    int running = 1;
    int message;
    int result;
    data_ov004_02292600 = count;
    func_ov004_021e2640();
    data_ov004_022925e4 = data_ov004_02292594(count * 0xd0 + 0x24d0 + count * sizeof(WMBssDesc));
    if (data_ov004_022925e4 == 0) return -1;
    data_ov004_022925d0 = (u8 *)ALIGN32(data_ov004_022925e4);
    data_ov004_022925ec = (WMBssDesc *)ALIGN32(data_ov004_022925d0 + (count * 0xd0 + 0x2490));
    if (func_ov004_021e26e8(func_ov004_021e25c4, data_ov004_022925d0, count * 0xd0 + 0x2490) == 0) return -2;
    do {
        func_02091768(10);
        while ((message = func_ov004_021e2600()) != 0) {
            switch (message) {
            case 4:
            case 5:
                break;
            case 6:
                running = 0;
                result = 1;
                break;
            default:
                running = 0;
                result = -2;
                break;
            }
        }
    } while (running);
    return result;
}
