#include "ov004_wifi.h"

extern u16 data_ov004_02293950;

void func_ov004_021ece90(void) {
    int first = func_0208bcf8(data_ov004_02293950, 0x1c);
    int count = data_ov004_02293954->visibleCount;
    int index;
    int i;

    func_ov004_021fec14(data_ov004_02293954->background, 0);
    if (count > 5) {
        count = 5;
    }
    for (index = first, i = 0; i < count; i++, index++) {
        func_ov004_021ecd18(index, i);
    }
    for (i = 0; i < count; i++) {
        func_ov004_021ecc8c(first, i);
        first++;
    }
    func_ov004_021feb4c(data_ov004_02293954->background);
    func_ov004_021ecbcc();
}
