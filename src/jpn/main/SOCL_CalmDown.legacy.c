#include "../game/socket_service.h"
#include "../game/sockets.h"
struct Socket;
extern int CPS_CalmDown(void);
extern void WCM_SetRecvDCFCallback(void (*callback)(void *, void *, unsigned char *, unsigned int));

int SOCL_CalmDown(void) {
    int result;

    if (gSoclStartupSocket != 0) {
        result = SOCL_CloseAll();
        if (result == 0) {
            SOCL_Close(gSoclStartupSocket);
            if (SOCL_IsClosed((int)gSoclStartupSocket) != 0) {
                gSoclStartupSocket = 0;
            }
            result = SOCL_ERROR_BUSY;
        }
        SOCLi_TrashSocket();
    } else {
        if (CPS_CalmDown() == 0) {
            result = SOCL_ERROR_BUSY;
        } else {
            WCM_SetRecvDCFCallback(0);
            result = 0;
        }
    }
    return result;
}
