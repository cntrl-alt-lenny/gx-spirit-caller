/* Takes a segment with RST: closes the socket and wakes its thread if that waits for a connection
 * or for stream data. */
#include "../game/network_packets.h"
#include <nitro/os_sync.h>

#include "../game/cps.h"

void dt_rst(CpsIpHeader *header, CpsTcpHeader *packet) {
    CpsSocket *socket = find_socket(header, packet);

    if (socket == NULL) {
        return;
    }
    OS_YieldThread();
    socket->state = CPS_STATE_CLOSED;
    /* Neither CPS_WAIT_OPEN nor CPS_WAIT_STREAM; written as two tests it does not match. */
    if ((u32)(socket->wait - CPS_WAIT_OPEN) > CPS_WAIT_STREAM - CPS_WAIT_OPEN) {
        return;
    }
    socket->wait = CPS_WAIT_NONE;
    OS_WakeupThreadDirect(socket->thread);
}
