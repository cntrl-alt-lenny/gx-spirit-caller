#include "ov004_wifi.h"

#define MENU_ENTRIES 4

extern signed char data_ov004_022097c8[][4][4];
/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiRectColumn data_ov004_02209828[2][MENU_ENTRIES];
extern const UiRectColumn data_ov004_0220982a[2][MENU_ENTRIES];
extern const UiRectColumn data_ov004_0220982c[2][MENU_ENTRIES];
extern const UiRectColumn data_ov004_0220982e[2][MENU_ENTRIES];
extern signed char data_ov004_02293bf8;
extern signed char data_ov004_02293bfc;

void func_ov004_021f5178(int dir)
{
    int cur = data_ov004_02293bfc;
    int next = data_ov004_022097c8[func_ov004_021e7898(1)][cur][dir];

    if (next == -1) {
        return;
    }
    if (next == 0) {
        data_ov004_02293bf8 = cur;
    }
    if (next == -2) {
        data_ov004_02293bfc = data_ov004_02293bf8;
    } else {
        data_ov004_02293bfc = next;
    }
    func_ov004_021f8be8(8);
    func_ov004_021e3bf8(data_ov004_02209828[func_ov004_021e7898(1)][data_ov004_02293bfc][0],
                        data_ov004_0220982c[func_ov004_021e7898(1)][data_ov004_02293bfc][0],
                        data_ov004_0220982a[func_ov004_021e7898(1)][data_ov004_02293bfc][0],
                        data_ov004_0220982e[func_ov004_021e7898(1)][data_ov004_02293bfc][0]);
}
