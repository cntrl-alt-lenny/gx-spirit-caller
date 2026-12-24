#include "ov004_wifi.h"

int Ov004_EndMoveWireless(void) {
    if (Ov004_GetWhState() != 1) {
        return 0;
    }
    Ov004_EndWh();
    gOv004_MoveWork->state = 1;
    return 1;
}
