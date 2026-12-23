#include "ov004_wifi.h"

extern int func_0209e694(void *status);

int func_ov004_021f7ad8(void)
{
    data_ov004_022939cc->stopped = 1;
    func_0209e694((int *)&data_ov004_022939cc->status);
    if (data_ov004_022939cc->status.state != 2) {
        if (func_0209ef3c((void (*)(Callback *))func_ov004_021f79f4) != 2) {
            return 0;
        }
        do {
            func_0209e694((int *)&data_ov004_022939cc->status);
        } while (data_ov004_022939cc->status.state != 2);
    }
    if (func_0209eef4((void (*)(Callback *))func_ov004_021f79f4) != 2) {
        return 0;
    }
    return 1;
}
