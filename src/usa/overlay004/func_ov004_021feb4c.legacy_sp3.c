#include "ov004_wifi.h"

void func_ov004_021feb4c(UiCanvas *arg)
{
    if (arg == data_ov004_02293a24->canvases) {
        data_ov004_02293a24->dirty[0] = 1;
    } else {
        data_ov004_02293a24->dirty[1] = 1;
    }
}
