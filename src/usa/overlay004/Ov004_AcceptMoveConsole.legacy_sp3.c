#include "ov004_wifi.h"

int Ov004_AcceptMoveConsole(void) {
    ShareWork *p = gOv004_MoveWork;
    if (p->state != 5) {
        return 0;
    }
    p->state = 6;
    Ov004_StartMbDownloads();
    return 1;
}
