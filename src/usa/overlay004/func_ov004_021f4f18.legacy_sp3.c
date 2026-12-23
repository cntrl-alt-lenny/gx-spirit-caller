#include "ov004_wifi.h"

#define MENU_ENTRIES 4

extern signed char data_ov004_02209568[][4][4];
/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiRectColumn data_ov004_022095c8[2][MENU_ENTRIES];
extern const UiRectColumn data_ov004_022095ca[2][MENU_ENTRIES];
extern const UiRectColumn data_ov004_022095cc[2][MENU_ENTRIES];
extern const UiRectColumn data_ov004_022095ce[2][MENU_ENTRIES];
extern signed char data_ov004_02293998;
extern signed char data_ov004_0229399c;

void func_ov004_021f4f18(int dir)
{
    int cur = data_ov004_0229399c;
    int next = data_ov004_02209568[func_ov004_021e7684(1)][cur][dir];

    if (next == -1) {
        return;
    }
    if (next == 0) {
        data_ov004_02293998 = cur;
    }
    if (next == -2) {
        data_ov004_0229399c = data_ov004_02293998;
    } else {
        data_ov004_0229399c = next;
    }
    func_ov004_021f8988(8);
    func_ov004_021e39e4(data_ov004_022095c8[func_ov004_021e7684(1)][data_ov004_0229399c][0],
                        data_ov004_022095cc[func_ov004_021e7684(1)][data_ov004_0229399c][0],
                        data_ov004_022095ca[func_ov004_021e7684(1)][data_ov004_0229399c][0],
                        data_ov004_022095ce[func_ov004_021e7684(1)][data_ov004_0229399c][0]);
}
