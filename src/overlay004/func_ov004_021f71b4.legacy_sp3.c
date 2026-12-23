#include "ov004_wifi.h"

void func_ov004_021f71b4(UiTask *task, void *arg)
{
    if (data_ov004_02293c1c->dirty == 0)
        return;
    DC_FlushRange(data_ov004_02293c1c->map, 0x600);
    GX_LoadBG2Scr(data_ov004_02293c1c->map, 0, 0x600);
    data_ov004_02293c1c->dirty = 0;
}
