#include "ov004_wifi.h"

extern int func_0209e788(void *status);

int func_ov004_021f7d38(void)
{
    data_ov004_02293c2c->stopped = 1;
    func_0209e788((int *)&data_ov004_02293c2c->status);
    if (data_ov004_02293c2c->status.state != 2) {
        if (func_0209f030((void (*)(Callback *))func_ov004_021f7c54) != 2) {
            return 0;
        }
        do {
            func_0209e788((int *)&data_ov004_02293c2c->status);
        } while (data_ov004_02293c2c->status.state != 2);
    }
    if (func_0209efe8((void (*)(Callback *))func_ov004_021f7c54) != 2) {
        return 0;
    }
    return 1;
}
