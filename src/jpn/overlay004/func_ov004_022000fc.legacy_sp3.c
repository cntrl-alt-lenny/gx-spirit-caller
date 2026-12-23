#include "ov004_wifi.h"

UiOam *func_ov004_022000fc(int index, const UiOam *src) {
    void *dst = func_ov004_021fe6b4(data_ov004_02293a50->pools[index]);
    Copy32(src, dst, 8);
    return dst;
}
