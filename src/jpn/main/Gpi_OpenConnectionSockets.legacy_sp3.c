#include "../game/network_text.h"

#include "game/socket_address.h"

#include "../game/buddy_service.h"

static inline void clear_addr(void *p) { int *dst = p; dst[0] = 0; dst[1] = 0; }
typedef struct HostEntry { char *name; char **aliases; unsigned short addrtype, length; unsigned int **addr_list; } HostEntry;
extern int Gs_OpenSocket(int family, int type, int protocol);
struct Socket;
extern int Gs_SetSocketBlocking(struct Socket *self, int flag);
extern int Gs_BindSocket(int sock, SocketAddress *addr, unsigned char len);
extern int Gs_ListenOnSocket(int sock, int backlog);
extern int Gs_GetSocketAddress(int a, SocketAddress *b, int *c);
extern int Gs_ConnectSocket(int sock, SocketAddress *addr, unsigned char len);
extern int Gs_GetSocketError(int unused0);
extern HostEntry *SOC_GetHostByName(char *name);
extern char gGpiConnectFileName[], gGpiSocketCreateError[], gGpiSocketNonBlockingError[], gGpiSocketBindError[], gGpiListenError[], gGpiSocketAddressError[], gGpiConnectionHostError[], gGpiAddressAssertText[], gGpiConnectSocketErrorText[];
#define FAIL(msg) { Gpi_SetError(connection, GP_ERROR_SOCKET, msg); \
    Gpi_QueueError(connection, GP_CONNECTION_FAILED, GP_FATAL); return GP_CONNECTION_FAILED; }
int Gpi_OpenConnectionSockets(GpConnection **connection, GpOperation *operation) {
    GpConnection *c = *connection;
    SocketAddress addr;
    int size;
    HostEntry *host;
    int error; int socket;
    if (c->firewall == 0) {
        c->peerSocket = Gs_OpenSocket(2, 1, 0);
        socket = c->peerSocket;
        if (socket == -1) FAIL(gGpiSocketCreateError)
        if (Gs_SetSocketBlocking((struct Socket *)socket, 0) == 0) FAIL(gGpiSocketNonBlockingError)
        clear_addr(&addr);
        addr.family = 2;
        if (Gs_BindSocket(c->peerSocket, &addr, 8) == -1) FAIL(gGpiSocketBindError)
        if (Gs_ListenOnSocket(c->peerSocket, 5) == -1) FAIL(gGpiListenError)
        size = 8;
        if (Gs_GetSocketAddress(c->peerSocket, &addr, &size) == -1) FAIL(gGpiSocketAddressError)
        c->peerPort = addr.port;
    } else {
        c->peerSocket = -1;
        c->peerPort = 0;
    }
    c->socket = Gs_OpenSocket(2, 1, 0);
    socket = c->socket;
    if (socket == -1) FAIL(gGpiSocketCreateError)
    if (Gs_SetSocketBlocking((struct Socket *)socket, 0) == 0) FAIL(gGpiSocketNonBlockingError)
    host = SOC_GetHostByName(gGpiConnectionServerHost);
    if (host == 0) FAIL(gGpiConnectionHostError)
    clear_addr(&addr);
    addr.family = 2;
    addr.address = **host->addr_list;
    if (addr.address == 0) Assert_Fail(gGpiAddressAssertText, gGpiConnectFileName, 0, 0x90);
    addr.port = 0xcc74;
    if (Gs_ConnectSocket(c->socket, &addr, 8) == -1) {
        error = Gs_GetSocketError(c->socket);
        if (error != -6 && error != -26 && error != -76) FAIL(gGpiConnectSocketErrorText)
    }
    operation->state = LOGIN_WAIT_CHALLENGE;
    c->connectState = GPI_CONNECTING;
    return 0;
}
