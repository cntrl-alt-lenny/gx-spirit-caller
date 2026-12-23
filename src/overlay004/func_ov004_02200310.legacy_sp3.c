#include "ov004_wifi.h"

void func_ov004_02200310(UiOam *obj) {
    int index = 0;

    obj->attr01 = (obj->attr01 & 0xc1fffcff) | 0x200;
    if (obj >= data_ov004_02293cb0->oam[1]) {
        index = 1;
    }
    func_ov004_021fe96c(data_ov004_02293cb0->pools[index], obj);
}
