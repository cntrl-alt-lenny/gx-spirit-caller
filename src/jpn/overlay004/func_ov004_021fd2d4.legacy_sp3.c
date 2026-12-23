#include "ov004_wifi.h"

void func_ov004_021fd2d4(u8 *state, u8 *changed) {
    *state = data_ov004_02293a0c->state;
    if (data_ov004_02293a0c->state != data_ov004_02293a0c->prevState) {
        *changed = 1;
    } else {
        *changed = 0;
    }
    data_ov004_02293a0c->prevState = data_ov004_02293a0c->state;
}
