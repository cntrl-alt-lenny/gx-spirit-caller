#include "ov004_wifi.h"

void func_ov004_0220025c(UiTiles *node)
{
    int index = 0;

    func_ov004_02200000(node);
    if ((char *)node >= (char *)&data_ov004_02293a54[1]) {
        index = 1;
    }
    func_ov004_021fe70c(data_ov004_02293a54[index].pool, node);
}
