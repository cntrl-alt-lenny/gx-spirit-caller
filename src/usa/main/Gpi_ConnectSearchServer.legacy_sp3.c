#include "../game/buddy_service.h"

typedef struct {
    char *name;
    char **aliases;
    unsigned short addrtype;
    unsigned short length;
    unsigned int **addr_list;
} hostent_0206ebe8_t;
typedef struct { unsigned char len; unsigned char family; unsigned short port; unsigned int addr; } Address;
extern int Gs_GetSocketError(int socket);
extern int Gs_ConnectSocket(int sock, void *addr, unsigned char len);
extern int Gs_OpenSocket(int domain, int type, int protocol);
extern int Gs_SetSocketBlocking(void *self, int flag);
extern hostent_0206ebe8_t *SOC_GetHostByName(char *name);
extern char gGpiSearchServerHost[], gGpiOutOfMemoryText[], gGpiSearchFileName[], gGpiSearchSocketCreateError[], gGpiSearchNonBlockingError[], gGpiSearchHostErrorText[], gGpiSearchAddressAssertText[], gGpiSearchSocketConnectError[];
int Gpi_ConnectSearchServer(GpConnection **connection, GpOperation *operation) {
    GpSearch *search = operation->data;
    hostent_0206ebe8_t *host;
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
    if (Gs_SetSocketBlocking((void *)socket, 0) == 0) {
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
    Address addr = {0};
    addr.family = 2;
    addr.addr = **host->addr_list;
    if (addr.addr == 0) {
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
