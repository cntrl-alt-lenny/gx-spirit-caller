#include "ov004_wifi.h"

int func_ov004_021fcacc(void) {
    int result;
    int mode;
    WhWork *s;

    func_ov004_021fcc30(3);
    s = data_ov004_02293c68;
    mode = s->callback(s->key, s);
    result = func_020a08f4(func_ov004_021fca84, mode, data_ov004_02293c68->key);
    if (result == 2) {
        return 1;
    }
    func_ov004_021fcc10(result);
    func_ov004_021fcc30(9);
    return 0;
}
