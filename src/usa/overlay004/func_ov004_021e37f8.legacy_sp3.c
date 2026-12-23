#include "ov004_wifi.h"

extern const UiArea data_ov004_02208d50;

void func_ov004_021e37f8(int index) {
    UiCanvas *window;
    u16 *text;

    window = func_ov004_021fef2c(0, 0);
    text = func_ov004_021e7cf0(data_ov004_022938fc, index);
    func_ov004_021fec2c(window, data_ov004_02208d50.x, data_ov004_02208d50.y,
                        data_ov004_02208d50.width, data_ov004_02208d50.height,
                        2, func_ov004_021e3710(), text);
    func_ov004_021feb4c(window);
}
