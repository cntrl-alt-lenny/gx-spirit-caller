#include "ov004_wifi.h"

void Ov004_PollMoveStateChange(u8 *state, u8 *changed) {
    *state = gOv004_MoveWork->state;
    if (gOv004_MoveWork->state != gOv004_MoveWork->prevState) {
        *changed = 1;
    } else {
        *changed = 0;
    }
    gOv004_MoveWork->prevState = gOv004_MoveWork->state;
}
