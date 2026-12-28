/* Sends SYN up to three times and sleeps after each until the socket's thread is woken. Without an
 * IP address of our own it does not sleep and does not try again. Returns 0 when the connection is
 * established, 1 otherwise. */
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>
#include <nitro/os_time.h>

#include "../game/cps.h"

extern unsigned int get_seqno(void);
extern void tcp_send_handshake(CpsSocket *socket, int flags, int unused);

int CPSi_TcpConnectRaw(CpsSocket *socket) {
    unsigned int retry;
    u32 sequence = get_seqno();

    for (retry = 0; retry < 3; retry++) {
        int irq;

        socket->sendSequence = sequence;
        socket->state = CPS_STATE_SYN_SENT;
        socket->connectTick = (unsigned int)(OS_GetTick() >> 16);
        tcp_send_handshake(socket, TCP_SYN, 0x18);
        irq = OS_DisableIrq();
        if (gOwnIpAddress != 0) {
            socket->wait = CPS_WAIT_OPEN;
            OS_SleepThread(NULL);
        }
        OS_RestoreIrq(irq);
        if (socket->state == CPS_STATE_ESTABLISHED) {
            return 0;
        }
        if (gOwnIpAddress == 0) {
            break;
        }
    }
    return 1;
}
