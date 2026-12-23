#include "ov004_wifi.h"

int func_ov004_021fc02c(void (*a0)(MeasureCallback *callback), int a1) {
    return WM_MeasureChannel(a0, 3, 0x11, a1, 0x1e);
}
