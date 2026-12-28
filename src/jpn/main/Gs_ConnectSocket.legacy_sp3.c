#include "../game/datagrams.h"

extern int SOC_Connect(int s, SocketAddress *sa);
extern int Gs_CheckSocketResult(int result, int fallback);

int Gs_ConnectSocket(int sock, SocketAddress *addr, unsigned char len) {
    SocketAddress tmp;

    tmp.raw = addr->raw;
    tmp.length = len;
    return Gs_CheckSocketResult(SOC_Connect(sock, &tmp), -1);
}
