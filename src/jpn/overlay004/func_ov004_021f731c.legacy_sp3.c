#include "ov004_wifi.h"

void func_ov004_021f731c(int mode) {
    data_ov004_022939c8->state = mode;
    data_ov004_022939c8->event = mode == 2 ? 4 : 6;
}
