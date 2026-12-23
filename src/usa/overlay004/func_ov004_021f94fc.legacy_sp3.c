#include "ov004_wifi.h"

extern unsigned char data_ov004_0220967c[][5];
extern unsigned char data_ov004_0220968c[][5];
extern const UiPoint data_ov004_0220969c[];

void func_ov004_021f94fc(int type) {
    int i;

    data_ov004_022939dc = func_ov004_021ff71c(0x1c, 4);
    for (i = 0; i < 5; i++) {
        data_ov004_022939dc->sprites[i] = func_ov004_021fe548(1, data_ov004_0220967c[type][i], 1);
        func_ov004_021fdf50(data_ov004_022939dc->sprites[i], -1, 0);
        func_ov004_021fdfc4(data_ov004_022939dc->sprites[i], -1, -0x2a, data_ov004_0220969c[i].y);
        func_ov004_021fe0d0(data_ov004_022939dc->sprites[i], -1, 0, data_ov004_0220968c[type][i]);
    }
    data_ov004_022939dc->task = func_ov004_02200900(0, func_ov004_021f9418, 0, 0x78);
    func_ov004_021f8ac0(type);
    func_ov004_021f8988(0xd);
}
