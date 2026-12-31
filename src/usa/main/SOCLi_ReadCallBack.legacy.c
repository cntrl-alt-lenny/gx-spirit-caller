#include "../game/socket_service.h"
#include "../game/thread_ops.h"
#include "../game/sockets.h"

extern unsigned char *CPS_SocRead(int *length);

int SOCLi_ReadCallBack(CommandPacket *packet) {
    unsigned int length;
    Socket *p = packet->socket;
    RecvPipe *inner = p->recvPipe;
    int dest = packet->args.read.buffer;

    length = packet->args.read.size;
    u16 *out1 = packet->args.read.remotePort;
    unsigned int *out2 = packet->args.read.remoteAddress;
    int base = inner->consumed;
    int count;
    int result;

    for (;;) {
        int flag;

        result = (int)CPS_SocRead(&count);
        if (result == 0 || count - base > 0) {
            break;
        }
        flag = 1;
        if (p->type == SOCKET_STREAM) {
        } else if (p->type != SOCKET_STREAM_DIRECT) {
            flag = 0;
        }
        if (flag != 0) {
            if (p->cps.state != CPS_STATE_CONNECTED) {
                result = 0;
                break;
            }
        }
        OS_Sleep(10);
    }
    if (p->type == SOCKET_STREAM_DIRECT) {
        if (result == 0) {
            return 0;
        }
        if (length > (unsigned int)count) {
            length = count;
        }
        MI_CpuCopyBytes((const void *)result, (void *)dest, length);
        CPS_SocConsume(length);
        return length;
    }
    if (result == 0) {
        result = 0;
    } else {
        result = SOCLi_CopyCPSBuffer(p, dest, length, out1, out2);
    }
    if (result <= 0) {
        return result;
    }
    if (inner->consumed >= inner->consumeLimit) {
        SOCLi_ConsumeCPSBuffer(p);
    }
    return result;
}
