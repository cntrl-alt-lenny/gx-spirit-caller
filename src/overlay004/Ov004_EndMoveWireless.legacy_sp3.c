#include "ov004_wifi.h"

/* Returns 0 while the radio is not idle yet. */
int Ov004_EndMoveWireless(void) {
    if (Ov004_GetWhState() != RADIO_IDLE) {
        return 0;
    }
    Ov004_EndWh();
    gOv004_MoveWork->state = MOVE_LINK_START;
    return 1;
}
