#pragma thumb on
#include "ov004_aoss.h"
/* Calls the caller's step function, if there is one. */
int func_ov004_021de264(int step) {
    if (data_ov004_022923d4 != 0) data_ov004_022923d4(step);
    return 0;
}
