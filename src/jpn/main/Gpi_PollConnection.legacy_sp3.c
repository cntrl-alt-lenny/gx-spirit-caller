#include "../game/buddy_service.h"

extern char gGpiConnectErrorDebugText[];
extern char gGpiConnectCheckErrorText[];
extern char gGpiConnectionRejectedText[];
extern char gGpiConnectionAcceptedLog[];
extern int Gs_PollSocket(int fd, int *rd, int *wr, int *ex);

int Gpi_PollConnection(GpConnection **connection, int socket, int *state) {
    int a = 0;
    int b = 0;
    int r;

    r = Gs_PollSocket(socket, 0, &a, &b);
    if (r == -1) {
        Gpi_IgnoreDebugMessage((int)connection, gGpiConnectErrorDebugText);
        Gpi_SetError(connection, GP_ERROR_SOCKET, gGpiConnectCheckErrorText);
        Gpi_QueueError(connection, GP_CONNECTION_FAILED, GP_FATAL);
        return GP_CONNECTION_FAILED;
    }
    if (r > 0) {
        if (b != 0) {
            Gpi_IgnoreDebugMessage((int)connection, gGpiConnectionRejectedText);
            *state = 4;
            return 0;
        }
        if (a != 0) {
            Gpi_IgnoreDebugMessage((int)connection, gGpiConnectionAcceptedLog);
            *state = GPI_CONNECTED;
            return 0;
        }
    }
    *state = 0;
    return 0;
}
