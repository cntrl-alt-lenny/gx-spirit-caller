#pragma thumb on
#include "ov004_warp.h"
/* Makes the answer to the first message. Returns its size. */
int func_ov004_021e1758(WarpPacket *packet) {
    u16 one = WARP_SWAP16(1);
    WarpKinds kinds = data_ov004_0220a0f8;
    u8 *p;
    p = func_ov004_021e1968(data_ov004_0220a0dc, 1, &one, sizeof(one));
    p = func_ov004_021e1968(p, 2, &one, sizeof(one));
    if (data_ov004_02292380 != 0) p = func_ov004_021e1968(p, 5, &one, sizeof(one));
    p = func_ov004_021e1968(p, 3, &kinds, sizeof(kinds));
    if (data_ov004_02292380 != 0) p = func_ov004_021e1968(p, 4, &data_ov004_022923b4, sizeof(data_ov004_022923b4));
    return func_ov004_021e19d0(packet, 2, &data_ov004_02292864, p - data_ov004_0220a0dc + 8, 0);
}
