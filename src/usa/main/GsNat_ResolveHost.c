#include "../game/datagrams.h"

/* The address of a host given as numbers or by name; 0 if it is not found. */
int GsNat_ResolveHost(char *host) {
    int result;
    HostEntry *entry;
    result = Gs_ParseIpv4Address(host);
    if (result != -1) {
        return result;
    }
    entry = SOC_GetHostByName(host);
    if (entry == 0) {
        return 0;
    }
    return **entry->addresses;
}
