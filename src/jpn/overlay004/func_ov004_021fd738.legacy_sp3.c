#include "ov004_wifi.h"

int func_ov004_021fd738(void) {
    ShareWork *p = data_ov004_02293a0c;
    if (p->state != 5) {
        return 0;
    }
    p->state = 6;
    func_ov004_021fb0a4();
    return 1;
}
