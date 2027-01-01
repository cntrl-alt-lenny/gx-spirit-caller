#include "ov004_wifi.h"

/* Returns 1 if the link could be started: it has not begun yet, or it has ended or failed. */
int Ov004_StartMove(void) {
    if (gOv004_MoveWork->state == MOVE_LINK_START || gOv004_MoveWork->state == MOVE_LINK_ENDED ||
        gOv004_MoveWork->state == MOVE_LINK_FAILED) {
        Ov004_ResetMove();
        Ov004_InitializeWh();
        gOv004_MoveWork->state = MOVE_LINK_CHANNEL;
        return 1;
    }
    return 0;
}
