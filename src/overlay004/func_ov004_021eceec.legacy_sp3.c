#include "ov004_wifi.h"

void func_ov004_021eceec(int index, int slot) {
    if (index >= data_ov004_02293bb4->visibleCount) {
        return;
    }
    data_ov004_02293bb4->security[slot]->attr2 =
        (data_ov004_02293bb4->security[slot]->attr2 & ~0x3ff) |
        data_ov004_02293bb4->securityChars[data_ov004_02293bb4->networks[index].security];
    data_ov004_02293bb4->signal[slot]->attr2 =
        (data_ov004_02293bb4->signal[slot]->attr2 & ~0x3ff) |
        data_ov004_02293bb4->signalChars[data_ov004_02293bb4->networks[index].linkLevel];
}
