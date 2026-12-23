#include "ov004_wifi.h"

UiOam *func_ov004_021fe7f0(int slot, int id) {
    UiOam buf;
    UiOam *dst;

    dst = func_ov004_0220035c(slot, &buf);
    func_ov004_021fe828(slot, id, dst);
    return dst;
}
