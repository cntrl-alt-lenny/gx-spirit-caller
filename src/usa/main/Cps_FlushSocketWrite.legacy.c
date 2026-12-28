/* Sends what the running thread's socket still has pending. Afterwards nothing is pending, even if
 * not all of it was sent. */
#include "../game/cps.h"

extern int CPSi_SocWrite2(u8 *first, int firstSize, u8 *second, int secondSize);

void Cps_FlushSocketWrite(void) {
    CpsSocket *socket = gOsThreadInfo.current->socket;

    if (socket == NULL) {
        return;
    }
    if (socket->pendingLength == 0) {
        return;
    }
    CPSi_SocWrite2(socket->pendingData, socket->pendingLength, NULL, 0);
    socket->pendingLength = 0;
}
