#include "../game/datagrams.h"

extern int Gs_ParseIpv4Address(char *text);
extern HostEntry *SOC_GetHostByName(char *name);

/* Fills `address` from a dotted address or a host name; a text that parses to -1 is looked up as a
 * host name. Returns 0 when the name is not found. */
int Gs_ResolveAddress(char *name, int port, SocketAddress *address) {
    HostEntry *host;
    unsigned short shortPort = port;

    address->family = ADDRESS_FAMILY_IPV4;
    address->port = SWAP_BYTES_16(shortPort);
    address->address = Gs_ParseIpv4Address(name);
    if (address->address == -1) {
        host = SOC_GetHostByName(name);
        if (host == 0) {
            return 0;
        }
        address->address = *host->addresses[0];
    }
    return 1;
}
