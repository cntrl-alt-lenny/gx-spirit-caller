#include "ov004_wifi.h"

/* Ask the wireless share to stop. Picks the closing state that suits the current one; returns 1 if
 * a stop was started, 0 if not. */
int Ov004_StopMove(void) {
    int started;

    if (gOv004_MoveWork->state == MOVE_LINK_START || gOv004_MoveWork->state == MOVE_LINK_STOPPED ||
        gOv004_MoveWork->state == MOVE_LINK_BROKEN_OFF ||
        gOv004_MoveWork->state == MOVE_LINK_ENDED || gOv004_MoveWork->state == MOVE_LINK_FAILED) {
        gOv004_MoveWork->state = MOVE_LINK_CLOSED;
        gOv004_MoveWork->request = MOVE_REQUEST_NONE;
        started = 1;
    } else if (gOv004_MoveWork->state == MOVE_LINK_SEARCH ||
               gOv004_MoveWork->state == MOVE_LINK_FOUND ||
               gOv004_MoveWork->state == MOVE_LINK_DOWNLOADING ||
               gOv004_MoveWork->state == MOVE_LINK_LEFT) {
        if (gOv004_MoveWork->state == MOVE_LINK_SEARCH && gOv004_MoveWork->attempts < 6) {
            return 0;
        }
        Mb_EndParent();
        gOv004_MoveWork->state = MOVE_LINK_CANCEL;
        gOv004_MoveWork->request = MOVE_REQUEST_CLOSE;
        started = 1;
    } else if (gOv004_MoveWork->state == MOVE_LINK_JOINED ||
               gOv004_MoveWork->state == MOVE_LINK_SENDING) {
        gOv004_MoveWork->state = MOVE_LINK_CLOSE;
        started = 1;
    } else if (gOv004_MoveWork->state == MOVE_LINK_DONE) {
        gOv004_MoveWork->state = MOVE_LINK_CLOSED;
        started = 1;
    } else if (gOv004_MoveWork->state == MOVE_LINK_CHANNEL) {
        started = 0;
    } else if (gOv004_MoveWork->state == MOVE_LINK_OFFER) {
        /* Guess: the compiler folds this test into the else, so the original
         * code does not show which state it checked. Without a further test
         * here the compiler drops the test above, which the original keeps. */
        started = 0;
    } else {
        started = 0;
    }

    return started;
}
