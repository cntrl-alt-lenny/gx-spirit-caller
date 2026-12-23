#include "ov004_wifi.h"

extern const u8 data_ov004_02208f70[];
extern const u8 data_ov004_02208f80[][BAR_BUTTONS];

void func_ov004_021e36f4(int kind)
{
    int count = data_ov004_02208f70[kind];
    int i;

    data_ov004_02293ac8 = func_ov004_021ff97c(sizeof(ButtonBar), 4);
    data_ov004_02293ac8->result = -2;
    data_ov004_02293ac8->layout = kind;
    for (i = 0; i < count; i++) {
        data_ov004_02293ac8->buttons[i] = func_ov004_021fe7a8(0, data_ov004_02208f80[kind][i], 1);
        func_ov004_021fe1b0(data_ov004_02293ac8->buttons[i], -1, 1);
    }
    data_ov004_02293ac8->frame = func_ov004_021fe7a8(0, 1, 1);
    func_ov004_021fe1b0(data_ov004_02293ac8->frame, -1, 1);
    func_ov004_021e3574(0xc0);
    data_ov004_02293ac8->slideTask = func_ov004_02200b60(0, func_ov004_021e3500, 0, 0x78);
}
