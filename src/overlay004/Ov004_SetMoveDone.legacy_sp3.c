#include "ov004_wifi.h"

void Ov004_SetMoveDone(void) {
    gOv004_MoveWork->state = MOVE_LINK_DONE;
}
