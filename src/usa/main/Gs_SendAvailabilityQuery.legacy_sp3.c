#include "../game/datagrams.h"

typedef struct {
    int x0;
    char _pad4[0x48];
    int x4c;
    int x50;
} State;

extern State gGsAvailabilityCheck;
extern char gGsAvailabilityServerAddress[];
extern char gGsAvailability_QueryPacket[];

void Gs_SendAvailabilityQuery(void) {
    Gs_SendDatagram(gGsAvailabilityCheck.x0, gGsAvailability_QueryPacket, gGsAvailabilityCheck.x4c, 0,
                    (SocketAddress *)gGsAvailabilityServerAddress, 8);
    gGsAvailabilityCheck.x50 = Gs_GetMilliseconds();
}
