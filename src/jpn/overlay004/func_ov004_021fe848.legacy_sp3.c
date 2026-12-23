#include "ov004_wifi.h"

int func_ov004_021fe848(int limit)
{
    UiFades *work = data_ov004_02293a20;

    if (work->fades[0].running != 0) {
        return 0;
    }
    work->fades[0].task = func_ov004_02200900(1, func_ov004_021fe804, work, 0xc8);
    work->fades[0].frame = 0;
    work->fades[0].frames = limit;
    work->fades[0].running = 1;
    return 1;
}
