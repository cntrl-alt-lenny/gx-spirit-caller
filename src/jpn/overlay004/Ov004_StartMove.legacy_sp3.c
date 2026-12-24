#include "ov004_wifi.h"

int Ov004_StartMove(void) {
    if (gOv004_MoveWork->state == 1 || gOv004_MoveWork->state == 0x1a ||
        gOv004_MoveWork->state == 0x1d) {
        Ov004_ResetMove();
        Ov004_InitializeWh();
        gOv004_MoveWork->state = 2;
        return 1;
    }
    return 0;
}
