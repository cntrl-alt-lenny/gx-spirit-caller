#include <runtime/stdio.h>
#include <runtime/string.h>
#include "../game/datagrams.h"

typedef struct {
    int x0;
    char pad4[8];
    unsigned char xc;
    char padd[0x3f];
    int x4c;
    int x50;
    int x54;
} State;
extern State gGsAvailabilityCheck;
extern char gGsGameName[];
extern signed char gGsAvailabilityHostOverride[];
extern char gGsAvailabilityHostFormat[];
extern unsigned char gGsAvailabilityServerAddress[];
extern char gGsAvailabilityQuery_GameName[];
extern int Gs_ResolveAddress(char *name, int port, SocketAddress *address);
extern void Gs_SendAvailabilityQuery(void);
void Gs_StartAvailabilityCheck(char *name) {
    char buf[0x40];
    int c;
    int len;
    strcpy(gGsGameName, name);
    gGsAvailabilityCheck.x0 = -1;
    Gs_DoNothing();
    c = gGsAvailabilityHostOverride[0];
    if (c == 0) {
        sprintf(buf, gGsAvailabilityHostFormat, name);
    }
    if (Gs_ResolveAddress(c ? (char *)gGsAvailabilityHostOverride : buf, 0x6cfc,
                          (SocketAddress *)gGsAvailabilityServerAddress) == 0) return;
    gGsAvailabilityCheck.x0 = Gs_OpenSocket(2, 2, 0);
    if (gGsAvailabilityCheck.x0 == -1) return;
    gGsAvailabilityCheck.xc = 9;
    len = Runtime_GetStringLength(name);
    memcpy(gGsAvailabilityQuery_GameName, (signed char *)name, len + 1);
    gGsAvailabilityCheck.x4c = len + 6;
    Gs_SendAvailabilityQuery();
    gGsAvailabilityCheck.x54 = 0;
}
