/* Turns SSL on or off for the running thread's socket. */
#include "../game/cps.h"

extern void func_02000b60(void *unused);

void CPS_SetSsl(int enabled) {
    CpsSocket *socket;

    func_02000b60((void *)0x02000c04);
    socket = gOsThreadInfo.current->socket;
    if (socket) {
        socket->useSsl = enabled;
    }
}
