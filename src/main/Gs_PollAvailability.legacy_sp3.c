#include "game/datagrams.h"

extern int gGsServiceStatus;
extern int Gs_ParseAvailabilityReply(signed char *reply, int len, unsigned char *sender, int *out);
extern void Gs_SendAvailabilityQuery(void);
extern int Gs_ReceiveDatagram(int sock, void *buffer, int size, int flags, SocketAddress *from,
                              int *fromLen);
extern int Gs_CloseSocket(int socket);
extern int Gs_IsSocketReadable(int a0);

int Gs_PollAvailability(void) {
    signed char name[0x40];
    union { unsigned char bytes[8]; SocketAddress address; } hdr;
    int size = 8;
    int flags;
    if (gGsAvailabilityCheck.socket == -1) {
        gGsServiceStatus = 1;
        return 1;
    }
    if (Gs_IsSocketReadable(gGsAvailabilityCheck.socket)) {
        int len = Gs_ReceiveDatagram(gGsAvailabilityCheck.socket, name, 0x40, 0, &hdr.address, &size);
        if (Gs_ParseAvailabilityReply(name, len, hdr.bytes, &flags) == 0) {
            Gs_CloseSocket(gGsAvailabilityCheck.socket);
            if (flags & 1) gGsServiceStatus = 2;
            else if (flags & 2) gGsServiceStatus = 3;
            else gGsServiceStatus = 1;
            return gGsServiceStatus;
        }
    }
    if ((unsigned int)Gs_GetMilliseconds() > gGsAvailabilityCheck.sentTime + 0x7d0) {
        if (gGsAvailabilityCheck.retries == 1) {
            Gs_CloseSocket(gGsAvailabilityCheck.socket);
            gGsServiceStatus = 1;
            return 1;
        }
        Gs_SendAvailabilityQuery();
        gGsAvailabilityCheck.retries++;
    }
    return 0;
}



