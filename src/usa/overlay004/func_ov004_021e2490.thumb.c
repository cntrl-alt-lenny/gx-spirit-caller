#pragma thumb on
#include "ov004_warp.h"
/* malloc, for the sockets. */
void *func_ov004_021e2490(int name, int size) {
    void *p;
    if (size > 0) {
        func_020926d0(&data_ov004_022923ec);
        p = data_ov004_02292334(size);
        func_02092660(&data_ov004_022923ec);
        return p;
    }
    return 0;
}
