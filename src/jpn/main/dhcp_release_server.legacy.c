#include "../game/cps_send_buffer.h"
#include "../game/sockets.h"

/* Gives the address back to the DHCP server; there is no answer to wait for. */
void dhcp_release_server(void) {
    u8 *p;
    int buffer;

    CPS_SocUse();
    CPS_SocDatagramMode();
    Cps_SetSocketEndpoints(DHCP_CLIENT_PORT, DHCP_SERVER_PORT, gDhcpServerAddress);
    buffer = (int)DHCP_SEND_BUFFER;
    p = dhcp_setcommon((u8 *)buffer, DHCP_RELEASE, 0);
    *p++ = DHCP_OPTION_END;
    p = (u8 *)pad_mem(0, DHCP_MESSAGE_SIZE, (int)p, (int)p - buffer);
    CPS_SocWrite((u8 *)buffer, (int)p - buffer);
    CPS_SocRelease();
}
