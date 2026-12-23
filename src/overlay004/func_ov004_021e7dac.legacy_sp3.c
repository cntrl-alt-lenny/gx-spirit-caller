#include "ov004_wifi.h"

extern unsigned char data_ov004_02293b2c;

int func_ov004_021e7dac(int index, u32 value) {
    data_ov004_02293b2c = index;
    *(unsigned int *)&data_ov004_02293b38 = value;
    if (index < 0 || index > 5) {
        return 0;
    }
    if (data_ov004_02293b38.low > 1) {
        return 0;
    }
    if (index != 0 && ((value >> 4) & 1)) {
        return 0;
    }
    if (index == 0 && !((*(unsigned int *)&data_ov004_02293b38 >> 4) & 1)) {
        return 0;
    }
    return 1;
}
