#include "ov004_wifi.h"

void func_ov004_022009e4(void) {
    int i;

    for (i = 0; i < 2; i++) {
        func_ov004_02200040(data_ov004_02293a8c[i].list);
        func_ov004_021fe76c(data_ov004_02293a8c[i].pool);
    }
    func_ov004_021ff6cc(&data_ov004_02293a8c);
}
