#include "ov004_wifi.h"

extern const u8 data_ov004_02208f70[];
extern const UiPoint data_ov004_02208f78[];
extern const UiPoint data_ov004_02208f68;
extern const u8 data_ov004_02208f90[][BAR_BUTTONS];

void func_ov004_021e3574(int base)
{
    u8 count = data_ov004_02208f70[data_ov004_02293ac8->layout];
    int y = base + data_ov004_02208f78[0].y - data_ov004_02208f68.y;
    int i;

    func_ov004_021fe224(data_ov004_02293ac8->frame, -1, data_ov004_02208f68.x, base);
    for (i = 0; i < count; i++) {
        func_ov004_021fe224(data_ov004_02293ac8->buttons[i], -1,
                            data_ov004_02208f78[data_ov004_02208f90[data_ov004_02293ac8->layout][i]].x, y);
    }
}
