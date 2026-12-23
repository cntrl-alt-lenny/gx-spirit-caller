#include "ov004_wifi.h"

extern AossParams *data_ov004_022938c8;
extern unsigned char data_ov004_022938c4;
extern int func_ov004_021ddf20(AossParams *params);

int func_ov004_021e7494(void) {
    if (func_ov004_021ddf20(data_ov004_022938c8) == 0) {
        data_ov004_022938c4 = 1;
        return 1;
    }
    if (data_ov004_022938c8->result == 1
        || (unsigned char)(data_ov004_022938c8->result + 0xfd) <= 2) {
        return 0;
    }
    return 2;
}
