#include "../game/gs_sockets.h"
#include "../game/sockets.h"
#include "../game/gs_local_host.h"

extern unsigned int *gGsLocalHostAddressList[2];
extern unsigned int gGsLocalHostAddress;
extern char *gGsLocalHostAliases[1];
extern char gGsLocalHostName[];

HostEntry *Gs_GetLocalHost(void) {
    gGsLocalHost.name = gGsLocalHostName;
    gGsLocalHost.aliases = gGsLocalHostAliases;
    gGsLocalHost.addressType = 2;
    gGsLocalHost.addressLength = 0;
    gGsLocalHost.addresses = gGsLocalHostAddressList;
    gGsLocalHostAddress = 0;
    SOC_U32to4U8(SOCL_GetHostID(), (unsigned char *)&gGsLocalHostAddress);
    if (gGsLocalHostAddress == 0) {
        return 0;
    }
    gGsLocalHostAddressList[0] = &gGsLocalHostAddress;
    gGsLocalHost.addressLength = 4;
    gGsLocalHostAddressList[1] = 0;
    return &gGsLocalHost;
}
