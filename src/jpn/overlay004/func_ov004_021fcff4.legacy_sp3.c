/* func_ov004_021fcff4: step the sending side of the wireless program download.
 * Follows the sender's own state, watches which consoles are in each stage,
 * and once the sender has stopped, moves on to the data share. */

#include "ov004_wifi.h"

void func_ov004_021fcff4(void) {
    switch (func_ov004_021fabac()) {
    case 1:
        func_ov004_021fb4d8(&data_ov004_02293a0c->game, data_ov004_02293a0c->channel);
        break;
    case 2:
        if (func_ov004_021fab50(2)) {
            data_ov004_02293a0c->state = 5;
        } else if (func_ov004_021fab50(3) || func_ov004_021fab50(4)) {
            data_ov004_02293a0c->state = 6;
        } else if (data_ov004_02293a0c->state == 5) {
            if (!func_ov004_021fab50(2)) {
                data_ov004_02293a0c->state = 0xd;
            }
        }
        break;
    case 3:
        if (func_ov004_021fb038()) {
            func_ov004_021faf30();
        } else if (data_ov004_02293a0c->state == 6 || data_ov004_02293a0c->state == 7) {
            if (!func_ov004_021fab50(3)) {
                data_ov004_02293a0c->state = 0x12;
            }
        }
        break;
    case 5:
        data_ov004_02293a0c->state = 7;
        break;
    case 7:
        func_ov004_021faf14();
        data_ov004_02293a0c->state = 1;
        break;
    case 0:
        switch (func_ov004_021fc04c()) {
        case 3:
            break;
        case 1:
            func_ov004_021fb698();
            break;
        case 0:
            data_ov004_02293a0c->state = 0x1f;
            break;
        default:
            data_ov004_02293a0c->state = 0x1f;
            break;
        }
        break;
    }
}
