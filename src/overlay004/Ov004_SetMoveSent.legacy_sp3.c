#include "ov004_wifi.h"

void Ov004_SetMoveSent(void) {
    gOv004_MoveWork->state = 0xc;
}
