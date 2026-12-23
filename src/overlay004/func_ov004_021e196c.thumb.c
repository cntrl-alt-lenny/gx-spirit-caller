#pragma thumb on
#include "ov004_warp.h"
/* Makes the answer to the first message. Returns its size. */
int func_ov004_021e196c(WarpPacket *packet) {
    u16 one = WARP_SWAP16(1);
    WarpKinds kinds = data_ov004_0220a358;
    u8 *p;
    p = func_ov004_021e1b7c(data_ov004_0220a33c, 1, &one, sizeof(one));
    p = func_ov004_021e1b7c(p, 2, &one, sizeof(one));
    if (data_ov004_022925e0 != 0) p = func_ov004_021e1b7c(p, 5, &one, sizeof(one));
    p = func_ov004_021e1b7c(p, 3, &kinds, sizeof(kinds));
    if (data_ov004_022925e0 != 0) p = func_ov004_021e1b7c(p, 4, &data_ov004_02292614, sizeof(data_ov004_02292614));
    return func_ov004_021e1be4(packet, 2, &data_ov004_02292ac4, p - data_ov004_0220a33c + 8, 0);
}
