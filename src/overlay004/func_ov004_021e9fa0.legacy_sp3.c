#include "ov004_wifi.h"

extern const UiRect data_ov004_02209478[];
/* The members by their own symbols: check_references.py refuses base + offset. */
extern const UiRectColumn data_ov004_02209490[];
extern const UiRectColumn data_ov004_02209492[];
extern const UiRectColumn data_ov004_02209494[];
extern const UiRectColumn data_ov004_02209496[];
extern u8 data_ov004_02293b6c;

void func_ov004_021e9fa0(void)
{
    int i;

    for (i = 0; i < 3U; i++) {
        if (func_ov004_021ffc50(&data_ov004_02209478[i])) {
            func_ov004_021e3690(1);
            data_ov004_02293b6c = i;
            func_ov004_021e3bf8(data_ov004_02209490[data_ov004_02293b6c][0],
                                data_ov004_02209494[data_ov004_02293b6c][0],
                                data_ov004_02209492[data_ov004_02293b6c][0],
                                data_ov004_02209496[data_ov004_02293b6c][0]);
            return;
        }
    }
    if (func_ov004_021ffd70(1)) {
        func_ov004_021e3690(1);
    } else if (func_ov004_021ffd70(2)) {
        func_ov004_021e3690(0);
    } else if (func_ov004_021ffd4c(0x40)) {
        func_ov004_021e9c78(1);
    } else if (func_ov004_021ffd4c(0x80)) {
        func_ov004_021e9c78(3);
    }
}
