#include "ov004_wifi.h"

int func_ov004_021f0930(int value)
{
    int base = func_0208bcf8(data_ov004_02293970, 0x1d);
    int i;

    for (i = 0; i < 4; i++, base++) {
        if (base == value) {
            return i;
        }
    }
    return -1;
}
