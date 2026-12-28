#include "../game/sockets.h"

typedef struct {
    unsigned char pad00[0x1c];
    void *receiveBuffer;
} CpsSettings;

extern unsigned int gSoclSavedIpAddress;
extern CpsSettings gSOCLi_CpsSettings;
extern int SOCL_CalmDown(void);
extern void OS_Sleep(unsigned int delay);
extern int SOCLi_CleanupCommandPacketQueue(void);
extern void CPS_Cleanup(void);
extern void CPS_SetScavengerCallback(void *p);

/* Free the receive buffer only if startup allocated it on behalf of the caller. */
int SOCL_Cleanup(void) {
    int result;

    if (gSoclSavedIpAddress == 0) {
        gSoclSavedIpAddress = gOwnIpAddress;
    }

    while (SOCL_CalmDown() == SOCL_ERROR_BUSY) {
        OS_Sleep(100);
    }

    result = SOCLi_CleanupCommandPacketQueue();
    if (result >= 0) {
        CPS_Cleanup();
        CPS_SetScavengerCallback(0);
        if (gSoclConfig->receiveBuffer == 0) {
            gSoclConfig->free(gSOCLi_CpsSettings.receiveBuffer);
        }
        gSoclConfig = 0;
    }
    return result;
}
