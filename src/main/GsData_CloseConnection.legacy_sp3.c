/* Shuts down and closes the socket if it is open, forgets the open requests and frees the receive
 * buffer. */

extern int gGsDataSocket;
extern int gGsDataReceivedLength;
extern signed char *gGsDataReceiveBuffer;
extern int gGsDataReceiveCapacity;

extern void GsMem_Free(void *block);
extern int Gs_ShutDownSocket(int socket, int unused);
extern int Gs_CloseSocket(int socket);
extern void GsData_ClearRequests(void);

void GsData_CloseConnection(void)
{
    if (gGsDataSocket != -1) {
        Gs_ShutDownSocket(gGsDataSocket, 2);
        Gs_CloseSocket(gGsDataSocket);
    }

    gGsDataSocket = -1;
    GsData_ClearRequests();

    if (gGsDataReceiveBuffer == 0)
        return;

    GsMem_Free(gGsDataReceiveBuffer);
    gGsDataReceiveBuffer = 0;
    gGsDataReceiveCapacity = 0;
    gGsDataReceivedLength = 0;
}
