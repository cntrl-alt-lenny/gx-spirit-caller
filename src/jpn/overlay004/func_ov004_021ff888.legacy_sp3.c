#include "ov004_wifi.h"

BOOL func_ov004_021ff888(UiPoint *out) {
    if (!data_ov004_02293a34->penHeld) {
        *out = data_ov004_02293a34->lastPoint;
        return 0;
    }
    *out = data_ov004_02293a34->point;
    return 1;
}
