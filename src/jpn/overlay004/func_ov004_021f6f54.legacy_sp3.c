#include "ov004_wifi.h"

void func_ov004_021f6f54(UiTask *task, void *arg)
{
    if (data_ov004_022939bc->dirty == 0)
        return;
    func_0209281c(data_ov004_022939bc->map, 0x600);
    func_0208fa40(data_ov004_022939bc->map, 0, 0x600);
    data_ov004_022939bc->dirty = 0;
}
