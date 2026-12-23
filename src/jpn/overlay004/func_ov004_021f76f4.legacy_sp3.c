#include "ov004_wifi.h"

extern u8 data_ov004_02209620[];

void func_ov004_021f76f4(int kind, int height, u16 x, u16 y, int width) {
    data_ov004_022939c8 = func_ov004_021ff71c(0x20, 4);
    data_ov004_022939c8->size = kind;
    data_ov004_022939c8->length = height;
    data_ov004_022939c8->position = width;
    func_ov004_021ff2fc(x, y, &data_ov004_022939c8->corner);
    data_ov004_022939c8->thumb = func_ov004_021fe548(0, data_ov004_02209620[kind], 1);
    func_ov004_021fdfc4(data_ov004_022939c8->thumb, -1, x, y + width);
    func_ov004_021fdf50(data_ov004_022939c8->thumb, -1, 1);
    data_ov004_022939c8->task = func_ov004_02200900(0, func_ov004_021f7494, 0, 0x80);
}
