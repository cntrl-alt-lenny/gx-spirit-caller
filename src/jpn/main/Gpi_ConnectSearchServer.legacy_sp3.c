#include "../game/gs_sockets.h"
#include "../game/network_text.h"

#include "../game/buddy_service.h"

#include "../game/host_entry.h"
#include "game/socket_address.h"
extern int Gs_ConnectSocket(int sock, SocketAddress *addr, unsigned char len);
extern int Gs_OpenSocket(int family, int type, int protocol);
struct Socket;
extern int Gs_SetSocketBlocking(struct Socket *self, int flag);
extern char gGpiOutOfMemoryText[], gGpiSearchFileName[], gGpiSearchSocketCreateError[], gGpiSearchNonBlockingError[], gGpiSearchHostErrorText[], gGpiSearchAddressAssertText[], gGpiSearchSocketConnectError[];
int Gpi_ConnectSearchServer(GpConnection **connection, GpOperation *operation) {
    GpSearch *search = operation->data;
    HostEntry *host;
    int err;
    int socket;
    search->inputBuffer.capacity = 0x1000;
    search->inputBuffer.buffer = GsMem_Alloc(search->inputBuffer.capacity + 1);
    if (search->inputBuffer.buffer == 0) {
        Gpi_SetErrorString(connection, gGpiOutOfMemoryText);
        return GP_OUT_OF_MEMORY;
    }
    search->socket = Gs_OpenSocket(2, 1, 0);
    socket = search->socket;
    if (socket == -1) {
        Gpi_SetError(connection, GP_ERROR_SOCKET, gGpiSearchSocketCreateError);
        Gpi_QueueError(connection, GP_CONNECTION_FAILED, GP_FATAL);
        return GP_CONNECTION_FAILED;
    }
    if (Gs_SetSocketBlocking((struct Socket *)socket, 0) == 0) {
        Gpi_SetError(connection, GP_ERROR_SOCKET, gGpiSearchNonBlockingError);
        Gpi_QueueError(connection, GP_CONNECTION_FAILED, GP_FATAL);
        return GP_CONNECTION_FAILED;
    }
    host = SOC_GetHostByName(gGpiSearchServerHost);
    if (host == 0) {
        Gpi_SetError(connection, GP_ERROR_SOCKET, gGpiSearchHostErrorText);
        Gpi_QueueError(connection, GP_CONNECTION_FAILED, GP_FATAL);
        return GP_CONNECTION_FAILED;
    }
    SocketAddress addr = {0};
    addr.family = 2;
    addr.address = **host->addresses;
    if (addr.address == 0) {
        Assert_Fail(gGpiSearchAddressAssertText, gGpiSearchFileName, 0, 0x59);
    }
    addr.port = 0xcd74;
    if (Gs_ConnectSocket(search->socket, &addr, 8) == -1) {
        err = Gs_GetSocketError(search->socket);
        if (err != -6 && err != -26 && err != -76) {
            Gpi_SetError(connection, GP_ERROR_SOCKET, gGpiSearchSocketConnectError);
            Gpi_QueueError(connection, GP_CONNECTION_FAILED, GP_FATAL);
            return GP_CONNECTION_FAILED;
        }
    }
    operation->state = SEARCH_CONNECTING;
    return 0;
}
