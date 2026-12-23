#include "ov004_wifi.h"

extern const UiPoint data_ov004_0220971c[];
extern const u8 data_ov004_022096f0[];

void func_ov004_021f4e7c(void) {
    int type;
    int i;

    for (i = 0; i < 3; i++) {
        type = func_ov004_021f86a8(i);
        if (type == 0xff) {
            type = 3;
        } else {
            data_ov004_02293bf4->eraseButtons[i] = func_ov004_021fe7a8(0, 0x11, 1);
            func_ov004_021fe224(data_ov004_02293bf4->eraseButtons[i], -1,
                                data_ov004_0220971c[i + 3].x, data_ov004_0220971c[i + 3].y);
            func_ov004_021fe1b0(data_ov004_02293bf4->eraseButtons[i], -1, 3);
        }
        data_ov004_02293bf4->slots[i] = func_ov004_021fe7a8(0, data_ov004_022096f0[type], 1);
        func_ov004_021fe224(data_ov004_02293bf4->slots[i], -1,
                            data_ov004_0220971c[i].x, data_ov004_0220971c[i].y);
        func_ov004_021fe1b0(data_ov004_02293bf4->slots[i], -1, 3);
    }
}
