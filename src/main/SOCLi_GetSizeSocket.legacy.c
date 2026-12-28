#include <game/sockets.h>

/* The size of the one block that holds a socket, its pipes and all its buffers. */
int SOCLi_GetSizeSocket(SocketSettings *settings) {
    int total = sizeof(Socket);
    unsigned short size;

    size = settings->recvBufferSize;
    if (size != 0) {
        total += sizeof(RecvPipe);
        total += SOCLi_RoundUp4(size);
        size = settings->unk08;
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
