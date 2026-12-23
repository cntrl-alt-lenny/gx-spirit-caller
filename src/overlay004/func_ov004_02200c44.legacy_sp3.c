#include "ov004_wifi.h"

void func_ov004_02200c44(void) {
    int i;

    for (i = 0; i < 2; i++) {
        func_ov004_022002a0(data_ov004_02293cec[i].list);
        func_ov004_021fe9cc(data_ov004_02293cec[i].pool);
    }
    func_ov004_021ff92c(&data_ov004_02293cec);
}
