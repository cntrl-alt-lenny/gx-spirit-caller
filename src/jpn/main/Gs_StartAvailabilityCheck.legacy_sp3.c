#include "../game/gs_sockets.h"
#include <runtime/stdio.h>
#include <runtime/string.h>
#include "../game/datagrams.h"

extern char gGsGameName[];
extern signed char gGsAvailabilityHostOverride[];
extern char gGsAvailabilityHostFormat[];

void Gs_StartAvailabilityCheck(char *name) {
    char hostName[0x40];
    int hasOverride;
    int len;

    strcpy(gGsGameName, name);
    gGsAvailabilityCheck.socket = -1;
    Gs_DoNothing();
    hasOverride = gGsAvailabilityHostOverride[0];
    if (hasOverride == 0) {
        sprintf(hostName, gGsAvailabilityHostFormat, name);
    }
    if (Gs_ResolveAddress(hasOverride ? (char *)gGsAvailabilityHostOverride : hostName, 27900,
                          &gGsAvailabilityCheck.server) == 0) {
        return;
    }
    gGsAvailabilityCheck.socket = Gs_OpenSocket(ADDRESS_FAMILY_IPV4, SOCKET_TYPE_DATAGRAM, 0);
    if (gGsAvailabilityCheck.socket == -1) {
        return;
    }
    gGsAvailabilityCheck.query[0] = 9;
    len = Runtime_GetStringLength(name);
    memcpy(&gGsAvailabilityCheck.query[5], (signed char *)name, len + 1);
    gGsAvailabilityCheck.querySize = len + 6;
    Gs_SendAvailabilityQuery();
    gGsAvailabilityCheck.retries = 0;
}
