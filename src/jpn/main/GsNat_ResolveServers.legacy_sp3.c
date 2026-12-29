#include "../game/nat_data.h"
#include "../game/datagrams.h"

/* Looks up the two servers for NAT negotiation, as far as they are not known yet. Returns 1 if
 * both are known. */
int GsNat_ResolveServers(void) {
    if (gGsNatServer1Address == 0) {
        gGsNatServer1Address = GsNat_ResolvePrefixedHost(gGsNatFirstServerHostOverride, gGsNatFirstServerHost);
    }
    if (gGsNatServer2Address == 0) {
        gGsNatServer2Address = GsNat_ResolvePrefixedHost(gGsNatSecondServerHostName, gGsNatSecondServerHost);
    }
    if (gGsNatServer1Address == 0 || gGsNatServer2Address == 0) {
        return 0;
    }
    return 1;
}
