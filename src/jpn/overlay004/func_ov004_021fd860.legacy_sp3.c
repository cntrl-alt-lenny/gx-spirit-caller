/* func_ov004_021fd860: ask the wireless share to stop. Picks the closing state
 * that suits the current one; returns 1 if a stop was started, 0 if not. */

#include "ov004_wifi.h"

int func_ov004_021fd860(void) {
    int started;

    if (data_ov004_02293a0c->state == 1 || data_ov004_02293a0c->state == 0x14 ||
        data_ov004_02293a0c->state == 0x17 || data_ov004_02293a0c->state == 0x1a ||
        data_ov004_02293a0c->state == 0x1d) {
        data_ov004_02293a0c->state = 0x22;
        data_ov004_02293a0c->request = 0;
        started = 1;
    } else if (data_ov004_02293a0c->state == 4 || data_ov004_02293a0c->state == 5 ||
               data_ov004_02293a0c->state == 6 || data_ov004_02293a0c->state == 0xd) {
        if (data_ov004_02293a0c->state == 4 && data_ov004_02293a0c->attempts < 6) {
            return 0;
        }
        func_020a38f8();
        data_ov004_02293a0c->state = 0x10;
        data_ov004_02293a0c->request = 2;
        started = 1;
    } else if (data_ov004_02293a0c->state == 9 || data_ov004_02293a0c->state == 0xa) {
        data_ov004_02293a0c->state = 0x20;
        started = 1;
    } else if (data_ov004_02293a0c->state == 0xc) {
        data_ov004_02293a0c->state = 0x22;
        started = 1;
    } else if (data_ov004_02293a0c->state == 2) {
        started = 0;
    } else if (data_ov004_02293a0c->state == 3) {
        /* Guess: the compiler folds this test into the else, so the original
         * code does not show which state it checked. Without a further test
         * here the compiler drops the state 2 test, which the original keeps. */
        started = 0;
    } else {
        started = 0;
    }

    return started;
}
