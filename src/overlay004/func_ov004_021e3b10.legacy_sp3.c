#include "ov004_wifi.h"

void func_ov004_021e3b10(const char *name, UiLoadFunc callback)
{
    u32 size;
    void *buf;

    buf = func_ov004_021fdd74(func_ov004_021e3b58(name), &size, 4);
    DC_FlushRange(buf, size);
    callback(buf, 0, size);
    func_ov004_021fdd38(buf);
}
