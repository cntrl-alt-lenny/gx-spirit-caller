#pragma thumb on
#include "ov004_warp.h"
/* Rounds an address up to a multiple of 32; the sum is a 64-bit one. */
#define ALIGN32(p) ((u32)(((u64)(u32)(p) + 31) & ~31))

/* Starts the driver, with room for `count` networks. Returns 1, or the error below
 * 0. */
int func_ov004_021e22dc(int count) {
    int running = 1;
    int message;
    int result;
    data_ov004_022923a0 = count;
    func_ov004_021e242c();
    data_ov004_02292384 = data_ov004_02292334(count * 0xd0 + 0x24d0 + count * sizeof(WMBssDesc));
    if (data_ov004_02292384 == 0) return -1;
    data_ov004_02292370 = (u8 *)ALIGN32(data_ov004_02292384);
    data_ov004_0229238c = (WMBssDesc *)ALIGN32(data_ov004_02292370 + (count * 0xd0 + 0x2490));
    if (func_ov004_021e24d4(func_ov004_021e23b0, data_ov004_02292370, count * 0xd0 + 0x2490) == 0) return -2;
    do {
        func_02091680(10);
        while ((message = func_ov004_021e23ec()) != 0) {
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
