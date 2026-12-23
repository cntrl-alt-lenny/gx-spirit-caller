#pragma thumb on
#include "ov004_warp.h"
/* free, for the sockets. */
void func_ov004_021e2460(int name, void *p, int size) {
    if (p != 0 && size > 0) {
        func_020926d0(&data_ov004_022923ec);
        data_ov004_0229233c(p);
        func_02092660(&data_ov004_022923ec);
    }
}
