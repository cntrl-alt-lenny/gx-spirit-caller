#include "ov004_wifi.h"

int func_ov004_021fcd80(void)
{
    if (func_ov004_021fc04c() != 1) {
        return 0;
    }
    func_ov004_021fb698();
    data_ov004_02293a0c->state = 1;
    return 1;
}
