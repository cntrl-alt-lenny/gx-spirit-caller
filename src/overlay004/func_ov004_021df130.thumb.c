#pragma thumb on
#include "ov004_warp.h"
/* Hands the settings out. */
int func_ov004_021df130(WarpSettings *out) {
    memcpy(out, &data_ov004_02292788, sizeof(*out));
    return 1;
}
