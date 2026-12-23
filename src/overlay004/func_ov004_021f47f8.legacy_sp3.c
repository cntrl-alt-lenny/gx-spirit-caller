#include "ov004_wifi.h"

/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiRectColumn data_ov004_0220976c[];
extern const UiRectColumn data_ov004_0220976e[];
extern const UiRectColumn data_ov004_02209770[];
extern const UiRectColumn data_ov004_02209772[];

void func_ov004_021f47f8(void) {
    unsigned int i = data_ov004_02293bf0;
    if (i < 4) {
        func_ov004_021e3bf8(data_ov004_0220976c[i][0], data_ov004_02209770[i][0],
                            data_ov004_0220976e[i][0], data_ov004_02209772[i][0]);
    } else {
        func_ov004_021e3ce4(0, data_ov004_0220976c[i][0], data_ov004_02209770[i][0],
                            data_ov004_0220976e[i][0]);
    }
}
