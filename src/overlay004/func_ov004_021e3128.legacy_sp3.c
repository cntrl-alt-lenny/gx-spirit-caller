#include "ov004_wifi.h"

typedef struct {
    u16 x;
    u16 y;
} Pos;

extern Pos data_ov004_02208f68;
extern u8 data_ov004_02208f70[];
extern u8 data_ov004_02208f80[][2];

static inline void LoadImage(UiSprite *table, int image)
{
    func_ov004_021fe828(0, image, func_ov004_021fe478(table, 0));
}

void func_ov004_021e3128(UiTask *task, void *arg)
{
    int count;
    int i;

    data_ov004_02293ac8->frames++;
    if (data_ov004_02293ac8->frames < 0x10) {
        return;
    }
    count = data_ov004_02208f70[data_ov004_02293ac8->layout];
    for (i = 0; i < count; i++) {
        LoadImage(data_ov004_02293ac8->buttons[i], data_ov004_02208f80[data_ov004_02293ac8->layout][i]);
        func_ov004_021fe1b0(data_ov004_02293ac8->buttons[i], -1, 1);
    }
    func_ov004_021e3574(data_ov004_02208f68.y);
    data_ov004_02293ac8->frames = 0;
    data_ov004_02293ac8->result = -1;
    if (data_ov004_02293ac8->task != 0) {
        data_ov004_02293ac8->task = 0;
        func_ov004_02200aac(0, task);
    }
}
