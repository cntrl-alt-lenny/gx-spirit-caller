#include "ov004_wifi.h"

BOOL func_ov004_021ffae8(UiPoint *out) {
    if (!data_ov004_02293c94->penHeld) {
        *out = data_ov004_02293c94->lastPoint;
        return 0;
    }
    *out = data_ov004_02293c94->point;
    return 1;
}
