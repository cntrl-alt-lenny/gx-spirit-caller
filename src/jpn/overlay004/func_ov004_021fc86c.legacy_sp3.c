#include "ov004_wifi.h"

int func_ov004_021fc86c(void) {
    int result;
    int mode;
    WhWork *s;

    func_ov004_021fc9d0(3);
    s = data_ov004_02293a08;
    mode = s->callback(s->key, s);
    result = func_020a0800(func_ov004_021fc824, mode, data_ov004_02293a08->key);
    if (result == 2) {
        return 1;
    }
    func_ov004_021fc9b0(result);
    func_ov004_021fc9d0(9);
    return 0;
}
