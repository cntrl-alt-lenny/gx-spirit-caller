/* Returns the listening socket for a SYN, or NULL. A remote port or address of 0 takes any. */
#include "../game/network_packets.h"
#include "../game/cps.h"

CpsSocket *check_listener(CpsIpHeader *header, CpsTcpHeader *packet) {
    CpsSocket *socket;
    OSThread *thread;

    for (thread = gOsThreadInfo.list; thread != NULL; thread = thread->nextInList) {
        socket = thread->socket;
        if (socket == NULL) {
            continue;
        }
        if (socket->thread == NULL) {
            continue;
        }
        if (socket->state != CPS_STATE_LISTEN) {
            continue;
        }

        if (socket->localPort != Net_Swap16(packet->destinationPort)) {
            continue;
        }

        if (socket->remotePort != 0 && socket->remotePort != Net_Swap16(packet->sourcePort)) {
            continue;
        }

        if (socket->remoteAddress != 0 && socket->remoteAddress != Net_Read32(header->source)) {
            continue;
        }

        return socket;
    }

    return NULL;
}
