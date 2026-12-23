#include "ov004_wifi.h"

UiOam *func_ov004_021fe590(int slot, int id) {
    UiOam buf;
    UiOam *dst;

    dst = func_ov004_022000fc(slot, &buf);
    func_ov004_021fe5c8(slot, id, dst);
    return dst;
}
