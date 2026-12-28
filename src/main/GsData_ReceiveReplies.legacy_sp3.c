#include <runtime/string.h>

extern int gGsDataSocket;
extern int data_0219e51c;
extern signed char *gGsDataReceiveBuffer;
extern int gGsDataReceiveCapacity;
extern int gGsDataReceivedLength;
extern void *GsMem_ResizeBlock(void *p, int size);
extern int Gs_ReceiveBuffer(int socket, void *buffer, int size, int flags);
extern int GsData_ProcessReplies(char *cur, int remaining);
extern int GsData_IsSocketReadable(int);
extern void GsData_CloseConnection(void);

int GsData_ReceiveReplies(void) {
    int n;
    int used;
    if (gGsDataSocket == -1) return 0;
    if (data_0219e51c != 5) return 0;
    while (GsData_IsSocketReadable(gGsDataSocket)) {
        if (gGsDataReceiveCapacity - gGsDataReceivedLength < 128) {
            if (gGsDataReceiveCapacity < 256) gGsDataReceiveCapacity = 256;
            else gGsDataReceiveCapacity *= 2;
            gGsDataReceiveBuffer = GsMem_ResizeBlock(gGsDataReceiveBuffer, gGsDataReceiveCapacity + 1);
            if (gGsDataReceiveBuffer == 0) return 0;
        }
        n = gGsDataReceivedLength;
        n = Gs_ReceiveBuffer(gGsDataSocket, gGsDataReceiveBuffer + n, gGsDataReceiveCapacity - n, 0);
        if (n <= 0) {
            GsData_CloseConnection();
            return 0;
        }
        gGsDataReceivedLength += n;
        gGsDataReceiveBuffer[gGsDataReceivedLength] = 0;
        used = GsData_ProcessReplies((char *)gGsDataReceiveBuffer, gGsDataReceivedLength);
        if (used == gGsDataReceivedLength) gGsDataReceivedLength = 0;
        else {
            memmove(gGsDataReceiveBuffer, gGsDataReceiveBuffer + used, gGsDataReceivedLength - used);
            gGsDataReceivedLength -= used;
        }
    }
    return gGsDataSocket != -1;
}
