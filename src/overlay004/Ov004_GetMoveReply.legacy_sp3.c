#include "ov004_wifi.h"

int Ov004_GetMoveReply(void) {
    return gOv004_MoveWork->received[1].command;
}
