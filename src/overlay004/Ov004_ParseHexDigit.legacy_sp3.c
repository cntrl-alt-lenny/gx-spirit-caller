#include "ov004_wifi.h"

u32 Ov004_ParseHexDigit(u32 c) {
    if (c <= '9') {
        return c - '0';
    }
    if (c <= 'F') {
        return c - 'A' + 10;
    }
    return c - 'a' + 10;
}
