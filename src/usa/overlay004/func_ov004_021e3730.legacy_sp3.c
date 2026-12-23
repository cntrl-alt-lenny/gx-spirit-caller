#include "ov004_wifi.h"

extern u16 data_ov004_02208d58[];
extern u16 data_ov004_02208d78[][2];
extern u16 data_ov004_02208d7a[][2];

void func_ov004_021e3730(u16 *a, int b) {
    UiCanvas *text = func_ov004_021fef2c(0, 0);
    u16 *str = func_ov004_021e7cf0(data_ov004_022938fc, b);

    func_ov004_021fec2c(text, data_ov004_02208d58[0], data_ov004_02208d58[1], data_ov004_02208d58[2],
                        data_ov004_02208d58[3], 2, func_ov004_021e3710(), str);
    func_ov004_021fed70(text, data_ov004_02208d78[func_ov004_021e76bc()][0],
                        data_ov004_02208d7a[func_ov004_021e76bc()][0], 2, 0x209, a);
    func_ov004_021feb4c(text);
}
