#include "ov004_wifi.h"

extern const UiArea data_ov004_02208fb0;

void func_ov004_021e3a0c(int index) {
    UiCanvas *window;
    u16 *text;

    window = func_ov004_021ff18c(0, 0);
    text = func_ov004_021e7f04(data_ov004_02293b5c, index);
    func_ov004_021fee8c(window, data_ov004_02208fb0.x, data_ov004_02208fb0.y,
                        data_ov004_02208fb0.width, data_ov004_02208fb0.height,
                        2, func_ov004_021e3924(), text);
    func_ov004_021fedac(window);
}
