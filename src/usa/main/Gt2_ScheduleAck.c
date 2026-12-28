#include "../game/datagrams.h"

void Gt2_ScheduleAck(Gt2Connection *self) {
    if (self->isAckPending != 0) {
        return;
    }
    self->isAckPending = 1;
    self->ackRequestTime = Gs_GetMilliseconds();
}
