#include "ov004_wifi.h"

void func_ov004_021e8314(UiTask *task, void *arg)
{
    if (!func_ov004_021fdac0()) {
        return;
    }
    data_ov004_02293b54->closing = 1;
    func_ov004_02200aac(0, task);
}
