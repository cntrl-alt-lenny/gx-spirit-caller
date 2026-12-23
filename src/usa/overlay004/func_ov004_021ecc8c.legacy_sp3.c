#include "ov004_wifi.h"

void func_ov004_021ecc8c(int index, int slot) {
    if (index >= data_ov004_02293954->visibleCount) {
        return;
    }
    data_ov004_02293954->security[slot]->attr2 =
        (data_ov004_02293954->security[slot]->attr2 & ~0x3ff) |
        data_ov004_02293954->securityChars[data_ov004_02293954->networks[index].security];
    data_ov004_02293954->signal[slot]->attr2 =
        (data_ov004_02293954->signal[slot]->attr2 & ~0x3ff) |
        data_ov004_02293954->signalChars[data_ov004_02293954->networks[index].linkLevel];
}
