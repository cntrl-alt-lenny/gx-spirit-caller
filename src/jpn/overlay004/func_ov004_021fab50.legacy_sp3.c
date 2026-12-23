#include "ov004_wifi.h"

extern u16 *data_ov004_022939ec[];

u16 func_ov004_021fab50(int index)
{
    u16 *base = (u16 *)data_ov004_022939e8;

    data_ov004_022939ec[0] = base + 1;
    data_ov004_022939ec[1] = base + 2;
    data_ov004_022939ec[2] = base + 3;
    data_ov004_022939ec[3] = base + 4;
    data_ov004_022939ec[4] = base + 5;
    data_ov004_022939ec[5] = base + 6;
    return *data_ov004_022939ec[index];
}
