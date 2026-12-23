#include "ov004_wifi.h"

void func_ov004_021fcc10(int value) {
    if (data_ov004_02293c68->state == 9 || data_ov004_02293c68->state == 10) {
        return;
    }
    data_ov004_02293c68->unk_54 = value;
}
