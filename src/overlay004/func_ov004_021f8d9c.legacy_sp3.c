#include "ov004_wifi.h"

struct Pos {
    u16 x;
    u16 y;
};

extern struct Pos data_ov004_022098fc[];

void func_ov004_021f8d9c(UiTask *task, void *arg)
{
    int x;
    int y;
    int i;
    int j;

    func_ov004_021fe178(data_ov004_02293c3c->sprites[0], 0, &x, &y);
    x -= 8;
    for (i = 0; i < 5; i++) {
        func_ov004_021fe224(data_ov004_02293c3c->sprites[i], -1, x, data_ov004_022098fc[i].y);
    }
    if (x > 0x1d6 || x < 0x100) {
        return;
    }
    func_ov004_02200aac(0, task);
    for (j = 0; j < 5; j++) {
        func_ov004_021fe484(data_ov004_02293c3c->sprites[j]);
    }
    func_ov004_021ff92c(&data_ov004_02293c3c);
}
