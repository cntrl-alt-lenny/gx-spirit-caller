#include "ov004_wifi.h"

extern const UiPoint data_ov004_02208d08;
extern const u8 data_ov004_02208d10[];
extern const u8 data_ov004_02208d20[][BAR_BUTTONS];

static inline void LoadImage(UiSprite *table, int image)
{
    func_ov004_021fe5c8(0, image, func_ov004_021fe218(table, 0));
}

void func_ov004_021e2f14(UiTask *task, void *arg)
{
    int count;
    int i;

    data_ov004_02293868->frames++;
    if (data_ov004_02293868->frames < 0x10) {
        return;
    }
    count = data_ov004_02208d10[data_ov004_02293868->layout];
    for (i = 0; i < count; i++) {
        LoadImage(data_ov004_02293868->buttons[i], data_ov004_02208d20[data_ov004_02293868->layout][i]);
        func_ov004_021fdf50(data_ov004_02293868->buttons[i], -1, 1);
    }
    func_ov004_021e3360(data_ov004_02208d08.y);
    data_ov004_02293868->frames = 0;
    data_ov004_02293868->result = -1;
    if (data_ov004_02293868->task != 0) {
        data_ov004_02293868->task = 0;
        func_ov004_0220084c(0, task);
    }
}
