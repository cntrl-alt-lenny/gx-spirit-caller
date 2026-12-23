#include "ov004_wifi.h"

extern int func_020a1d44(unsigned int x);

int func_ov004_021fb298(void) {
    unsigned short i;

    if (data_ov004_02293c48->status.connectBmp == 0) {
        return 0;
    }
    for (i = 1; i < 16; i++) {
        if (data_ov004_02293c48->status.connectBmp & (1 << i)) {
            if (func_020a1d44(i) == 0) {
                return 0;
            }
        }
    }
    return 1;
}
