#include "ov004_wifi.h"

extern const u8 data_ov004_02208d10[];
extern const UiPoint data_ov004_02208d18[];
extern const UiPoint data_ov004_02208d08;
extern const u8 data_ov004_02208d30[][BAR_BUTTONS];

void func_ov004_021e3360(int base)
{
    u8 count = data_ov004_02208d10[data_ov004_02293868->layout];
    int y = base + data_ov004_02208d18[0].y - data_ov004_02208d08.y;
    int i;

    func_ov004_021fdfc4(data_ov004_02293868->frame, -1, data_ov004_02208d08.x, base);
    for (i = 0; i < count; i++) {
        func_ov004_021fdfc4(data_ov004_02293868->buttons[i], -1,
                            data_ov004_02208d18[data_ov004_02208d30[data_ov004_02293868->layout][i]].x, y);
    }
}
