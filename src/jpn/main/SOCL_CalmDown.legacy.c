extern void *gSoclStartupSocket;
extern int SOCL_CloseAll(void);
struct Socket;
extern int SOCL_Close(struct Socket *socket);
extern int SOCL_IsClosed(int socket);
extern void SOCLi_TrashSocket(void);
extern int CPS_CalmDown(void);
extern void WCM_SetRecvDCFCallback(void (*callback)(void *, void *, unsigned char *, unsigned int));

int SOCL_CalmDown(void) {
    int r4;

    if (gSoclStartupSocket != 0) {
        r4 = SOCL_CloseAll();
        if (r4 == 0) {
            SOCL_Close(gSoclStartupSocket);
            if (SOCL_IsClosed((int)gSoclStartupSocket) != 0) {
                gSoclStartupSocket = 0;
            }
            r4 = -26;
        }
        SOCLi_TrashSocket();
    } else {
        if (CPS_CalmDown() == 0) {
            r4 = -26;
        } else {
            WCM_SetRecvDCFCallback(0);
            r4 = 0;
        }
    }
    return r4;
}
