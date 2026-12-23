#include "ov004_wifi.h"

extern u16 data_ov004_022093ec[];

void func_ov004_021f14c8(void)
{
    int first = func_0208bcf8(data_ov004_02293970, 0x1d);
    int index;
    int i;

    func_ov004_021fec14(data_ov004_02293974->canvas, 0);
    for (index = first, i = 0; i < 5; i++, index++) {
        func_ov004_021f132c(index, i);
    }
    func_ov004_021f6fb4(data_ov004_02293974->map + data_ov004_022093ec[first], 0, 0x1e, 0x13);
    for (i = 0; i < 5; i++) {
        func_ov004_021f11d8(first, i);
        first++;
    }
    func_ov004_021f700c();
    func_ov004_021feb4c(data_ov004_02293974->canvas);
    func_ov004_021f0c04();
}
