#include "ov004_wifi.h"

void func_ov004_021fc9b0(int value) {
    if (data_ov004_02293a08->state == 9 || data_ov004_02293a08->state == 10) {
        return;
    }
    data_ov004_02293a08->error = value;
}
