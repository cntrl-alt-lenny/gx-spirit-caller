#include "../game/sockets.h"

/* Lay out private pipes in the socket allocation. A socket without send space shares a pipe. */
char *SOCLi_InitSocket(Socket *socket, SocketSettings *settings) {
    char *cursor = (char *)(socket + 1);
    RecvPipe *recvPipe;
    SendPipe *sendPipe;

    socket->type = settings->type;
    socket->blocking = settings->blocking;
    if (settings->recvBufferSize) {
        socket->recvPipe = (RecvPipe *)cursor;
        recvPipe = (RecvPipe *)cursor;
        recvPipe->consumeLimit = settings->consumeLimit;
        cursor = SOCLi_InitCommandPipe(cursor + sizeof(RecvPipe), (CommandPipe *)cursor,
                                       &settings->recv);
        cursor = SOCLi_InitSocketBuffer(cursor, &socket->cps.recvBuffer,
            settings->recvBufferSize);
        cursor = SOCLi_InitSocketBuffer(cursor, &socket->cps.extraRecvBuffer,
            settings->extraRecvBufferSize);
        recvPipe->datagramBytesLimit = settings->datagramBytesLimit;
        recvPipe->readers.head = recvPipe->readers.tail = 0;
    }
    if (settings->sendBufferSize == 0) {
        socket->sendPipe = gSoclStartupSocket->sendPipe;
    } else {
        socket->sendPipe = (SendPipe *)cursor;
        sendPipe = (SendPipe *)cursor;
        sendPipe->socket = socket;
        cursor = SOCLi_InitCommandPipe(cursor + sizeof(SendPipe), (CommandPipe *)cursor,
                                       &settings->send);
        cursor = SOCLi_InitSocketBuffer(cursor, &socket->cps.sendBuffer,
            settings->sendBufferSize);
        cursor = SOCLi_InitSocketBuffer(cursor, &socket->cps.writeBuffer,
            settings->writeBufferSize);
        cursor = SOCLi_InitSocketBuffer(cursor, &sendPipe->ring,
            settings->ringSize);
        sendPipe->writers.head = sendPipe->writers.tail = 0;
    }
    return cursor;
}
