#include "ov004_wifi.h"

extern const u8 data_ov004_02208d10[];
extern const u8 data_ov004_02208d20[][BAR_BUTTONS];

void func_ov004_021e34e0(int kind)
{
    int count = data_ov004_02208d10[kind];
    int i;

    data_ov004_02293868 = func_ov004_021ff71c(sizeof(ButtonBar), 4);
    data_ov004_02293868->result = -2;
    data_ov004_02293868->layout = kind;
    for (i = 0; i < count; i++) {
        data_ov004_02293868->buttons[i] = func_ov004_021fe548(0, data_ov004_02208d20[kind][i], 1);
        func_ov004_021fdf50(data_ov004_02293868->buttons[i], -1, 1);
    }
    data_ov004_02293868->frame = func_ov004_021fe548(0, 1, 1);
    func_ov004_021fdf50(data_ov004_02293868->frame, -1, 1);
    func_ov004_021e3360(0xc0);
    data_ov004_02293868->slideTask = func_ov004_02200900(0, func_ov004_021e32ec, 0, 0x78);
}
