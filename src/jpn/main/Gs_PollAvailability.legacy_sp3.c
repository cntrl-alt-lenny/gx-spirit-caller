typedef struct {
    int x0;
    char pad[0x4c];
    unsigned int x50;
    int x54;
} State;
extern State gGsAvailabilityCheck;
extern int gGsServiceStatus;
extern int Gs_ParseAvailabilityReply(signed char *name, int len, unsigned char *hdr, int *out);
extern void Gs_SendAvailabilityQuery(void);
extern int Gs_ReceiveDatagram(int sock, void *buffer, int size, int flags, unsigned char *from,
                              int *fromLen);
extern int Gs_CloseSocket(int socket);
extern int Gs_IsSocketReadable(int a0);
extern int Gs_GetMilliseconds(void);
int Gs_PollAvailability(void) {
    signed char name[0x40];
    unsigned char hdr[8];
    int size = 8;
    int flags;
    if (gGsAvailabilityCheck.x0 == -1) {
        gGsServiceStatus = 1;
        return 1;
    }
    if (Gs_IsSocketReadable(gGsAvailabilityCheck.x0)) {
        int len = Gs_ReceiveDatagram(gGsAvailabilityCheck.x0, name, 0x40, 0, hdr, &size);
        if (Gs_ParseAvailabilityReply(name, len, hdr, &flags) == 0) {
            Gs_CloseSocket(gGsAvailabilityCheck.x0);
            if (flags & 1) gGsServiceStatus = 2;
            else if (flags & 2) gGsServiceStatus = 3;
            else gGsServiceStatus = 1;
            return gGsServiceStatus;
        }
    }
    if ((unsigned int)Gs_GetMilliseconds() > gGsAvailabilityCheck.x50 + 0x7d0) {
        if (gGsAvailabilityCheck.x54 == 1) {
            Gs_CloseSocket(gGsAvailabilityCheck.x0);
            gGsServiceStatus = 1;
            return 1;
        }
        Gs_SendAvailabilityQuery();
        gGsAvailabilityCheck.x54++;
    }
    return 0;
}



