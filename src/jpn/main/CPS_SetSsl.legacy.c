/* Turns SSL on or off for the running thread's socket. */
#include "../game/cps.h"

extern void BuildInfo_IgnoreLibraryTag(void *unused);

void CPS_SetSsl(int enabled) {
    CpsSocket *socket;

    BuildInfo_IgnoreLibraryTag((void *)0x02000c04);
    socket = gOsThreadInfo.current->socket;
    if (socket) {
        socket->useSsl = enabled;
    }
}
