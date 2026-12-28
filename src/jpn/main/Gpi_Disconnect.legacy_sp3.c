#include "../game/buddy_service.h"

#define SHUT_DOWN_BOTH 2        /* not used by Gs_ShutDownSocket */

extern char gGpiLogoutRequestTag[];    /* \logout\\sesskey\ */
extern char gGpiRequestFinalTag[];    /* \final\ */
extern char gGpiCmLabel[];

/* Frees what a profile holds for this login; returns 0 if it removed the profile. */
extern int Gpi_ReleaseProfileData(GpConnection **connection, GpProfile *profile, void *unused);

/* Closes the connection and frees its buffers, operations and peers. `sendLogout`: tell the server
 * first. Does nothing when the state is already GPI_DISCONNECTED, as after the server closed it. */
void Gpi_Disconnect(GpConnection **connection, int sendLogout) {
    GpConnection *c = *connection;
    int isClosed;
    GpPeer *peer;
    GpOperation *operation;

    if (c->connectState != GPI_DISCONNECTED) {
        if (c->connectState != GPI_NOT_CONNECTED) {
            if (sendLogout != 0 && c->connectState == GPI_CONNECTED) {
                Gpi_AppendString(connection, &c->outputBuffer, gGpiLogoutRequestTag);
                Gpi_AppendInt(connection, &c->outputBuffer, c->sessionKey);
                Gpi_AppendString(connection, &c->outputBuffer, gGpiRequestFinalTag);
            }
            Gpi_FlushOutputBuffer(connection, c->socket, &c->outputBuffer, &isClosed, 1,
                                  gGpiCmLabel);
            if (c->socket != -1) {
                Gs_ShutDownSocket(c->socket, SHUT_DOWN_BOTH);
                Gs_CloseSocket(c->socket);
                c->socket = -1;
            }
            if (c->peerSocket != -1) {
                Gs_ShutDownSocket(c->peerSocket, SHUT_DOWN_BOTH);
                Gs_CloseSocket(c->peerSocket);
                c->peerSocket = -1;
            }
            c->connectState = GPI_DISCONNECTED;
            c->userId = 0;
            c->profileId = 0;
        }
        GsMem_Free(c->inputBuffer.buffer);
        c->inputBuffer.buffer = 0;
        GsMem_Free(c->line);
        c->line = 0;
        GsMem_Free(c->outputBuffer.buffer);
        c->outputBuffer.buffer = 0;
        GsMem_Free(c->profileUpdates.buffer);
        c->profileUpdates.buffer = 0;
        GsMem_Free(c->userUpdates.buffer);
        c->userUpdates.buffer = 0;
        while ((operation = c->operations) != 0) {
            Gpi_RemoveOperation(connection, operation);
        }
        c->operations = 0;
        peer = c->peers;
        while (peer != 0) {
            GpPeer *old = peer;

            peer = old->next;
            Gpi_FreePeer(connection, old);
        }
        c->peers = 0;
        /* Removing a profile ends the visit, so begin again until none is removed. */
        while (Gpi_VisitProfiles(connection, Gpi_ReleaseProfileData, 0) == 0) {
        }
    }
}
