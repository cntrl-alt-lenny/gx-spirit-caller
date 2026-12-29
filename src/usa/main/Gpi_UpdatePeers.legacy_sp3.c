#include "../game/buddy_profiles.h"
#include "../game/gs_sockets.h"
#include "../game/server_browser.h"
#include "../game/buddy_service.h"

/* Gpi_RequestLargerSocketBuffers  tries larger and larger socket buffers */

struct Socket;
extern int Gs_SetSocketBlocking(struct Socket *socket, int isBlocking);

/* If there is a listening socket (Gpi_StartConnection leaves none), tries to accept a connection
 * from another player. Then lets every peer do its next step and removes those that are closed,
 * failed, or silent for too long. Bug of the original: Gs_AcceptSocket reads and writes through the
 * two null pointers. */
int Gpi_UpdatePeers(GpConnection **connection) {
    GpConnection *c = *connection;
    GpPeer *peer;
    GpPeer *next;
    int socket;

    if (c->peerSocket != -1 && Gs_IsSocketReadable(c->peerSocket) != 0) {
        socket = Gs_AcceptSocket(c->peerSocket, 0, 0);
        if (socket != -1) {
            peer = Gpi_CreatePeer(connection, -1, 0);
            if (peer != 0) {
                peer->state = GPI_PEER_WAITING;
                peer->socket = socket;
                Gs_SetSocketBlocking((struct Socket *)socket, 0);
                Gpi_RequestLargerSocketBuffers(peer->socket);
            } else {
                Gs_CloseSocket(socket);
            }
        }
    }
    peer = c->peers;
    while (peer != 0) {
        int result;

        next = peer->next;
        result = Gpi_StepPeer(connection, peer);
        if (peer->state == PEER_CLOSED || result != 0 || Gs_GetSeconds(0) > peer->timeout) {
            Gpi_RemovePeer(connection, peer);
        }
        peer = next;
    }
    return GP_NO_ERROR;
}
