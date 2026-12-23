#include "ov004_wifi.h"

u32 func_ov004_021f7d28(u32 c)
{
    if (c <= '9') {
        return c - '0';
    }
    if (c <= 'F') {
        return c - 'A' + 10;
    }
    return c - 'a' + 10;
}
