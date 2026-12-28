#include "../game/cps.h"

extern u16 gCpsLastLocalPort;

u16 CPS_SocGetEport(void) {
    int found;
    OSThread *thread;
    u16 localPort;
    OSThread *head = gOsThreadInfo.list;

    do {
        gCpsLastLocalPort++;
        found = 0;
        if (gCpsLastLocalPort < 1024 || gCpsLastLocalPort >= 5000) {
            gCpsLastLocalPort = 1024;
        }
        thread = head;
        if (thread) {
            localPort = gCpsLastLocalPort;
            do {
                CpsSocket *socket = thread->socket;

                if (socket && socket->thread && socket->localPort == localPort) {
                    found = 1;
                    break;
                }
                thread = thread->nextInList;
            } while (thread);
        }
    } while (found);
    return gCpsLastLocalPort;
}
