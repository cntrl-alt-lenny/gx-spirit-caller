#include <nitro/os_irq.h>

#include "../game/sockets.h"

extern const char *SOCLi_ReadCPSBuffer(Socket *a, int *out_delta, u16 *out_a, u16 *out_18,
        int *out_1c);

int SOCLi_CopyCPSBuffer(Socket *socket, int buffer, int size, u16 *port,
    unsigned int *address) {
    int local8, localC;
    u16 local4, local6;
    int saved = OS_DisableIrq();
    const char *data = SOCLi_ReadCPSBuffer(socket, &local8, &local4, &local6, &localC);
    int r4;

    if (data != 0) {
        if (local8 == 0) {
            r4 = ~5;
        } else {
            int flag = 1;
            s8 byte73 = socket->type;

            r4 = local8;
            if (size > local8) {
                size = local8;
            }
            if (byte73 == 0) {
            } else if (byte73 != 4) {
                flag = 0;
            }
            if (flag != 0) {
                r4 = size;
            }
            MI_CpuCopyBytes(data, (void *)buffer, size);
            if (socket->recvPipe->peek == 0) {
                socket->recvPipe->consumed += r4;
            }
        }
    } else {
        if (local8 == 0) {
            r4 = 0;
        } else {
            r4 = ~0x1b;
        }
        socket->flags &= ~6;
    }
    if (r4 >= 0) {
        if (port != 0) {
            if (address != 0) {
                *port = local6;
                *address = localC;
            }
        }
        if (socket->localPort == 0) {
            socket->localPort = local4;
        }
    }
    OS_RestoreIrq(saved);
    return r4;
}
