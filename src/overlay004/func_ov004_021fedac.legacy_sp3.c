#include "ov004_wifi.h"

void func_ov004_021fedac(UiCanvas *arg)
{
    if (arg == data_ov004_02293c84->canvases) {
        data_ov004_02293c84->dirty[0] = 1;
    } else {
        data_ov004_02293c84->dirty[1] = 1;
    }
}
