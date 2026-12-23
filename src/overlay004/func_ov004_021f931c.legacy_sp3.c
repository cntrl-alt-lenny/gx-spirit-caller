#include "ov004_wifi.h"

struct Layout {
    char pad0[0x10];
    u16 limit;
    u16 y;
};

extern struct Layout data_ov004_022098fc;

void func_ov004_021f931c(UiTask *task, void *arg)
{
    int x;
    int y;

    func_ov004_021fe178(data_ov004_02293c3c->sprites[4], 0, &x, &y);
    x += 8;
    if (x < data_ov004_022098fc.limit || x > 0x100) {
        func_ov004_021fe224(data_ov004_02293c3c->sprites[4], -1, x, data_ov004_022098fc.y);
    } else {
        x = data_ov004_022098fc.limit;
        func_ov004_021fe224(data_ov004_02293c3c->sprites[4], -1, x, data_ov004_022098fc.y);
        func_ov004_02200acc(task, func_ov004_021f92ec);
    }
}
