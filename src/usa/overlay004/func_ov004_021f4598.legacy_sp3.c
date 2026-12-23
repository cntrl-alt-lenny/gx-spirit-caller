#include "ov004_wifi.h"

/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiRectColumn data_ov004_0220950c[];
extern const UiRectColumn data_ov004_0220950e[];
extern const UiRectColumn data_ov004_02209510[];
extern const UiRectColumn data_ov004_02209512[];

void func_ov004_021f4598(void) {
    unsigned int i = data_ov004_02293990;
    if (i < 4) {
        func_ov004_021e39e4(data_ov004_0220950c[i][0], data_ov004_02209510[i][0],
                            data_ov004_0220950e[i][0], data_ov004_02209512[i][0]);
    } else {
        func_ov004_021e3ad0(0, data_ov004_0220950c[i][0], data_ov004_02209510[i][0],
                            data_ov004_0220950e[i][0]);
    }
}
