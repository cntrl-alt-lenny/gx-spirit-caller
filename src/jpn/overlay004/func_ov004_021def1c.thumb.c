#pragma thumb on
#include "ov004_warp.h"
/* Hands the settings out. */
int func_ov004_021def1c(WarpSettings *out) {
    memcpy(out, &data_ov004_02292528, sizeof(*out));
    return 1;
}
