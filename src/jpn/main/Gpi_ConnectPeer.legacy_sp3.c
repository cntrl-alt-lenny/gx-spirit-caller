#include "../game/buddy_service.h"

typedef struct {
    char len;
    char family;
    short port;
    int addr;
} sa_t;

extern int Gs_OpenSocket(int a, int b, int c);
extern int Gs_SetSocketBlocking(int self, int flag);
extern void Gpi_EnlargeSocketBuffers(int fd);
extern int Gs_ConnectSocket(int sock, sa_t *addr, unsigned char len);
extern int Gs_GetSocketError(int fd);

extern char gGpiPeerConnectError[];
extern char gGpiCreateSocketErrorText[];
extern char gGpiPeerNonBlockingError[];
extern char gGpiSocketConnectError[];

int Gpi_ConnectPeer(GpConnection **connection, GpPeer *peer) {
    sa_t sa;
    GpProfile *profile;
    int r;

    if (!Gpi_FindProfile(connection, peer->profileId, &profile)) {
        Gpi_SetErrorString(connection, gGpiPeerConnectError);
        return GP_CONNECTION_FAILED;
    }
    peer->socket = Gs_OpenSocket(2, 1, 0);
    if (peer->socket == -1) {
        Gpi_SetError(connection, GP_ERROR_SOCKET, gGpiCreateSocketErrorText);
        Gpi_QueueError(connection, GP_CONNECTION_FAILED, GP_NON_FATAL);
        return GP_CONNECTION_FAILED;
    }
    if (!Gs_SetSocketBlocking(peer->socket, 0)) {
        Gpi_SetError(connection, GP_ERROR_SOCKET, gGpiPeerNonBlockingError);
        Gpi_QueueError(connection, GP_CONNECTION_FAILED, GP_NON_FATAL);
        return GP_CONNECTION_FAILED;
    }
    Gpi_EnlargeSocketBuffers(peer->socket);
    int *p = (int *)&sa;
    p[0] = 0;
    p[1] = 0;
    sa.family = 2;
    sa.addr = profile->buddy->address;
    sa.port = profile->buddy->port;
    if (Gs_ConnectSocket(peer->socket, &sa, 8) == -1) {
        r = Gs_GetSocketError(peer->socket);
        if (r != -6 && r != -26 && r != -76) {
            Gpi_SetError(connection, GP_ERROR_SOCKET, gGpiSocketConnectError);
            Gpi_QueueError(connection, GP_CONNECTION_FAILED, GP_FATAL);
            return GP_CONNECTION_FAILED;
        }
    }
    peer->state = PEER_CONNECTING;
    return 0;
}
