#include "ov004_wifi.h"

int func_ov004_021f721c(void)
{
    UiRect r;
    int i;

    func_ov004_021f70f0(1, &r);
    if (func_ov004_021ff984(&r)) {
        return 1;
    }
    for (i = 2; i <= 3; i++) {
        func_ov004_021f70f0(i, &r);
        if (func_ov004_021ff984(&r)) {
            return i;
        }
    }
    func_ov004_021f70f0(4, &r);
    return func_ov004_021ff9f0(&r) ? 4 : 0;
}
