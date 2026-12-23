#include "ov004_wifi.h"

void func_ov004_021e38fc(const char *name, UiLoadFunc callback)
{
    u32 size;
    void *buf;

    buf = func_ov004_021fdb14(func_ov004_021e3944(name), &size, 4);
    DC_FlushRange(buf, size);
    callback(buf, 0, size);
    func_ov004_021fdad8(buf);
}
