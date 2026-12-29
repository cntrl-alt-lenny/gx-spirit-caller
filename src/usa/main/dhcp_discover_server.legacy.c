#include "../game/sockets.h"

extern int dhcp_send_discover(void);

int dhcp_discover_server(void) {
    int result;
    int attempt;

    CPS_SocUse();
    CPS_SocDatagramMode();
    Cps_SetSocketEndpoints(DHCP_CLIENT_PORT, DHCP_SERVER_PORT, -1);
    attempt = 0;
    do {
        result = dhcp_analyze_response(dhcp_send_discover(), attempt);
        if (result == DHCP_RESPONSE_OFFER) {
            break;
        }
        attempt++;
    } while (attempt < 4);
    CPS_SocRelease();
    return result == DHCP_RESPONSE_OFFER ? 1 : 0;
}
