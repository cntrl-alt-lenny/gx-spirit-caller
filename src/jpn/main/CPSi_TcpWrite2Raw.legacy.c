/* Sends two blocks over a TCP connection and sends again what the peer does not acknowledge. Stops
 * when the connection or the link goes, or after 159 ticks (OS_GetTick() >> 16) without progress.
 * Returns the bytes acknowledged. */
#include <nitro/os_time.h>

#include "../game/cps.h"

extern int tcp_write_do2(u8 *first, u32 firstSize, u8 *second, int secondSize, CpsSocket *socket, int single);
extern void Cps_YieldOrSleep(void);
extern int (*gCpsLinkIsOnFunc)(void); /* is the link up */

int CPSi_TcpWrite2Raw(u8 *first, u32 firstSize, u8 *second, int secondSize, CpsSocket *socket) {
    int total = 0;
    int delta;
    int oneByte = 0; /* the peer's window stayed closed: probe with one byte */
    int last;
    int start;

    socket->segmentCount = 0;
    last = (unsigned int)(OS_GetTick() >> 16);
    while (gCpsLinkIsOnFunc() && firstSize != 0 && socket->state == CPS_STATE_ESTABLISHED &&
        (int)((unsigned int)(OS_GetTick() >> 16) - last) < 159) {
        u32 oldSequence = socket->sendSequence;

        tcp_write_do2(first, firstSize, second, secondSize, socket, oneByte);
        start = (unsigned int)(OS_GetTick() >> 16);
        do {
            Cps_YieldOrSleep();
        } while (gCpsLinkIsOnFunc() && socket->state == CPS_STATE_ESTABLISHED &&
            socket->sendSequence != socket->peerAck &&
            (int)((unsigned int)(OS_GetTick() >> 16) - start) < 15 &&
            (!oneByte || socket->peerWindow == 0));
        delta = socket->peerAck - oldSequence;
        total += delta;
        if (delta != 0) {
            last = (unsigned int)(OS_GetTick() >> 16);
        }
        socket->sendSequence = socket->peerAck;
        if (socket->state == CPS_STATE_ESTABLISHED && socket->peerWindow == 0 && delta == 0) {
            if (oneByte == 0) {
                start = (unsigned int)(OS_GetTick() >> 16);
                while (gCpsLinkIsOnFunc() &&
                    (int)((unsigned int)(OS_GetTick() >> 16) - start) < 15) {
                    Cps_YieldOrSleep();
                    if (socket->peerWindow != 0) {
                        break;
                    }
                }
                if (socket->peerWindow == 0) {
                    oneByte = 1;
                }
            }
        } else {
            oneByte = 0;
        }
        if (delta < firstSize) {
            first += delta;
            firstSize -= delta;
        } else {
            u32 n = delta - firstSize;

            first = second + n;
            firstSize = secondSize - n;
            second = NULL;
            secondSize = 0;
        }
    }
    return total;
}
