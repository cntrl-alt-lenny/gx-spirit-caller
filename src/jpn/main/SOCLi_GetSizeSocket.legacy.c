#include "../game/sockets.h"

/* Mirror SOCLi_InitSocket. Each private pipe and its buffers share the socket allocation. */
int SOCLi_GetSizeSocket(SocketSettings *settings) {
    int total = sizeof(Socket);
    unsigned short size;

    size = settings->recvBufferSize;
    if (size != 0) {
        total += sizeof(RecvPipe);
        total += SOCLi_RoundUp4(size);
        size = settings->extraRecvBufferSize;
        total += SOCLi_RoundUp4(size);
        total += SOCLi_GetSizeCommandPipe(&settings->recv);
    }
    size = settings->sendBufferSize;
    if (size != 0) {
        total += sizeof(SendPipe);
        total += SOCLi_RoundUp4(size);
        size = settings->writeBufferSize;
        total += SOCLi_RoundUp4(size);
        size = settings->ringSize;
        total += SOCLi_RoundUp4(size);
        total += SOCLi_GetSizeCommandPipe(&settings->send);
    }
    return total;
}
