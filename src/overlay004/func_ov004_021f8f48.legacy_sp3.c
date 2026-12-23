#include "ov004_wifi.h"

typedef struct {
    u16 x;
    u16 y;
} Pos;

extern Pos data_ov004_022098fc[];

void func_ov004_021f8f48(UiTask *task, void *arg) {
    int x;
    int y;
    int i;

    func_ov004_021fe178(data_ov004_02293c3c->sprites[2], 0, &x, &y);
    x -= 8;
    if (x > data_ov004_022098fc[1].x) {
        for (i = 2; i < 5; i++) {
            func_ov004_021fe224(data_ov004_02293c3c->sprites[i], -1, x, data_ov004_022098fc[i].y);
        }
    } else {
        x = data_ov004_022098fc[1].x;
        for (i = 2; i < 5; i++) {
            func_ov004_021fe224(data_ov004_02293c3c->sprites[i], -1, x, data_ov004_022098fc[i].y);
        }
        func_ov004_02200acc(task, func_ov004_021f8e70);
    }
}
