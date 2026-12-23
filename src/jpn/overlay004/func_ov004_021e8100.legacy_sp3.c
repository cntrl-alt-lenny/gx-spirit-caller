#include "ov004_wifi.h"

void func_ov004_021e8100(UiTask *task, void *arg)
{
    if (!func_ov004_021fd860()) {
        return;
    }
    data_ov004_022938f4->closing = 1;
    func_ov004_0220084c(0, task);
}
