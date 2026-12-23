#include "ov004_wifi.h"

int func_ov004_021f8d70(void) {
    if (data_ov004_02293c3c == 0) {
        return 1;
    }
    return data_ov004_02293c3c->moving == 0 ? 1 : 0;
}
