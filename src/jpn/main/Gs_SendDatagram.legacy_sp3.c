#include "../game/datagrams.h"

/* mwcc's built-in copy: a small constant size is expanded inline */
extern void *__memcpy(void *dst, const void *src, unsigned long n);
extern int Gs_CheckSocketResult(int result, int fallback);
extern int SOC_SendTo(int sock, const void *buf, int len, int flags, SocketAddress *to);

/* Sends one datagram to a copy of the address with the length filled in. Returns -1 if it fails. */
int Gs_SendDatagram(int socket, const void *data, int size, int flags, const SocketAddress *to,
                    int toLength) {
    SocketAddress remote;

    __memcpy(&remote, to, sizeof(SocketAddress));
    remote.length = toLength;
    return Gs_CheckSocketResult(SOC_SendTo(socket, data, size, flags, &remote), -1);
}
