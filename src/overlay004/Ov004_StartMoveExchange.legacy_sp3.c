#include "ov004_wifi.h"

void Ov004_StartMoveExchange(void) {
    Ov004_ClearMoveBuffers();
    Ov004_SetWhChildAdmissionCallback(Ov004_AcceptMoveChild);
    gOv004_MoveWork->state = MOVE_LINK_JOINING;
}
