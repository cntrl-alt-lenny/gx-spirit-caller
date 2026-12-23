#include "ov004_wifi.h"

UiOam *func_ov004_0220035c(int index, const UiOam *src) {
    void *dst = func_ov004_021fe914(data_ov004_02293cb0->pools[index]);
    Copy32(src, dst, 8);
    return dst;
}
