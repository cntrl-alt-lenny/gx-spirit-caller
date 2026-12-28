#include "../game/buddy_service.h"

/* Closes the peer's socket and frees it with its buffers and waiting messages. */
void Gpi_FreePeer(GpConnection **connection, GpPeer *peer) {
    Gs_ShutDownSocket(peer->socket, 2);     /* the 2 is not used */
    Gs_CloseSocket(peer->socket);
    GsMem_Free(peer->inputBuffer.buffer);
    peer->inputBuffer.buffer = 0;
    GsMem_Free(peer->outputBuffer.buffer);
    peer->outputBuffer.buffer = 0;
    if (peer->messages != 0) {
        DArray_FreeArray(peer->messages);
        peer->messages = 0;
    }
    GsMem_Free(peer);
}
