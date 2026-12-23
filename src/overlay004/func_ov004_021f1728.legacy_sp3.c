#include "ov004_wifi.h"

extern u16 data_ov004_0220964c[];

void func_ov004_021f1728(void)
{
    int first = func_0208bde0(data_ov004_02293bd0, 0x1d);
    int index;
    int i;

    func_ov004_021fee74(data_ov004_02293bd4->canvas, 0);
    for (index = first, i = 0; i < 5; i++, index++) {
        func_ov004_021f158c(index, i);
    }
    func_ov004_021f7214(data_ov004_02293bd4->map + data_ov004_0220964c[first], 0, 0x1e, 0x13);
    for (i = 0; i < 5; i++) {
        func_ov004_021f1438(first, i);
        first++;
    }
    func_ov004_021f726c();
    func_ov004_021fedac(data_ov004_02293bd4->canvas);
    func_ov004_021f0e64();
}
