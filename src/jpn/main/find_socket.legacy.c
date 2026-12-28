/* The TCP socket that a received segment is for, or 0. */
#include "../game/cps.h"

extern int check_socket(CpsIpHeader *header, CpsTcpHeader *packet, CpsSocket *socket);

CpsSocket *find_socket(CpsIpHeader *header, CpsTcpHeader *packet) {
    CpsSocket *socket;
    OSThread *thread = gOsThreadInfo.list;
    while (thread != 0) {
        socket = thread->socket;
        if (socket != 0 && socket->thread != 0) {
            if (check_socket(header, packet, socket) != 0) {
                return socket;
            }
        }
        thread = thread->nextInList;
    }
    return 0;
}
