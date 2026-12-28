/* Writes two blocks to the running thread's socket: each as a packet of its own for UDP and ping,
 * as one stream otherwise. Returns the bytes taken; 0 also when the driver refused the last frame
 * that send_packet was given. */
#include "../game/cps.h"

extern u8 gCpsSendFailed; /* set by send_packet when the driver refuses the frame */
extern void send_udp(u8 *data, u32 size, CpsSocket *socket);
extern void send_ping(u8 *data, int size, CpsSocket *socket);
extern int CPSi_SslWrite2(u8 *first, u32 firstSize, u8 *second, int secondSize,
        CpsSocket *socket);
extern int CPSi_TcpWrite2Raw(u8 *first, u32 firstSize, u8 *second, int secondSize,
        CpsSocket *socket);

int CPSi_SocWrite2(u8 *first, int firstSize, u8 *second, int secondSize) {
    CpsSocket *socket;
    int result;

    socket = gOsThreadInfo.current->socket;
    if (socket == NULL) {
        goto ret0;
    }
    if (socket->state == CPS_STATE_DATAGRAM) {
        if (firstSize != 0) {
            send_udp(first, firstSize, socket);
        }
        if (secondSize != 0) {
            send_udp(second, secondSize, socket);
        }
        result = firstSize + secondSize;
    } else if (socket->state == CPS_STATE_PING) {
        if (firstSize != 0) {
            send_ping(first, firstSize, socket);
        }
        if (secondSize != 0) {
            send_ping(second, secondSize, socket);
        }
        result = firstSize + secondSize;
    } else {
        if (socket->useSsl != 0) {
            result = CPSi_SslWrite2(first, firstSize, second, secondSize, socket);
        } else {
            result = CPSi_TcpWrite2Raw(first, firstSize, second, secondSize, socket);
        }
    }
    if (gCpsSendFailed != 0) {
        goto ret0;
    }
    return result;
ret0:
    return 0;
}
