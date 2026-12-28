#include <runtime/string_compare.h>

#include "../game/datagrams.h"

extern char gGsReportBroadcastAddressText[];        /* "255.255.255.255" */

/* Fills in the socket address for a host, given as numbers or by name, and a port; null is address
 * 0. Returns 0 if the name was not found. Else *entryOut, if wanted, gets what the look-up of a
 * name returned, or null. */
int GsReport_ResolveSockAddr(char *host, int port, void *addressOut, HostEntry **entryOut) {
    SocketAddress *address = addressOut;
    HostEntry *entry = 0;
    unsigned short hostPort = port;

    address->family = ADDRESS_FAMILY_IPV4;
    address->port = SWAP_BYTES_16(hostPort);

    if (host != 0) {
        address->address = Gs_ParseIpv4Address(host);
    } else {
        address->address = 0;
    }

    /* 255.255.255.255 is a proper address, but reads as -1 like a name. */
    if (address->address == -1
        && strcmp((unsigned char *)host, (unsigned char *)gGsReportBroadcastAddressText) != 0) {
        entry = SOC_GetHostByName(host);
        if (entry == 0) {
            return 0;
        }
        address->address = **entry->addresses;
    }

    if (entryOut != 0) {
        *entryOut = entry;
    }
    return 1;
}
