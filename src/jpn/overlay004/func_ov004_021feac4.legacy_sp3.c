#include "ov004_wifi.h"

int func_ov004_021feac4(int which) {
    UiFade *fade;
    if (which == 1) {
        fade = &data_ov004_02293a20->fades[0];
    } else {
        fade = &data_ov004_02293a20->fades[1];
    }
    return fade->running;
}
