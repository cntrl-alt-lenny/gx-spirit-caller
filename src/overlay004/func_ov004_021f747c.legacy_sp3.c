#include "ov004_wifi.h"

int func_ov004_021f747c(void)
{
    UiRect r;
    int i;

    func_ov004_021f7350(1, &r);
    if (func_ov004_021ffbe4(&r)) {
        return 1;
    }
    for (i = 2; i <= 3; i++) {
        func_ov004_021f7350(i, &r);
        if (func_ov004_021ffbe4(&r)) {
            return i;
        }
    }
    func_ov004_021f7350(4, &r);
    return func_ov004_021ffc50(&r) ? 4 : 0;
}
