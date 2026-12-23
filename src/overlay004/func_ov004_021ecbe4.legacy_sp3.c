#include "ov004_wifi.h"

extern unsigned char data_ov004_02293bac;
/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiRectColumn data_ov004_02209518[];
extern const UiRectColumn data_ov004_0220951a[];
extern const UiRectColumn data_ov004_0220951c[];

void func_ov004_021ecbe4(void) {
    unsigned int i =data_ov004_02293bac;
    func_ov004_021e3ce4(i < 4 ? 2 : 3, data_ov004_02209518[i][0],
                        data_ov004_0220951c[i][0], data_ov004_0220951a[i][0]);
}
