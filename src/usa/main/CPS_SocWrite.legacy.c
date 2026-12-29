/* CPS_SocWrite: drain the pending-bytes buffer of the connection held by
 * gOsThreadInfo: send through CPSi_SocWrite2, then slide any unsent tail down. */
#include "../game/cps.h"
#include <runtime/string.h>

extern int CPSi_SocWrite2(unsigned char *first, int firstSize, unsigned char *second,
        int secondSize);

unsigned int CPS_SocWrite(unsigned char *data, int size) {
    CpsSocket *socket = gOsThreadInfo.current->socket;
    unsigned int sent;
    unsigned int pending;

    if (socket != 0) {
        if (socket->pendingLength != 0) {
            sent = CPSi_SocWrite2(socket->pendingData, socket->pendingLength, data, size);
            pending = socket->pendingLength;
            if (sent >= pending) {
                socket->pendingLength = 0;
                return sent - pending;
            }
            memmove(socket->pendingData, socket->pendingData + sent, pending - sent);
            socket->pendingLength = socket->pendingLength - sent;
            return 0;
        }
        return CPSi_SocWrite2(data, size, 0, 0);
    }
    return 0;
}
