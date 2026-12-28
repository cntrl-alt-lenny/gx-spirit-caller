/* Returns the listening socket for a SYN, or NULL. A remote port or address of 0 takes any. */
#include "../game/cps.h"

CpsSocket *check_listener(CpsIpHeader *header, CpsTcpHeader *packet) {
    CpsSocket *socket;
    OSThread *thread;

    thread = gOsThreadInfo.list;
    while (thread != NULL) {
        socket = thread->socket;
        if (socket == NULL) {
            goto next;
        }
        if (socket->thread == NULL) {
            goto next;
        }
        if (socket->state != CPS_STATE_LISTEN) {
            goto next;
        }

        if (socket->localPort != Net_Swap16(packet->destinationPort)) {
            goto next;
        }

        if (socket->remotePort != 0) {
            if (socket->remotePort != Net_Swap16(packet->sourcePort)) {
                goto next;
            }
        }

        if (socket->remoteAddress != 0) {
            if (socket->remoteAddress != Net_Read32(header->source)) {
                goto next;
            }
        }

        return socket;
next:
        thread = thread->nextInList;
    }

    return NULL;
}
