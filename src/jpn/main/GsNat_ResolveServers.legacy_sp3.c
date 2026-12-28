#include "../game/datagrams.h"

extern char *gGsNatSecondServerHostName;         /* replaces the host name of the second server if not null */
extern char *gGsNatFirstServerHostOverride;         /* the same for the first server */
extern unsigned int gGsNatServer2Address;  /* the address of the second server, 0 if not known */
extern unsigned int gGsNatServer1Address;  /* the address of the first server, 0 if not known */
extern char gGsNatFirstServerHost[];        /* "natneg1.gs.nintendowifi.net" */
extern char gGsNatSecondServerHost[];        /* "natneg2.gs.nintendowifi.net" */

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
