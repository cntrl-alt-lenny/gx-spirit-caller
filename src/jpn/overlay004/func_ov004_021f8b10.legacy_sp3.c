#include "ov004_wifi.h"

int func_ov004_021f8b10(void) {
    if (data_ov004_022939dc == 0) {
        return 1;
    }
    return data_ov004_022939dc->moving == 0 ? 1 : 0;
}
