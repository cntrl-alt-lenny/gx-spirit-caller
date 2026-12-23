#include "ov004_wifi.h"

int func_ov004_021fd998(void) {
    ShareWork *p = data_ov004_02293c6c;
    if (p->state != 5) {
        return 0;
    }
    p->state = 6;
    func_ov004_021fb304();
    return 1;
}
