#include "ov004_wifi.h"

int func_ov004_021feaa8(int limit)
{
    UiFades *work = data_ov004_02293c80;

    if (work->fades[0].running != 0) {
        return 0;
    }
    work->fades[0].task = func_ov004_02200b60(1, func_ov004_021fea64, work, 0xc8);
    work->fades[0].frame = 0;
    work->fades[0].frames = limit;
    work->fades[0].running = 1;
    return 1;
}
