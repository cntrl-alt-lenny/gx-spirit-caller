#include "../game/datagrams.h"

extern int Gs_ReceiveDatagram(int sock, void *buffer, int size, int flags, SocketAddress *from,
                              int *fromLen);
extern int Gs_IsSocketReadable(int a0);
extern int func_02067e18(GsQuery *, GsServer *, signed char *, int);
extern void GsQuery_HandleTextReply(GsQuery *, GsServer *, unsigned char *, int);
extern void GsQuery_HandleBinaryReply(GsQuery *o, GsServer *rec, signed char *p, int len);
void GsQuery_ReceiveReplies(GsQuery *o, int reply) {
    union {
        signed char binary[0x800];
        unsigned char text[0x800];
    } buffer;
    SocketAddress addr;
    int addrlen = 8;
    int sock = reply ? o->replySocket : o->socket;
    if (Gs_IsSocketReadable(sock) == 0) return;
    do {
        int len = Gs_ReceiveDatagram(sock, buffer.binary, 0x7ff, 0, &addr, &addrlen);
        GsServer *n;
        if (len == -1) return;
        buffer.binary[len] = 0;
        for (n = o->active.head; n != 0; n = n->next) {
            if ((reply && (n->listFlags & 8) && n->unk10 == addr.address) ||
                (n->address == addr.address && (n->port == addr.port || reply)) ||
                (n->address == o->publicAddress && (n->listFlags & 2) && n->privateAddress == addr.address && n->privatePort == addr.port)) {
                if (reply) {
                    if (func_02067e18(o, n, buffer.binary, len)) break;
                } else {
                    if (o->protocol == 1) GsQuery_HandleBinaryReply(o, n, buffer.binary, len);
                    else GsQuery_HandleTextReply(o, n, buffer.text, len);
                    break;
                }
            }
        }
    } while (Gs_IsSocketReadable(sock));
}

