/* Handles a SYN segment for a socket that find_socket finds. Returns 0 when there is none, else 1.
 * `size` is the length of the data. */
#include "../game/cps.h"

extern void dt_syn_LISTEN(CpsIpHeader *header, CpsTcpHeader *packet, CpsSocket *socket);

int find_specific_socket(CpsIpHeader *header, CpsTcpHeader *packet, int size) {
    CpsSocket *socket = find_socket(header, packet);

    if (socket != NULL) {
        if (socket->state == CPS_STATE_LISTEN) {
            dt_syn_LISTEN(header, packet, socket);
        } else if (socket->state == CPS_STATE_SYN_RECEIVED ||
                   socket->state == CPS_STATE_ESTABLISHED) {
            socket->sendSequence -= 1;
            dt_syn_LISTEN(header, packet, socket);
        } else {
            tcp_send_rst(header, packet, size, 0);
        }
        return 1;
    }
    return 0;
}
