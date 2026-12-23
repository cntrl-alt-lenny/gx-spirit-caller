#include "ov004_wifi.h"

void func_ov004_022004bc(UiTiles *node)
{
    int index = 0;

    func_ov004_02200260(node);
    if ((char *)node >= (char *)&data_ov004_02293cb4[1]) {
        index = 1;
    }
    func_ov004_021fe96c(data_ov004_02293cb4[index].pool, node);
}
