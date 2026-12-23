#include "ov004_wifi.h"

extern u8 data_ov004_0220967c[][5];
extern u8 data_ov004_0220968c[][5];
extern const UiPoint data_ov004_0220969c[];

void func_ov004_021f8f5c(int page) {
    int i;

    for (i = 0; i < 5; i += 2) {
        func_ov004_021fe5c8(1, data_ov004_0220967c[page][i], func_ov004_021fe218(data_ov004_022939dc->sprites[i], 0));
        func_ov004_021fdf50(data_ov004_022939dc->sprites[i], -1, 0);
        func_ov004_021fdfc4(data_ov004_022939dc->sprites[i], -1, data_ov004_0220969c[i].x, data_ov004_0220969c[i].y);
        func_ov004_021fe0d0(data_ov004_022939dc->sprites[i], -1, 0, data_ov004_0220968c[page][i]);
    }
    func_ov004_021f8ac0(page);
}
