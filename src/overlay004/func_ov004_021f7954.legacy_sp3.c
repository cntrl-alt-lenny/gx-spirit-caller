#include "ov004_wifi.h"

extern u8 data_ov004_02209880[];

void func_ov004_021f7954(int kind, int height, u16 x, u16 y, int width) {
    data_ov004_02293c28 = func_ov004_021ff97c(0x20, 4);
    data_ov004_02293c28->size = kind;
    data_ov004_02293c28->length = height;
    data_ov004_02293c28->position = width;
    func_ov004_021ff55c(x, y, &data_ov004_02293c28->corner);
    data_ov004_02293c28->thumb = func_ov004_021fe7a8(0, data_ov004_02209880[kind], 1);
    func_ov004_021fe224(data_ov004_02293c28->thumb, -1, x, y + width);
    func_ov004_021fe1b0(data_ov004_02293c28->thumb, -1, 1);
    data_ov004_02293c28->task = func_ov004_02200b60(0, func_ov004_021f76f4, 0, 0x80);
}
