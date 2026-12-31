#include "../game/sockets.h"

/* Asks for an address or for more time with it, up to four times until an answer comes. *delay gets
 * the seconds until the next request: half the lease time when the server has agreed, otherwise
 * gDhcpRetryDelay after halving it, or 1 when that is below 60 while renewing or rebinding. Returns 1
 * when the server has agreed. */
int dhcp_request_server(unsigned int *delay, int mode) {
    int response;
    int attempt;
    unsigned int remaining;

    CPS_SocUse();
    CPS_SocDatagramMode();
    if (mode == DHCP_REQUEST_RENEW) {
        Cps_SetSocketEndpoints(DHCP_CLIENT_PORT, DHCP_SERVER_PORT, gDhcpServerAddress);
    } else {
        Cps_SetSocketEndpoints(DHCP_CLIENT_PORT, DHCP_SERVER_PORT, -1); /* broadcast */
    }
    attempt = 0;
    do {
        response = dhcp_analyze_response(dhcp_send_request(mode), attempt);
        if (response != DHCP_RESPONSE_NONE) {
            break;
        }
        attempt++;
    } while (attempt < 4);
    CPS_SocRelease();
    if (response == DHCP_RESPONSE_ACK) {
        *delay = gDhcpLeaseTime >> 1;
        gDhcpRetryDelay = (gDhcpLeaseTime * 3) >> 3;
        return 1;
    }
    *delay = gDhcpRetryDelay = remaining = gDhcpRetryDelay >> 1;
    /* Below 60 CPS_RunNetworkMaintenance goes on: from renewing to rebinding, then to a new
     * address. */
    switch (mode) {
    case DHCP_REQUEST_RENEW:
        if (remaining < 60) {
            *delay = 1;
            gDhcpRetryDelay = gDhcpLeaseTime >> 3;
        }
        break;
    case DHCP_REQUEST_REBIND:
        if (remaining < 60) {
            *delay = 1;
        }
        break;
    }
    return 0;
}
