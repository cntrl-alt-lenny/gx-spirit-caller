#include "ov004_wifi.h"

extern u16 data_ov004_02293bb0;

void func_ov004_021ed0f0(void) {
    int first = func_0208bde0(data_ov004_02293bb0, 0x1c);
    int count = data_ov004_02293bb4->visibleCount;
    int index;
    int i;

    func_ov004_021fee74(data_ov004_02293bb4->background, 0);
    if (count > 5) {
        count = 5;
    }
    for (index = first, i = 0; i < count; i++, index++) {
        func_ov004_021ecf78(index, i);
    }
    for (i = 0; i < count; i++) {
        func_ov004_021eceec(first, i);
        first++;
    }
    func_ov004_021fedac(data_ov004_02293bb4->background);
    func_ov004_021ece2c();
}
