#include "../game/socket_data.h"
#include "../game/runtime_string.h"
#include "../game/sockets.h"
#include <nitro/mi.h>

#include "../game/datagrams.h"

HostEntry *SOC_GetHostByName(char *name) {
    unsigned int addr = SOCL_Resolve(name);
    unsigned int net;

    if (addr == 0) {
        return 0;
    }
    MI_CpuFill8(gSocHostEntryName, 0, SOC_HOST_NAME_SIZE);
    STD_CopyLString(gSocHostEntryName, name, SOC_HOST_NAME_SIZE);
    net = ((addr >> 24) & 0xff) | ((addr >> 8) & 0xff00) | ((addr << 8) & 0xff0000) | ((addr <<
        24) & 0xff000000);
    gSocHostEntry.name = gSocHostEntryName;
    gSocHostEntry.aliases = 0;
    gSocHostEntry.addressType = 2;
    gSocHostEntry.addressLength = 4;
    gSocHostEntry.addresses = gSocHostAddressList;
    gSocHostAddressList[0] = &gSocHostAddress;
    gSocHostAddressList[1] = 0;
    gSocHostAddress = net;
    return &gSocHostEntry;
}
