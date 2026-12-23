#include "ov004_wifi.h"

extern const UiRect data_ov004_02209218[];
/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiRectColumn data_ov004_02209230[];
extern const UiRectColumn data_ov004_02209232[];
extern const UiRectColumn data_ov004_02209234[];
extern const UiRectColumn data_ov004_02209236[];
extern u8 data_ov004_0229390c;

void func_ov004_021e9d8c(void)
{
    int i;

    for (i = 0; i < 3U; i++) {
        if (func_ov004_021ff9f0(&data_ov004_02209218[i])) {
            func_ov004_021e347c(1);
            data_ov004_0229390c = i;
            func_ov004_021e39e4(data_ov004_02209230[data_ov004_0229390c][0],
                                data_ov004_02209234[data_ov004_0229390c][0],
                                data_ov004_02209232[data_ov004_0229390c][0],
                                data_ov004_02209236[data_ov004_0229390c][0]);
            return;
        }
    }
    if (func_ov004_021ffb10(1)) {
        func_ov004_021e347c(1);
    } else if (func_ov004_021ffb10(2)) {
        func_ov004_021e347c(0);
    } else if (func_ov004_021ffaec(0x40)) {
        func_ov004_021e9a64(1);
    } else if (func_ov004_021ffaec(0x80)) {
        func_ov004_021e9a64(3);
    }
}
