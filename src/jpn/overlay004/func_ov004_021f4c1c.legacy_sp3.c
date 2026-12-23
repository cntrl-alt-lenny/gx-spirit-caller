#include "ov004_wifi.h"

extern const UiPoint data_ov004_022094bc[];
extern const u8 data_ov004_02209490[];

void func_ov004_021f4c1c(void) {
    int type;
    int i;

    for (i = 0; i < 3; i++) {
        type = func_ov004_021f8448(i);
        if (type == 0xff) {
            type = 3;
        } else {
            data_ov004_02293994->eraseButtons[i] = func_ov004_021fe548(0, 0x11, 1);
            func_ov004_021fdfc4(data_ov004_02293994->eraseButtons[i], -1,
                                data_ov004_022094bc[i + 3].x, data_ov004_022094bc[i + 3].y);
            func_ov004_021fdf50(data_ov004_02293994->eraseButtons[i], -1, 3);
        }
        data_ov004_02293994->slots[i] = func_ov004_021fe548(0, data_ov004_02209490[type], 1);
        func_ov004_021fdfc4(data_ov004_02293994->slots[i], -1,
                            data_ov004_022094bc[i].x, data_ov004_022094bc[i].y);
        func_ov004_021fdf50(data_ov004_02293994->slots[i], -1, 3);
    }
}
