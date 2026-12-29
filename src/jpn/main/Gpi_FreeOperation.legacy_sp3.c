#include "../game/buddy_service.h"

#define SHUT_DOWN_BOTH 2        /* not used by Gs_ShutDownSocket */

extern char gGpiSearchCountAssertText[];
extern char gGpiOperationFileName[];

/* Frees the operation with its data; a search closes its connection first. */
void Gpi_FreeOperation(GpConnection **connection, GpOperation *operation) {
    GpConnection *c = *connection;

    if (operation->type == OPERATION_SEARCH) {
        GpSearch *search = operation->data;

        c->numSearches -= 1;
        if (c->numSearches < 0) {
            Assert_Fail(gGpiSearchCountAssertText, gGpiOperationFileName, 0, 0xb6);
        }
        Gs_ShutDownSocket(search->socket, SHUT_DOWN_BOTH);
        Gs_CloseSocket(search->socket);
        GsMem_Free(search->outputBuffer.buffer);
        search->outputBuffer.buffer = 0;
        GsMem_Free(search->inputBuffer.buffer);
        search->inputBuffer.buffer = 0;
    }
    GsMem_Free(operation->data);
    operation->data = 0;
    GsMem_Free(operation);
}
