#include "../game/buddy_service.h"

static inline void clear_addr(void *p) { int *dst = p; dst[0] = 0; dst[1] = 0; }
typedef struct { unsigned char b[8]; } SockAddr;
typedef struct { char *name; char **aliases; unsigned short addrtype, length; unsigned int **addr_list; } Host;
extern int Gs_OpenSocket(int unused0, int unused1, int unused2);
extern int Gs_SetSocketBlocking(void *self, int flag);
extern int Gs_BindSocket(int sock, SockAddr *addr, unsigned char len);
extern int Gs_ListenOnSocket(int sock, int backlog);
extern int Gs_GetSocketAddress(int a, unsigned char *b, int *c);
extern int Gs_ConnectSocket(int sock, SockAddr *addr, unsigned char len);
extern int Gs_GetSocketError(int unused0);
extern Host *SOC_GetHostByName(char *name);
extern char gGpiConnectionServerHost[], gGpiConnectFileName[], gGpiSocketCreateError[], gGpiSocketNonBlockingError[], gGpiSocketBindError[], gGpiListenError[], gGpiSocketAddressError[], gGpiConnectionHostError[], gGpiAddressAssertText[], gGpiConnectSocketErrorText[];
#define FAIL(msg) { Gpi_SetError(connection, GP_ERROR_SOCKET, msg); \
    Gpi_QueueError(connection, GP_CONNECTION_FAILED, GP_FATAL); return GP_CONNECTION_FAILED; }
int Gpi_OpenConnectionSockets(GpConnection **connection, GpOperation *operation) {
    GpConnection *c = *connection;
    SockAddr addr;
    int size;
    Host *host;
    int error; int socket;
    if (c->firewall == 0) {
        c->peerSocket = Gs_OpenSocket(2, 1, 0);
        socket = c->peerSocket;
        if (socket == -1) FAIL(gGpiSocketCreateError)
        if (Gs_SetSocketBlocking((void *)socket, 0) == 0) FAIL(gGpiSocketNonBlockingError)
        clear_addr(&addr);
        addr.b[1] = 2;
        if (Gs_BindSocket(c->peerSocket, &addr, 8) == -1) FAIL(gGpiSocketBindError)
        if (Gs_ListenOnSocket(c->peerSocket, 5) == -1) FAIL(gGpiListenError)
        size = 8;
        if (Gs_GetSocketAddress(c->peerSocket, addr.b, &size) == -1) FAIL(gGpiSocketAddressError)
        c->peerPort = *(unsigned short *)&addr.b[2];
    } else {
        c->peerSocket = -1;
        c->peerPort = 0;
    }
    c->socket = Gs_OpenSocket(2, 1, 0);
    socket = c->socket;
    if (socket == -1) FAIL(gGpiSocketCreateError)
    if (Gs_SetSocketBlocking((void *)socket, 0) == 0) FAIL(gGpiSocketNonBlockingError)
    host = SOC_GetHostByName(gGpiConnectionServerHost);
    if (host == 0) FAIL(gGpiConnectionHostError)
    clear_addr(&addr);
    addr.b[1] = 2;
    *((unsigned int *)&addr + 1) = **host->addr_list;
    if (*((unsigned int *)&addr + 1) == 0) Assert_Fail(gGpiAddressAssertText, gGpiConnectFileName, 0, 0x90);
    *(unsigned short *)&addr.b[2] = 0xcc74;
    if (Gs_ConnectSocket(c->socket, &addr, 8) == -1) {
        error = Gs_GetSocketError(c->socket);
        if (error != -6 && error != -26 && error != -76) FAIL(gGpiConnectSocketErrorText)
    }
    operation->state = LOGIN_WAIT_CHALLENGE;
    c->connectState = GPI_CONNECTING;
    return 0;
}
