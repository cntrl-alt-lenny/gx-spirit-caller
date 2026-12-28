#include "../game/sockets.h"

extern SocketSettings gSoclStartupSocketConfig;
extern int SOCLi_StartupCommandPacketQueue(int n);

/* Report the queue result even if creation of the shared socket fails. */
int SOCLi_StartupSOCL(void) {
    int result = SOCLi_StartupCommandPacketQueue(gSoclConfig->commandPacketCount);

    if (result >= 0) {
        gSoclStartupSocket = (Socket *)SOCL_CreateSocket(&gSoclStartupSocketConfig);
    }
    return result;
}
