#include <nitro/os_irq.h>
#include <nitro/os_sync.h>
#include <nitro/os_time.h>

extern void *get_seqno(void);
extern void tcp_send_handshake(void *connection, int flags, int n);
extern int gOwnIpAddress;

int CPSi_TcpConnectRaw(void *self) {
    unsigned int retry;
    void *h = get_seqno();

    for (retry = 0; retry < 3; retry++) {
        int irq;

        *(void **)((char *)self + 0x28) = h;
        *(unsigned char *)((char *)self + 0x8) = 2;
        *(unsigned int *)((char *)self + 0x10) = (unsigned int)(OS_GetTick() >> 16);
        tcp_send_handshake(self, 2, 0x18);
        irq = OS_DisableIrq();
        if (gOwnIpAddress != 0) {
            *(int *)((char *)self + 0x4) = 1;
            OS_SleepThread(0);
        }
        OS_RestoreIrq(irq);
        if (*(unsigned char *)((char *)self + 0x8) == 4) {
            return 0;
        }
        if (gOwnIpAddress == 0) {
            break;
        }
    }
    return 1;
}
