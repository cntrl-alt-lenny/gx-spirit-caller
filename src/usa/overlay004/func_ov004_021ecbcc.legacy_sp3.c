#include "ov004_wifi.h"

extern u16 data_ov004_02293950;

static inline void SetObjPosition(UiOam *obj, int x, int y) {
    obj->attr01 = (obj->attr01 & 0xfe00ff00) | (y & 0xff) | ((x & 0x1ff) << 16);
}

void func_ov004_021ecbcc(void) {
    int y = 0x36 - func_0208bca0(data_ov004_02293950, 0x1c);
    int count = data_ov004_02293954->visibleCount;
    int i;

    if (count > 5) {
        count = 5;
    }
    for (i = 0; i < count; i++) {
        SetObjPosition(data_ov004_02293954->security[i], 0xb3, y - 2);
        SetObjPosition(data_ov004_02293954->signal[i], 0xd2, y + 1);
        y += 0x1c;
    }
    data_ov004_02293954->scrolled = 1;
}
