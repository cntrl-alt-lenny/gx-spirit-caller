#include <game/sockets.h>

/* Lays out the pipes and buffers behind the socket, in the block of SOCLi_GetSizeSocket bytes, and
 * starts the pipes' threads. Returns the end of the block. */
char *SOCLi_InitSocket(Socket *socket, SocketSettings *settings) {
    char *cursor = (char *)(socket + 1);
    RecvPipe *recvPipe;
    SendPipe *sendPipe;

    socket->type = settings->type;
    socket->blocking = settings->blocking;
    if (settings->recvBufferSize) {
        socket->recvPipe = (RecvPipe *)cursor;
        ((RecvPipe *)cursor)->consumeLimit = settings->consumeLimit;
        recvPipe = (RecvPipe *)cursor;
        cursor = SOCLi_InitCommandPipe(cursor + sizeof(RecvPipe), (CommandPipe *)cursor,
                                       &settings->recv);
        cursor = (char *)SOCLi_InitSocketBuffer((int)cursor, &socket->cps.recvBuffer.size,
                                                settings->recvBufferSize);
        cursor = (char *)SOCLi_InitSocketBuffer((int)cursor, &socket->cps.unk50.size,
                                                settings->unk08);
        recvPipe->datagramBytesLimit = settings->datagramBytesLimit;
        recvPipe->readers.head = recvPipe->readers.tail = 0;
    }
    if (settings->sendBufferSize == 0) {
        socket->sendPipe = gSoclStartupSocket->sendPipe;
    } else {
        socket->sendPipe = (SendPipe *)cursor;
        ((SendPipe *)cursor)->socket = socket;
        sendPipe = (SendPipe *)cursor;
        cursor = SOCLi_InitCommandPipe(cursor + sizeof(SendPipe), (CommandPipe *)cursor,
                                       &settings->send);
        cursor = (char *)SOCLi_InitSocketBuffer((int)cursor, &socket->cps.sendBuffer.size,
                                                settings->sendBufferSize);
        cursor = (char *)SOCLi_InitSocketBuffer((int)cursor, &socket->cps.writeBuffer.size,
                                                settings->writeBufferSize);
        cursor = (char *)SOCLi_InitSocketBuffer((int)cursor, &sendPipe->ring.size,
                                                settings->ringSize);
        sendPipe->writers.head = sendPipe->writers.tail = 0;
    }
    return cursor;
}
