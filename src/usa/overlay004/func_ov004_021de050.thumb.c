#pragma thumb on
#include "ov004_aoss.h"
/* Calls the caller's step function, if there is one. */
int func_ov004_021de050(int step) {
    if (data_ov004_02292174 != 0) data_ov004_02292174(step);
    return 0;
}
