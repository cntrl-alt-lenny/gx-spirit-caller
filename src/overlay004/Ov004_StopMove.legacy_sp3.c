#include "ov004_wifi.h"

/* Ask the wireless share to stop. Picks the closing state that suits the current one; returns 1 if
 * a stop was started, 0 if not. */
int Ov004_StopMove(void) {
    int started;

    if (gOv004_MoveWork->state == 1 || gOv004_MoveWork->state == 0x14 ||
        gOv004_MoveWork->state == 0x17 || gOv004_MoveWork->state == 0x1a ||
            gOv004_MoveWork->state == 0x1d) {
        gOv004_MoveWork->state = 0x22;
        gOv004_MoveWork->request = 0;
        started = 1;
    } else if (gOv004_MoveWork->state == 4 || gOv004_MoveWork->state == 5 ||
               gOv004_MoveWork->state == 6 || gOv004_MoveWork->state == 0xd) {
        if (gOv004_MoveWork->state == 4 && gOv004_MoveWork->attempts < 6) {
            return 0;
        }
        func_020a39ec();
        gOv004_MoveWork->state = 0x10;
        gOv004_MoveWork->request = 2;
        started = 1;
    } else if (gOv004_MoveWork->state == 9 || gOv004_MoveWork->state == 0xa) {
        gOv004_MoveWork->state = 0x20;
        started = 1;
    } else if (gOv004_MoveWork->state == 0xc) {
        gOv004_MoveWork->state = 0x22;
        started = 1;
    } else if (gOv004_MoveWork->state == 2) {
        started = 0;
    } else if (gOv004_MoveWork->state == 3) {
        /* Guess: the compiler folds this test into the else, so the original
         * code does not show which state it checked. Without a further test
         * here the compiler drops the state 2 test, which the original keeps. */
        started = 0;
    } else {
        started = 0;
    }

    return started;
}
