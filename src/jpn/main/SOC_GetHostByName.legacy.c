#include "../game/runtime_string.h"
#include "../game/sockets.h"
#include <nitro/mi.h>

#include "../game/datagrams.h"

extern char gSocHostEntryName[];
extern unsigned int *gSocHostAddressList[2];
extern unsigned int gSocHostAddress;

HostEntry *SOC_GetHostByName(char *name) {
    unsigned int addr = SOCL_Resolve(name);
    unsigned int net;

    if (addr == 0) {
        return 0;
    }
    MI_CpuFill8(gSocHostEntryName, 0, 0x101);
    STD_CopyLString(gSocHostEntryName, name, 0x101);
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
