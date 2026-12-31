#include "../game/socket_service.h"
#include "../game/sockets.h"

#include "../game/dwc_session.h"

#include "../game/socket_callbacks.h"

extern SoclConfig gSocStartupConfig;

/* Convert the network addresses to host byte order before starting the socket layer. */
int SOC_Startup(DwcApSocketSettings *settings) {
    unsigned int address;

    gSocStartupConfig.useDhcp = settings->isAutoAddress == 1;
    address = settings->address;
    gSocStartupConfig.address = SOC_SWAP32(address);
    address = settings->subnetMask;
    gSocStartupConfig.subnetMask = SOC_SWAP32(address);
    address = settings->gateway;
    gSocStartupConfig.gateway = SOC_SWAP32(address);
    address = settings->dns1;
    gSocStartupConfig.nameServers[0] = SOC_SWAP32(address);
    address = settings->dns2;
    gSocStartupConfig.nameServers[1] = SOC_SWAP32(address);
    gSocStartupConfig.alloc = AllocFunc_SOCL;
    gSocStartupConfig.free = FreeFunc_SOCL;
    gSocAlloc = settings->alloc;
    gSocFree = settings->free;
    gSocStartupConfig.commandPacketCount = 64;
    gSocStartupConfig.mtu = settings->mtu;
    gSocStartupConfig.streamRecvBufferSize = settings->streamRecvBufferSize;
    return SOCL_Startup(&gSocStartupConfig);
}
