#include "ov004_wifi.h"

extern unsigned char data_ov004_0229394c;
/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiRectColumn data_ov004_022092b8[];
extern const UiRectColumn data_ov004_022092ba[];
extern const UiRectColumn data_ov004_022092bc[];

void func_ov004_021ec984(void) {
    unsigned int i =data_ov004_0229394c;
    func_ov004_021e3ad0(i < 4 ? 2 : 3, data_ov004_022092b8[i][0],
                        data_ov004_022092bc[i][0], data_ov004_022092ba[i][0]);
}
