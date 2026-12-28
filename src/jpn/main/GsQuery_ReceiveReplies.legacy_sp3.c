#include "../game/datagrams.h"

/* server_browser.h declares these flags with a different query type. */
#define GS_ENTRY_PRIVATE_ADDRESS 0x02
#define GS_ENTRY_UNK10 0x08

extern int Gs_ReceiveDatagram(int sock, void *buffer, int size, int flags, SocketAddress *from,
                              int *fromLen);
extern int Gs_IsSocketReadable(int a0);
extern int func_02067e18(GsQuery *query, GsServer *server, signed char *buffer, int size);
extern void GsQuery_HandleTextReply(GsQuery *o, GsServer *n, unsigned char *p, int unused3);
extern void GsQuery_HandleBinaryReply(GsQuery *o, GsServer *rec, signed char *p, int len);

/* The reply socket can match a server by address alone. */
void GsQuery_ReceiveReplies(GsQuery *query, int fromReplySocket) {
    union {
        signed char binary[0x800];
        unsigned char text[0x800];
    } buffer;
    SocketAddress from;
    int addressSize = sizeof(from);
    int sock = fromReplySocket ? query->replySocket : query->socket;
    if (Gs_IsSocketReadable(sock) == 0) {
        return;
    }
    do {
        int len = Gs_ReceiveDatagram(sock, buffer.binary, sizeof(buffer.binary) - 1, 0,
                                     &from, &addressSize);
        GsServer *server;
        if (len == -1) {
            return;
        }
        buffer.binary[len] = 0;
        for (server = query->active.head; server != 0; server = server->next) {
            if ((fromReplySocket && (server->listFlags & GS_ENTRY_UNK10) &&
                 server->unk10 == from.address) ||
                (server->address == from.address && (server->port == from.port || fromReplySocket)) ||
                (server->address == query->publicAddress &&
                 (server->listFlags & GS_ENTRY_PRIVATE_ADDRESS) &&
                 server->privateAddress == from.address && server->privatePort == from.port)) {
                if (fromReplySocket) {
                    if (func_02067e18(query, server, buffer.binary, len)) {
                        break;
                    }
                } else {
                    if (query->protocol == 1) {
                        GsQuery_HandleBinaryReply(query, server, buffer.binary, len);
                    } else {
                        GsQuery_HandleTextReply(query, server, buffer.text, len);
                    }
                    break;
                }
            }
        }
    } while (Gs_IsSocketReadable(sock));
}

