#include "../game/buddy_service.h"

extern int Gs_SendBuffer(int socket, const void *data, int size, int flags);
extern int Gs_GetSocketError(int socket);
extern char gGpiSocketSendErrorText[];
extern char gGpiSendClosedLogFormat[];

/* Sends once. For the socket errors -6, -26 and -76 nothing counts as sent and no error is
 * returned; any other error is a failure. `name` tells who sends: "CM" to the server, "SM" to the
 * search server, "PR" and "PT" to a peer. The game is not told about a failure of "PR". */
int Gpi_SendSocketBytes(GpConnection **connection, int socket, const void *data, int size,
                        int *isClosed, int *bytesSent, char *name) {
    int sent;
    int error;

    sent = Gs_SendBuffer(socket, data, size, 0);
    if (sent == -1) {
        error = Gs_GetSocketError(socket);
        if (error != -6 && error != -26 && error != -76) {
            if (name[0] == 'P' && name[1] == 'R') {
                return GP_CONNECTION_FAILED;
            }
            Gpi_SetError(connection, GP_ERROR_SOCKET, gGpiSocketSendErrorText);
            Gpi_QueueError(connection, GP_CONNECTION_FAILED, GP_NON_FATAL);
            return GP_CONNECTION_FAILED;
        }
        *bytesSent = 0;
        *isClosed = 0;
    } else if (sent != 0) {
        *bytesSent = sent;
        *isClosed = 0;
    } else {
        Gpi_IgnoreDebugMessage((int)connection, gGpiSendClosedLogFormat, name);
        *bytesSent = 0;
        *isClosed = 1;
    }
    return GP_NO_ERROR;
}
