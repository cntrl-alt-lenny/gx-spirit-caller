#include "ov004_wifi.h"

extern u16 data_ov004_02208fb8[];
extern u16 data_ov004_02208fd8[][2];
extern u16 data_ov004_02208fda[][2];

void func_ov004_021e3944(u16 *a, int b) {
    UiCanvas *text = func_ov004_021ff18c(0, 0);
    u16 *str = func_ov004_021e7f04(data_ov004_02293b5c, b);

    func_ov004_021fee8c(text, data_ov004_02208fb8[0], data_ov004_02208fb8[1], data_ov004_02208fb8[2],
                        data_ov004_02208fb8[3], 2, func_ov004_021e3924(), str);
    func_ov004_021fefd0(text, data_ov004_02208fd8[func_ov004_021e78d0()][0],
                        data_ov004_02208fda[func_ov004_021e78d0()][0], 2, 0x209, a);
    func_ov004_021fedac(text);
}
