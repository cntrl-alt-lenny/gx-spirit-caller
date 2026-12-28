#include "game/datagrams.h"

extern char gGsAvailabilityServerAddress[];
extern char gGsAvailability_QueryPacket[];

void Gs_SendAvailabilityQuery(void) {
    Gs_SendDatagram(gGsAvailabilityCheck.socket, gGsAvailability_QueryPacket,
                    gGsAvailabilityCheck.querySize, 0, (SocketAddress *)gGsAvailabilityServerAddress, 8);
    gGsAvailabilityCheck.sentTime = Gs_GetMilliseconds();
}
