#include "ov004_wifi.h"

void func_ov004_021f757c(int mode) {
    data_ov004_02293c28->unk_1c = mode;
    data_ov004_02293c28->state = mode == 2 ? 4 : 6;
}
