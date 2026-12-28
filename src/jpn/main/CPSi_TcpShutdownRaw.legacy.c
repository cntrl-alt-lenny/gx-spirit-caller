/* Sends FIN and ACK in CPS_STATE_SYN_RECEIVED and CPS_STATE_ESTABLISHED, nothing in
 * CPS_STATE_CLOSED, and only an ACK in any other state. */
#include <nitro/os_sync.h>

#include "../game/cps.h"

extern void tck_send_finack(struct CpsSocket *connection, int unused);
extern void tck_send_ack(struct CpsSocket *connection, int unused);

void CPSi_TcpShutdownRaw(CpsSocket *socket) {
    u8 state;

    OS_YieldThread();
    state = socket->state;
    if (state == CPS_STATE_SYN_RECEIVED || state == CPS_STATE_ESTABLISHED) {
        tck_send_finack(socket, 0x19);
        socket->state = CPS_STATE_FIN_WAIT_1;
    } else if (state != CPS_STATE_CLOSED) {
        tck_send_ack(socket, 0x1a);
    }
}
