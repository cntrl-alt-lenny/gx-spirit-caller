/* Shuts down and closes the socket if it is open, forgets the open requests and frees the receive
 * buffer. */

#include "../game/gs_request_data.h"
#include "../game/buddy_service.h"
#include "../game/gs_data.h"

void GsData_CloseConnection(void)
{
    if (gGsDataSocket != -1) {
        Gs_ShutDownSocket(gGsDataSocket, 2);
        Gs_CloseSocket(gGsDataSocket);
    }

    gGsDataSocket = -1;
    GsData_ClearRequests();

    if (gGsDataReceiveBuffer == 0) {
        return;
    }

    GsMem_Free(gGsDataReceiveBuffer);
    gGsDataReceiveBuffer = 0;
    gGsDataReceiveCapacity = 0;
    gGsDataReceivedLength = 0;
}
