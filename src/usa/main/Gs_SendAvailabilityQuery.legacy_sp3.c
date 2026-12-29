#include "../game/gs_sockets.h"
#include "../game/datagrams.h"


void Gs_SendAvailabilityQuery(void) {
    Gs_SendDatagram(gGsAvailabilityCheck.socket, gGsAvailabilityCheck.query,
                    gGsAvailabilityCheck.querySize, 0, &gGsAvailabilityCheck.server, 8);
    gGsAvailabilityCheck.sentTime = Gs_GetMilliseconds();
}
