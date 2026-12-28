/* Sends a segment without data. On the receive thread, when an ARP answer is needed first, it
 * only asks for one and the segment is not sent. */
#include "../game/cps.h"

extern int no_need_inq(int address);

void tcp_send_handshake(CpsSocket *socket, int flags, int unused) {
    if (no_need_inq(socket->remoteAddress) == 0) {
        if (gOsThreadInfo.current == &gCpsTcpipThread) {
            goto ask;
        }
    }
    send_tcp(NULL, 0, socket, flags, unused);
    return;
ask:
    send_arprequest(get_targetip(socket->remoteAddress));
}
