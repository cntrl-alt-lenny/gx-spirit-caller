#include "../game/sockets.h"

#define DNS_PORT 53
#define DNS_TYPE_ADDRESS 1

/* Asks one name server. Returns the address, 0 without an answer, or -1 when there is no such name,
 * the name is too long or `server` is 0. */
int resolve_sub(char *name, int server, int id) {
    int result;

    if (server == 0) {
        return -1;
    }
    CPS_SocUse();
    CPS_SocDatagramMode();
    Cps_SetSocketEndpoints(0, DNS_PORT, server);
    result = resolve_common((u8 *)name, DNS_TYPE_ADDRESS, id, 0, 0);
    CPS_SocRelease();
    return result;
}
