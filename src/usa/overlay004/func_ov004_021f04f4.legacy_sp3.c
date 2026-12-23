#include "ov004_wifi.h"

extern const u8 data_ov004_022093c0[];

void func_ov004_021f04f4(int index)
{
    data_ov004_02293964 = index;
    data_ov004_0229396c = func_ov004_021f0930(data_ov004_022093c0[index]);
    func_ov004_021f05fc();
}
